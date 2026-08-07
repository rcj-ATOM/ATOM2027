#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <SPI.h>
#include "hard/gyro.hpp"
#include "hard/Ultrasonic.hpp"

#define BNO055_SAMPLERATE_DELAY_MS 10 // #defineは、名前を付ける命令。
// BNO055_SAMPLERATE_DELAY_MS という名前は、10 という数字の代わりだよの意味（使ってない）

Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire);
// Adafruit_BNO055という設計図を元に、bnoという名前のBNO055センサーを作ったよ
// これからセンサーに命令を出すときは、**bno.〇〇()**という形で使ってね！
// 0x29 or 0x28

static int raw_deg;	   // 現在の向いている角度
static int reset_deg;  // ボタンが押された時の向いている方向
static double deg;	   // ボタンを押したときに作られた基準を0度にした時の現在向いている方向(360度単位)
static int gyro_deg;   // pidの時だけ使うー１８０～１８０で表された現在向いている方向
static int target_deg; // 目標にしている角度

void bno_init()
{
	pinMode(RESET, INPUT_PULLUP);
	while (!bno.begin(OPERATION_MODE_IMUPLUS)) // OPERATION_MODE_IMUPLUSは、加速度センサーとジャイロ
	{
	}
	bno.setExtCrystalUse(true);
}
// OPERATION_MODE_IMUPLUSのモードのジャイロが、begin（通信できる状態）
// じゃない状態（できない状態）から外れたら、(できるようになったら)
// 外部の水晶を使い？正確に時間を刻み始めますよ

int bno_process()
{
	if (digitalRead(CATCH_PIN) == HIGH)
	{
		target_deg = 0;//shoot_deg();
	}
	else
	{
		target_deg = 0;
	}
	
	imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER); // VECTOR_EULERはVECTOR
	// Adafruit_BNO055っていう設計図の中の、オイラー角（傾き&水平方向の三次元の値）をeulerという変数に代入しますよって意味。
	// Vector<3>はx,y,zのすべての角度で、eulerはそのすべての角のことを呼ぶ変数名だから何でもいい！
	// imu::はimuのグループの中のVector<3>っていう情報のことを指す
	// bno.getVectorはセンサーの中から指定した種類のデータを取り出す関数

	raw_deg = euler.x();
	deg = (int)(euler.x() - reset_deg + 360) % 360;
	// 例：raw_deg(向いている方向)＝90度で、reset_deg(スイッチを押したときの値を保存した変数)＝90
	// で計算をすると、(90-90+360)/360=1あまり0。よって答えは0度となる。

	if (deg > 180)
	{
		gyro_deg = deg - 360;
	}
	else
	{
		gyro_deg = deg;
	}

	if (digitalRead(RESET) == LOW) // ボタンが押されたらLOWになるからね！
	{
		reset_deg = raw_deg;
		// スイッチを押したときの向いている方向を保存
	}

	return deg; // これで、bno.processを呼び出したとき、degが返ってくる。
}


// 注意：このpd制御は、まずDゲインの値を0にしてP制御だけでやって、それでぐらつくようなら0.01くらいから上げてみる
int pid_control()
{
	constexpr float P_GAIN = 0.56;//0.56;
	constexpr float D_GAIN = 0;
	constexpr int PID_MAX = 80;
	static int previous_error = 0; // 過去の「誤差」を記録する
	int pid_amount;
	int error; // 目標と今の差を入れる箱

	// 「目標(target_deg)」と「今(gyro_deg)」の差を計算する
	error = target_deg - gyro_deg;
	// 角度の境界（180/-180）をまたぐ時の補正を誤差に対して行う
	if (error > 180)
	{
		error -= 360;
	}
	if (error < -180)
	{
		error += 360;
	}
	// 誤差の変化量を計算（D制御用）
	int d_error = error - previous_error;

	// 誤差(error)と誤差の変化(d_error)を使って計算

	pid_amount = (error * P_GAIN) + (d_error * D_GAIN);

	if (pid_amount > PID_MAX)
	{
		pid_amount = PID_MAX;
	}
	if (pid_amount < -PID_MAX)
	{
		pid_amount = -PID_MAX;
	}
	// 過去の誤差を更新
	previous_error = error;

	return pid_amount;
}
/*
int pid_control() // gyro用のpid制御の値関数
{
	constexpr float P_GAIN = 0.56;
	constexpr float D_GAIN = 0;
	constexpr int PID_MAX = 80;
	int p_value;			   // p制御に使うためのやつ　今の値
	static int previous_value; // 過去の値
	int d_value;			   // 変化量　前の値と今の値の差を求めてイキスギぃかどうか調べる d制御で使うためのやつ　過去と今の値の差分だゾ
	int pid_amount;

	p_value = gyro_deg;

	d_value = p_value - previous_value; // 過去と未来の狭間に僕らは今生きているの値　（今と過去の値の差分）

	if (d_value > 180)
	{
		d_value -= 360;
	}
	if (d_value < -180)
	{
		d_value += 360;
	}
	pid_amount = (p_value * P_GAIN) + (d_value * D_GAIN); // 計算した値　これを％出力として扱うゾ

	if (pid_amount > PID_MAX)
	{
		pid_amount = PID_MAX; // 値を丸める (値を100以内に収める)
	}

	if (pid_amount < -PID_MAX)
	{
		pid_amount = -PID_MAX; // こっちも丸める
	}
	previous_value = p_value; // 過去の値更新

	return pid_amount; // モーターのpid用の出力
}*/
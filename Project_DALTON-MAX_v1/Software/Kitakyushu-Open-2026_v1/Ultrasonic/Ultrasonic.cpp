#include "Ultrasonic.hpp"


//###################################★ポイント★############################################
//これでかくつくようなら、TIMEOUT_US = 9000,SENSOR_INTERVAL = 15にしてみる
//##########################################################################################


float max_dis = 300.0; // 測定する最大の距離（cm）
// 　コート内で300を普通に超える場合はこの値とTIMEOUT_USを調整する必要がある

float dis1 = 0.0;
float dis2 = 0.0;
float dis3 = 0.0;
float dis4 = 0.0;

// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃【ピン番号設定】＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
#define ALL_TRIG 5 // 超音波センサーのトリガーピン
#define ECHO_1 33   // 超音波センサーのエコーピン
#define ECHO_2 32
#define ECHO_3 31
#define ECHO_4 30
// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

#define TIMEOUT_US 9000             // 超音波が反射して戻ってくるまでの最大時間（マイクロ秒）。これ以上待っても反応がない場合は、障害物がないと判断するための値。距離に換算すると約3m。
#define SENSOR_INTERVAL 15            // センサーの測定間隔（ミリ秒）。これより短い間隔で測定しようとした場合は、前回の測定結果を返すようにする。
int current_sensor = 1;              // 最初に測定するセンサーの番号（1に初期化）
unsigned long last_measure_time = 0; // 最後に距離を測定した時間を記録する変数（ミリ秒）

// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃【ラインの場所の壁からの距離】＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
int goal_flont_line = 35;
int goal_back_line = 40;
int flont_line = 15;
int back_line = 15;
int right_line = 15;
int left_line = 15;
// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

void ultra_init()
{
    pinMode(ALL_TRIG, OUTPUT);
    pinMode(ECHO_1, INPUT);
    pinMode(ECHO_2, INPUT);
    pinMode(ECHO_3, INPUT);
    pinMode(ECHO_4, INPUT);
}

float getDistance(int trigPin, int echoPin) // 超音波センサーで距離を測定する関数。HIGHとLOWは変わるかも❓
{
    float distance = 0.0;

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2); // トリガーをリセットするための短い待ち時間

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // 10マイクロ秒だけ超音波を出す。

    long duration = pulseIn(echoPin, HIGH, TIMEOUT_US); // エコーピンがHIGHになるまでの時間をミリ秒で測定

    if (duration == 0) // タイムアウトした場合（障害物がないと判断）
    {
        distance = max_dis;
    }
    else
    {
        distance = duration * 0.034 / 2;
    }

    return distance; // 距離を返す（cm）
}

void ultra_dis()
{
    unsigned long current_time = millis(); // 現在の時間をミリ秒で取得

    if (current_time - last_measure_time < SENSOR_INTERVAL) // 最後の測定から指定された間隔未満の場合は、前回の距離を返す
    {
        return;
    }

    switch (current_sensor)
    {
    case 1:
        dis3 = getDistance(ALL_TRIG, ECHO_1);
        current_sensor = 2;
        break;
    case 2:
        dis4 = getDistance(ALL_TRIG, ECHO_2);
        current_sensor = 3;
        break;
    case 3:
        dis1 = getDistance(ALL_TRIG, ECHO_3);
        current_sensor = 4;
        break;
    case 4:
        dis2 = getDistance(ALL_TRIG, ECHO_4);
        current_sensor = 1;
        break;
    }

    last_measure_time = current_time; // 最後の測定時間を更新
}

float correct_front = 0.0;
float correct_left = 0.0;
float correct_right = 0.0;
float correct_back = 0.0;

void correct_dis(int gyro_deg)
{
    ultra_dis();
    // ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃【センサー方向・距離設定】＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
    float front_dis = dis1; // 前センサー
    float left_dis = dis2;  // 左センサー
    float right_dis = dis3; // 右センサー
    float back_dis = dis4;  // 後ろセンサー
    // ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

    // ジャイロの値をラジアンに変換
    // ※もしロボットが右に傾いても左に傾いても正しく計算できるように、絶対値 abs() を取る
    float cos_val = cos(abs(gyro_deg) * PI / 180.0);

    // もし傾きが大きすぎると（45度以上など）、超音波が壁で跳ね返って戻ってこなくなる（duration=0になる）
    // 可能性があるため、念のため cos_val が極端に小さくならないように補正する
    if (cos_val < 0.5)
        cos_val = 0.5;

    // すべてのセンサーの距離を、壁への垂直距離に補正
    correct_front = front_dis * cos_val;
    correct_left = left_dis * cos_val;
    correct_right = right_dis * cos_val;
    correct_back = back_dis * cos_val;
}

float shoot_deg()
{
    float goal_deg = 0;
    float a = 0.0; // 直角三角形の横の長さ(x成分)
    float b = 0.0; // 直角三角形の縦の長さ(y成分)
    // ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃【センサー方向・距離設定】＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃ //#
    float coat_dis = 243;     // コートの縦の長さ
    float coat_side_dis = 90; // コートの中心から横までの長さ
    // ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

    if (correct_front < correct_back) // コートの前側
    {
        b = correct_front;
        if (correct_right < correct_left) // コートの右側
        {
            a = -(coat_side_dis - correct_right);
        }
        else // コートの左側
        {
            a = coat_side_dis - correct_left;
        }
        goal_deg = atan2(b, a); // ゴール方向
    }
    else // コートの後ろ側
    {
        b = coat_dis - correct_back;
        if (correct_right < correct_left) // コートの右側
        {
            a = -(coat_side_dis - correct_right);
        }
        else // コートの左側
        {
            a = coat_side_dis - correct_left;
        }
        goal_deg = atan2(b, a);
    }
    float true_goal_deg = (90 * PI / 180) - goal_deg;

    if (true_goal_deg > (45 * PI / 180))
    {
        true_goal_deg = 45 * PI / 180; // 45度以上のときは、ゴール方向を少し前側に補正する
    }
    else if(true_goal_deg < (-45 * PI / 180))
    {
        true_goal_deg = -45 * PI / 180;
    }
    true_goal_deg = true_goal_deg * 180.0 / PI; // ラジアンを度に変換
    return true_goal_deg;
}

float ultra_line_deg()
{
    float escape_x = 0.0; // 横方向の逃げる力（プラスなら右へ、マイナスなら左へ）
    float escape_y = 0.0; // 縦方向の逃げる力（プラスなら前へ、マイナスなら後ろへ）
    bool danger = false;  // ライン際かどうかのフラグ

    // --- ① 前後のライン判定 ---
    // 前の壁に近づきすぎ（フロントラインを踏みそう）⇒ 後ろ（マイナス方向）へ逃げる
    if (correct_front < flont_line)
    {
        escape_y -= (flont_line - correct_front);
        danger = true;
    }
    // 後ろの壁に近づきすぎ（バックラインを踏みそう）⇒ 前（プラス方向）へ逃げる
    else if (correct_back < back_line)
    {
        escape_y += (back_line - correct_back);
        danger = true;
    }

    // --- ② 左右のライン判定 ---
    // 右の壁に近づきすぎ（ライトラインを踏みそう）⇒ 左（マイナス方向）へ逃げる
    if (correct_right < right_line)
    {
        escape_x -= (right_line - correct_right);
        danger = true;
    }
    // 左の壁に近づきすぎ（レフトラインを踏みそう）⇒ 右（プラス方向）へ逃げる
    else if (correct_left < left_line)
    {
        escape_x += (left_line - correct_left);
        danger = true;
    }

    // --- ③ 角度の計算 ---
    // もしどこもラインを踏みそうにない（安全な状態）なら「-1」を返して「制御不要」とメインに伝える
    if (!danger)
    {
        return -1.0; 
    }

    // atan2を使って、逃げるべき方向の角度（ラジアン）を計算
    float radians = atan2(escape_y, escape_x);
    
    // ラジアンを「度（0〜360度）」に変換
    float escape_deg = radians * 180.0 / PI;

    // 今回のロボットの座標系（正面が0度、右が90度、後ろが180度、左が270度）に合わせて変換
    // ※数学のatan2は右が0度、上が90度なので調整します
    float robot_deg = 90.0 - escape_deg;

    // 角度を 0.0 〜 360.0 の範囲に収める処理
    if (robot_deg < 0.0)
    {
        robot_deg += 360.0;
    }
    if (robot_deg >= 360.0)
    {
        robot_deg -= 360.0;
    }

    return robot_deg; // ラインから安全に脱出するための角度（0〜360度）を返す
}
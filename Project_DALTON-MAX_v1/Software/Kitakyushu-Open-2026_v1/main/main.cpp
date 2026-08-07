/*#include <Arduino.h>

void setup() {
  // シリアル通信を初期化（PC側のモニタも115200に合わせる）
  Serial.begin(115200);

  // 初期化が完了するまで少し待つ
  delay(1000);

  Serial.println("=== Teensy Serial Test Start ===");
}

void loop() {
  // 1秒ごとにカウントを出力
  static int counter = 0;
  Serial.print("Counter: ");
  Serial.println(counter);
  counter++;

  delay(1000);
}
*/
/*
#include <Arduino.h>
#include "hard/gyro.hpp"


void setup()
{
  Serial.begin(9600);
  bno_init();
  //Serial1.begin(19200); // 115200 or 19200をここで判断。Driver_6chとmain.cppのファイルのボーレートを二つのプロジェクトとも変える。
}

void loop()
{
  int gyro_deg =bno_process();
  Serial.println(gyro_deg);
  delay(100);
}
*/
// ####################################################################3点検に使用＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
/*#include <Arduino.h>
#include "process/motor.hpp"
#include "hard/gyro.hpp"

const int start_pin = 38;
bool start_pin_ditected = false;

void setup()
{
  Serial.begin(9600);
  Serial1.begin(19200); // 115200 or 19200をここで判断。Driver_6chとmain.cppのファイルのボーレートを二つのプロジェクトとも変える。
  pinMode(start_pin, INPUT_PULLUP);
  bno_init();

}

void loop()
{
  bno_process();*/
/*  if (digitalRead(start_pin) == LOW)
  {
    Serial.println("LOW");
    delay(100);
  }
  else
  {
    Serial.println("HIGH");
    delay(100);
  }
    */
// #########################################点検に使用＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃３３

/*

 if (digitalRead(start_pin) == LOW) // ボタンが押されたら
  {
    delay(50); // チャタリング防止のちょっとした待ち

    // フラグを反転させる（trueならfalseに、falseならtrueに）
    start_pin_ditected = !start_pin_ditected;

    // ★超重要：ボタンが「離されるまで」ここでプログラムを止めて待つ！
    while (digitalRead(start_pin) == LOW) {
      delay(10);
    }
    delay(50); // 離したときのチャタリング防止
  }

  if(start_pin_ditected == true)
  {

  //Serial1.println("1F0002F0003F0004F0505F0006F000");
  //Serial.println("Hello");
  //delay(500);//ボタンを押してOFFにしようとしたときに-0.5秒ほど遅いときはこの500ミリ秒が原因。

    motor_pid();//上のやつがうまくいったらpidに挑戦！
  }
  else
  {
    //Serial1.println("1F0002F0003F0004F0005F0006F000");
    //delay(500);
    motor_stop();
  }

}*/
// ここコメントアウト解除してみたらいいかも！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！１１

#include <Arduino.h>
#include "hard/Ultrasonic.hpp"
#include "hard/Line.hpp"
#include "hard/IR.hpp"
#include "hard/gyro.hpp"
#include "hard/OLED.hpp"
#include "hard/button.hpp"
#include "process/motor.hpp"

IR ir;

float move_deg;
float Move();

// ########################################【設定】#############################################

// ボールが動いているかどうかの設定
int limit_time = 3000;      // この秒数で(ミリ秒！！)
float angle_tolerance = 20; // この角度以上動いたら動いてる判定

// モーターの出力
int motor_speed = 90;

// ############################################################################################

void setup()
{
  Serial.begin(115200); // これでカクつくようなら115200
  Serial1.begin(19200); // 19200 or 115200

  // ##################【注意：bno_init()は、setup()の中で一番最初に呼び出すこと！（どっちもI2CだからOLED動かんくなる）また、bnoとつながっていない時に実行すると、そこからプログラム進みません。】##################

  bno_init(); // ジャイロの初期化

  // ##################################################################################################################################################################################
  // line_init(); // ラインセンサーの初期化
  ultra_init();
  initOLED();    // OLEDの初期化
  button_init(); // ボタンの初期化
}

void loop() // move_degを計算して出力する！
{
  button_operation(); // 常にボタンの状態、モードを監視する
  ultra_dis();
  int gyro_deg = bno_process();

  if (!is_enter_button) // 決定ボタンが押されていない（メニュー選択中）
  {
    display_SelectMenu(current_mode);
    motor_stop();
  }
  else // 決定ボタンが押されており、モードの実行中
  {
    switch (current_mode)
    {
    case 0:
      display_start();
      if (is_motor)
      {
        move_deg = Move();
        if (move_deg == -999)
        {
          motor_stop();
        }
        else
        {
          move_Deg(move_deg, motor_speed); // 動く方向を決める関数を作って、その関数から受け取った角度を入れよう
        }
      }
      else
      {
        motor_stop();
      }
      break;

    case 1:
      display_Ultra(dis1, dis2, dis3, dis4);
      motor_stop();
      break;

    case 2:
    {
      float ir_angle = ir.ball_angle(); // 1回だけ呼ぶ！
      bool is_moving = ir.is_moving(angle_tolerance, limit_time);
      int ir_dis = ir.ball_distance();

      display_IR(ir_angle, ir.is_detected, is_moving, ir_dis);
      motor_stop();
    }
    break;

    case 3:
      display_gyro(gyro_deg, pid_control());
      if (is_motor)
      {
        motor_pid();
      }
      else
      {
        motor_stop();
      }
      break;

    default:
      break;
    }
  }

  // ここまでコメントアウトされている＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

  /* IRデバッグ（全センサーアナログ値・）　閾値決めて！

  ir.printDebug();

  if (ir.is_moving(30.0, 3000))
  {
    Serial.print("\t │ キーパーダッシュ！");
  }
  else
  {
    Serial.print("\t │ キーパー守備！");
  }
  if (ir.is_detected == 1)
  {
    Serial.println("\t   ボールあり");
  }
  else
  {
    Serial.println("\t   ボールなし");
  }
  delay(100);
  */

  /* BNOデバッグ（ジャイロ値・制御出力値）

  double angle = bno_process();
  float pid_power = pid_control();

  Serial.print("angle:");
  Serial.print(angle);
  Serial.print("\t │ pid_amount:");
  Serial.println(pid_power);
  delay(100);

  */

  /*エンジェルラインデバッグ（ライン値・ライン方向）

  double angle = line_angle();

  for (int i = 0; i < 16; i++)
  {
    Serial.print(sensor_values[i]);
    Serial.print("\t");
  }

  Serial.print(" │ Angle: ");
  Serial.println(angle);

  delay(100);

  */

  /*超音波センサーデバッグ（距離・ゴール前戻り出力値）

    //  1. まず超音波の距離を測定する（毎回1個ずつ測定が更新される）
      ultra_dis();

      //  3. 生の距離と、計算されたパワーをシリアルモニターに表示
      Serial.print("Dis1(front): ");
      Serial.print(dis1);
      Serial.print("cm\tDis2(back): ");
      Serial.print(dis2);
      Serial.print("cm\tDis3(Right): ");
      Serial.print(dis3);
      Serial.print("cm\tDis(Left): ");
      Serial.print(dis4);
      Serial.println("cm");

      delay(50); // 画面が見やすいように少しだけ待つ
*/

} // ここからコメントアウトされている＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃

float Move()
{
  float deg_To_move = 0;
  // ボール回り込み角度計算（アタッカー）
  float ir_angle = ir.ball_angle();
  int ir_dis = ir.ball_distance();

  motor_speed = 90; // デフォルトのモーター出力を設定（壁が近いときは下げる）

  // ボールないときは-999を返す
  if (ir_angle == -999)
  {
    return ir_angle;
  }

  // 回り込みの最大値
  float max_offset = 45.0;
  float offset = max_offset; // 基本はずっと最大値にしておく

  // 180度（攻めたい角度）とボールの角度の差を計算
  float diff_from_180 = abs(ir_angle - 180.0);

  // 真後ろ（180度）の周辺（150度〜210度）のとき
  if (diff_from_180 < 30.0)
  {
    offset = max_offset * (diff_from_180 / 30.0); // 180に近いほど回り込み角度を小さくする
  }
  // 正面前方（345度〜15度）のときも、0度を跨ぐガタつきを防ぐためにオフセットを0にする
  else if (ir_angle <= 15.0 || ir_angle >= 345.0)
  {
    offset = max_offset; // 0.0;
  }
  // offset = max_offset;にしなきゃ、後ろ側にボールがあるとき回り込んでくれなくないか？！！！！！！！！！！！！？！！！！！！！！？？？？？？？？？？？？？？？？！！！！！！！！！！！！！！！！？？？？？？？？？？？？？
  else
  {
    // 前方（0度・360度）からのズレを計算する
    float diff_from_front = ir_angle;
    if (diff_from_front > 180.0)
    {
      diff_from_front = 360.0 - diff_from_front; // 0〜180の範囲に変換
    }

    // 正面付近（例: 30度以内）のときは、急に45度にせず、角度に合わせてなめらかに立ち上げる！
    // 例: 0度のとき offset = 0, 30度のとき offset = max_offset
    if (diff_from_front < 30.0)
    {
      offset = max_offset; // * (diff_from_front / 30.0);
      // offset = max_offset;にしなきゃ、後ろ側にボールがあるとき回り込んでくれなくないか？！！！！！！！！！！！！？！！！！！！！！？？？？？？？？？？？？？？？？！！！！！！！！！！！！！！！！？？？？？？？？？？？？？
    }
  }

  if (ir_angle >= 165 && ir_angle <= 195)
  {
    deg_To_move = ir_angle;
  }
  // 右側にあるとき（0〜180度）
  else if (ir_angle <= 180 && ir_angle >= 0)
  {
    deg_To_move = ir_angle - offset;
  }
  // 左側にあるとき（180〜360度）
  else if (ir_angle > 180 && ir_angle <= 360)
  {
    deg_To_move = ir_angle + offset;
  }

  else // もしかしたらここのelseは必要ないかも。せっかく180から30度以内の角度にボールがあるときの計算をしてるのに、上書きしてしまっている。ただ、このまま動いているので何とも言えない。
  {
    deg_To_move = ir_angle;
  }



  if (dis1 <= 25)
  {
    return 0;
  }
  else if (dis2 <= 25)
  {
    return 180;
  }
  else if (dis3 <= 20)
  {
    return 90;
  }
  else if (dis4 <= 20)
  {
    return 270;
  }

  int center_threshold = 0;     // 中心にいるときの前超音波の反応させる値
  if (dis3 <= 50 || dis4 <= 50) // 右か左のどちらかが近いときは、前後の超音波の反応させる値を小さくする
  {
    center_threshold = 47; // どちらかが近いときは、前後の超音波の反応させる値を小さくする
  }
  else
  {
    center_threshold = 47; // どちらも遠いときは、前後の超音波の反応させる値を大きくする
  }

  if ((dis1 + dis2) >= 280) // 超音波センサーから読み取れるコートの最大より少し低い値。これがないと前にロボットがいるとき（キックオフやその他もろもろのとき）にボールを前に押せない
  {
    // 超音波センサーでライン復帰処理
    if (dis1 <= center_threshold) // 前
    {
      deg_To_move = 0;
    }
    else if (dis2 <= center_threshold) // 後ろ
    {
      deg_To_move = 180;
    }

    // モータースピード減速処理
    else if (dis1 <= 65) // 前
    {
      motor_speed = 60;
      if (dis3 <= 35) // 右  ここは33でいい。50から減速処理入れたら
      {
        deg_To_move = 90;
      }
      else if (dis4 <= 35) // 左　ここは33でいい。
      {
        deg_To_move = 270;
      }
    }
    else if (dis2 <= 65) // 後ろ
    {
      motor_speed = 60;
      if (dis3 <= 35) // 右  ここは33でいい。50から減速処理入れたら
      {
        deg_To_move = 90;
      }
      else if (dis4 <= 35) // 左　ここは33でいい。
      {
        deg_To_move = 270;
      }
    }
  }
  // ここの条件の追加は戦ってみて考えようか。
  else if ((dis3 + dis4 >= 110)) // 超音波センサーから読み取れるコートの最大より少し低い値。これがないとロボットがいるときに回り込めない
  {
    // 超音波センサーでライン復帰処理
    if (dis3 <= 35) // 右  ここは33でいい。50から減速処理入れたら
    {
      deg_To_move = 90;
    }
    else if (dis4 <= 35) // 左　ここは33でいい。
    {
      deg_To_move = 270;
    }

    // モータースピード減速処理
    else if (dis3 <= 50) // 右
    {
      motor_speed = 60;
    }
    else if (dis4 <= 50) // 左
    {
      motor_speed = 60;
    }
  }
  // 0〜360 度の範囲内に収める補正
  if (deg_To_move >= 360.0)
    deg_To_move -= 360.0;
  if (deg_To_move < 0.0)
    deg_To_move += 360.0;

  //int gyro_deg = bno_process();

  //correct_dis(gyro_deg);


  // ちゃんと壁から離れて安全なら -1 が返ってくるので、上のボールの移動角度がそのまま採用されます
  //if (ultra_line_deg() == -1)
  //{
    // 安全なときは何もしない（deg_To_move はボールの角度のまま）
  //}
  //else
  //{
    // 壁に近すぎて危険なときだけ、逃げる角度に上書きする
  //  deg_To_move = ultra_line_deg() + 180;
 // }

  return deg_To_move;
}

// ここまでコメントアウトされている＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
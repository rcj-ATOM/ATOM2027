#include "IR.hpp"
//#include "hard/Ultrasonic.hpp"
#include <stdio.h>

MovingAvg move;

IR::IR()
{
    Serial3.begin(115200);

    value_x = 0.0;
    value_y = 0.0;
    ir_deg = 0.0;
// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃閾値設定＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
    threshold = 200;
// ＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃＃
    for (int i = 0; i < 16; i++)
    {
        sensor_values[i] = 0;
    }
}

void IR::Read_sensor() // 全センサーアナログ値読み取り
{
	/*もしロボットが書くつくようなら、この処理に書き換える。
    static String input_string = ""; // 届いた文字を溜めておく箱

    // データが届いている分だけ、ループを止めずに1文字ずつ吸い出す
    while (Serial3.available())
    {
        char c = Serial3.read();

        if (c == '\n') // XIAOからの行の終わり（println）が届いたらパース開始！
        {
            int sensor_index = 0;
            int start_pos = 0;

            // 💡 あなたが書いたカンマ切り出しロジックをそのままここで実行
            for (int i = 0; i < input_string.length(); i++)
            {
                if (input_string.charAt(i) == ',' || i == input_string.length() - 1)
                {
                    String val_str = input_string.substring(start_pos, i + (i == input_string.length() - 1 ? 1 : 0));
                    
                    if (sensor_index < 16)
                    {
                        sensor_values[sensor_index] = val_str.toInt();
                        sensor_index++;
                    }
                    start_pos = i + 1;
                }
            }

            input_string = ""; // 次の行のために箱を空にする
        }
        else if (c != '\r') // 改行以外の文字は箱にどんどん溜める
        {
            input_string += c;
        }
    }*/
 if (Serial3.available())
    {
        // 改行コード（'\n'）が来るまで一気に文字列として読み込む
        String input_string = Serial3.readStringUntil('\n');

        int sensor_index = 0;
        int start_pos = 0;

        // カンマ（,）を見つけてデータを1つずつ切り出す（パース処理）
        for (int i = 0; i < input_string.length(); i++)
        {
            if (input_string.charAt(i) == ',' || i == input_string.length() - 1)
            {
                // カンマの直前までの文字を抽出
                String val_str = input_string.substring(start_pos, i + (i == input_string.length() - 1 ? 1 : 0));
                
                //  抽出した文字列を整数に変換し、配列に格納する
                if (sensor_index < 16)
                {
                    sensor_values[sensor_index] = val_str.toInt();
                    sensor_index++;
                }
                start_pos = i + 1; // 次のデータの開始位置を更新
            }
        }
    }
}

void IR::Vector_addition()
{
    is_detected = false; // ボールがすべて閾値以下（ボールがない）なら、falseにする。
    value_x = 0.0;
    value_y = 0.0;

    for (int i = 0; i < 16; i++)
    {
        if (sensor_values[i] > threshold)
        {
            double rad = sensor_deg[i] * PI / 180.0; // 度をラジアンに変換
            value_x += sensor_values[i] * cos(rad);     // X成分を加算
            value_y += sensor_values[i] * sin(rad);     // Y成分を加算

            if (is_detected == false)
            {
                is_detected = true;
            }
        }
    }
}

float IR::ball_angle()
{
    Read_sensor();
    Vector_addition();

    ir_deg = atan2(value_y, value_x) * 180.0 / PI; // ベクトルの角度を計算して度に変換

    ir_deg = -ir_deg;

    ir_deg += 158;

    if (ir_deg < 0.0)
    {
        ir_deg += 360.0; // 角度を0-360の範囲に調整
    }
    if (is_detected == false)
    {
        ir_deg = -999; // ボールが検出されない場合は-999を返す
    }

    //move.add(ir_deg);
    return ir_deg;
}

bool IR::is_moving(float angle_tolerance, int limit_time)
{
    float now_angle = ball_angle();
    unsigned long now_time = millis();

    if (now_angle == -999)
    {
        last_changed_time = now_time;
        return false;
    }

    float angle_diff = abs(now_angle - previous_ir_deg); // 今さっき読み取った値と過去の値の差

    if (angle_diff > 180) // 2秒以内にロボットをまたぐレベルのボール移動はないため、そんなボール移動が起きたら「360と0の境界線だな」と判断
    {
        angle_diff = 360 - angle_diff;
    }

    if (angle_diff > angle_tolerance) // angle_toleranceよりも大きく動いてるなら
    {
        last_changed_time = now_time; // 最後にチェックした時間を今に変更
        previous_ir_deg = now_angle;
        return false;
    }

    if (now_time - last_changed_time >= limit_time)
    {
        return true;
    }

    return false; // 最初の二秒は動いている判定でキーパーダッシュしない
}


int IR::ball_distance()
{
    int all_value = 0;
    for (int i = 0; i < 16; i++)
    {
        all_value += sensor_values[i]; // 一番大きい値を更新して探す
    }

    return all_value; // 0〜16368の値が返る
}



void IR::printDebug()
{
    for (int i = 0; i < 16; i++)
    {
        Serial.print("Pin[");
        Serial.print(i);
        Serial.print("]: ");
        char buf[8];
        sprintf(buf, "%4d", (int)sensor_values[i]); // 「%4d」で、どんな数字も絶対に「4マス分の幅」に固定する！
        Serial.print(buf);
        Serial.print(" ");
    }
    Serial.print("│ deg: ");
    Serial.print(ir_deg);

    Serial.print(" │ Dis: ");
    Serial.print(ball_distance());

    Serial.print(" │ Moving: ");
    if (is_moving(30.0, 3000)) // お好みの角度・制限時間を指定
    {
        Serial.print("Yes");
    }
    else
    {
        Serial.print("No");
    }

    Serial.println();
}

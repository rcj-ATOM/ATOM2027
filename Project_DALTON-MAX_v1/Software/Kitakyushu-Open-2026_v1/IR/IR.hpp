#ifndef IR_HPP
#define IR_HPP

#include <Arduino.h>
#include "moving_average.hpp"

class IR
{
public:
    IR();//IR初期設定
    float ball_angle();//ボールの角度を返す関数
    void printDebug();//PCでのデバッグ用関数
    bool is_moving(float angle_tolerance, int limit_time);//limit_timeの時間でangle_toleranceよりも動いた角度が小さかったんなら動け！のtrueを返す。つまり、ボールが動いていたらfalseで動いていなかったらtrue。（キーパー目線ダッシュすべきか）多分アタッカーでは使わない
    bool is_detected; // ボールがあるかどうかのフラグ
    int ball_distance();

private:
    void Vector_addition();
    void Read_sensor();

    float sensor_deg[16] = {

           // 【9〜16番目：U47から届くデータ】
    0.0,   // i = 8 : IR1  (0 * 22.5)  ※真正面！
    22.5,  // i = 9 : IR2  (1 * 22.5)
    45.0,  // i = 10: IR3  (2 * 22.5)  ※右前
    67.5,  // i = 11: IR4  (3 * 22.5)
    90.0,  // i = 12: IR5  (4 * 22.5)  ※真右
    112.5, // i = 13: IR6  (5 * 22.5)
    135.0, // i = 14: IR7  (6 * 22.5)
    157.5,  // i = 15: IR8  (7 * 22.5)
    // 【1〜8番目：U19から届くデータ】
    180.0, // i = 0 : IR9  (8 * 22.5) ※真後ろからスタート！
    202.5, // i = 1 : IR10 (9 * 22.5)
    225.0, // i = 2 : IR11 (10 * 22.5)
    247.5, // i = 3 : IR12 (11 * 22.5)
    270.0, // i = 4 : IR13 (12 * 22.5) ※真左
    292.5, // i = 5 : IR14 (13 * 22.5)
    315.0, // i = 6 : IR15 (14 * 22.5)
    337.5 // i = 7 : IR16 (15 * 22.5)

 
    }; // 各センサーの向き（度）
    float sensor_values[16];
    double value_x;
    double value_y;
    double ir_deg;
    int threshold;

    unsigned long last_changed_time = 0;
    float previous_ir_deg = 0.0;         // 前回のループの角度を覚えておく箱

    MovingAvg Average[16]; // 移動平均オブジェクトもクラスの持ち物にする
};

#endif
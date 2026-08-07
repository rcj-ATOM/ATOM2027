#include "Line.hpp"

// グローバル変数（cpp 内でのみ使用）
int sensorValues[4];
bool lineDetected = false;
const int threshold = 2000; // しきい値!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

// センサー初期化
void line_init()
{
    for (int i = 0; i < 4; i++)
    {
        pinMode(lineSensorPins[i], INPUT);
    }
}

double readLineDeg()//ラインを読み取って反応したら反対側の角度を返す
{
    lineDetected = false;

    // センサー読み取ってtrue or falseを見る
    for (int i = 0; i < 4; i++)
    {
        sensorValues[i] = analogRead(lineSensorPins[i]);
        if (sensorValues[i] > threshold) // 反応したとき
        {
            lineDetected = true;
        }
    }

    // 十字センサー判定
    if (sensorValues[0] < threshold)
    {
        return 180.0; // 前が反応（後ろへ行きたい）
    }
    if (sensorValues[1] < threshold)
    {
        return 270.0; // 右が反応（左へ行きたい）
    }
    if (sensorValues[2] < threshold)
    {
        return 0.0; // 後ろが反応（前へ行きたい）
    }
    if (sensorValues[3] < threshold)
    {
        return 90.0; // 左が反応（右へ行きたい）
    }
    // どれも反応していない場合は deg = -1 で返す
    else
    {
        return -1.0;
    }
}

// 線が検出されているか
bool isLineDetected()
{
    return lineDetected;
}
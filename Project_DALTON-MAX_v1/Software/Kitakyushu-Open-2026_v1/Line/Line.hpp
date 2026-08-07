#ifndef LINE_HPP
#define LINE_HPP

#include <Arduino.h>

// センサーの設定（ピン番号・向き）
const int lineSensorPins[4] = {0, 1, 2, 3};       // 例: 4方向
const int lineSensorDeg[4] = {0, 90, 180, 270};       // 各センサーの向き（度）

// 関数宣言
extern void line_init();          // センサー初期化(すべてをINPUT状態に)
extern double readLineDeg();      // 線の方向を計算して返す
extern bool isLineDetected();     // 線が検出されているか判定

#endif
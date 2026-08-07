#include <Arduino.h>

#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <SPI.h>

#define RESET 22//PIN番号
#define CATCH_PIN 13//キャッチセンサーのピン番号

extern void bno_init();   // initがついてる関数は初期化のための関数
extern int bno_process(); // externは、宣言だけして、定義は別の場所にあるよという意味
extern int pid_control();

// externは、外部でこれから使うかもしれませんよーっていう仮宣言のこと。まだ宣言しきってはいないので、使うときはまた宣言(externなしで)してから使うこと。
// function
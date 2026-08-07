#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <Arduino.h>

const int PIN_BTN_CHOOSE = 37;//右側のボタンで選択
const int PIN_BTN_ENTER = 39;//左側のボタンで決定
const int PIN_BTN_MOTOR = 38;//余ったボタンでSTART

extern int current_mode;
extern bool is_enter_button;
extern bool is_motor;
//外部のファイルでも状態を取得するためにグローバル変数にしておく

void button_init();   // ボタンのピン初期化
void button_operation();

#endif
#include "button.hpp"

int current_mode = 0;
const int MAX_MODES = 4;      // モードの最大数
bool is_enter_button = false; // モード決定しているかどうか
bool is_motor = false;        // モーター動かすかどうか

void button_init()
{
    // 内部プルアップを使用（ボタンを押すとLOW、離すとHIGHになる）
    pinMode(PIN_BTN_CHOOSE, INPUT_PULLUP);
    pinMode(PIN_BTN_ENTER, INPUT_PULLUP);
    pinMode(PIN_BTN_MOTOR, INPUT_PULLUP);
}

void button_operation()
{
    if (digitalRead(PIN_BTN_CHOOSE) == LOW) // モード選択ボタン処理
    {
        is_enter_button = false; // モード変更時は確定状態を解除
        current_mode = (current_mode + 1) % MAX_MODES;
        while (digitalRead(PIN_BTN_CHOOSE) == LOW)
            ; // ボタンが押されたままの時は何もしない
        delay(50);
    }

    if (digitalRead(PIN_BTN_ENTER) == LOW) // 決定ボタン処理
    {
        is_enter_button = !is_enter_button; // 決定ボタンが押されるたびに反対のフラグに
        while (digitalRead(PIN_BTN_ENTER) == LOW); // ボタンが押されたままの時は何もしない
        delay(50);
    }

    if (digitalRead(PIN_BTN_MOTOR) == LOW) // モーター駆動ボタン処理
    {
        is_motor = !is_motor;
        while(digitalRead(PIN_BTN_MOTOR) == LOW);//ボタンが押されたままの時は何もしない
        delay(50);
    }
}
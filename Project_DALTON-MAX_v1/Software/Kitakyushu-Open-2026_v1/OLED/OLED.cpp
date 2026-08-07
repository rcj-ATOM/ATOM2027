#include "OLED.hpp"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128    // OLEDの横ドット数(widthは「幅」という意味)
#define SCREEN_HEIGHT 64    // OLEDの縦ドット数(heightは「高さ」という意味)
#define SCREEN_ADDRESS 0x3C // OLEDにデータを送ってもらうときのための機械上の名前

// OLED制御用インスタンス
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // &WireはI2Cを使う命令。-1はリセットピンを使用しないことを意味する(多くの安価なOLEDにはリセットピンなし)
// ①型（クラス）   ②名前     ③引数（初期設定に必要な情報）
void initOLED()
{
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) // 通信ができた（trueが返ってきた）ではない(!)なら、OLEDの初期化に失敗したことを表示
    {
        Serial.println(F("OLEDの初期化に失敗しました"));
        for (;;) // 無限ループ(もう処理しないということ)
            ;
    }
    display.clearDisplay(); // 一度画面をクリア
    display.display();      // それを表示
}

void display_start()
{
    display.clearDisplay();
    display.fillRect(0, 0, display.width(), display.height(), SSD1306_WHITE);
    display.display();
}

void display_Ultra(float correct_front, float correct_left, float correct_right, float correct_back)
{
    display.clearDisplay(); // 画面バッファをクリア

    display.setTextSize(1);              // 文字の大きさを1倍に設定
    display.setTextColor(SSD1306_WHITE); // 文字の色白

    // 1行目: タイトル
    display.setCursor(0, 0);                     // 書き始める位置を0,0の座標に設定
    display.println(F("-- Ultrasonic Data --")); // F("")はデータをフラッシュメモリに置くことで節約

    // 2行目: dis1
    display.setCursor(0, 13);
    display.print(F("C_front: "));
    display.print(correct_front, 1); // ,1は小数点以下1桁まで表示するという意味
    display.print(F(" cm"));

    // 3行目: dis2
    display.setCursor(0, 26);
    display.print(F("C_left: "));
    display.print(correct_back, 1);
    display.print(F(" cm"));

    // 4行目: dis3
    display.setCursor(0, 39);
    display.print(F("C_right: "));
    display.print(correct_right, 1);
    display.print(F(" cm"));

    // 5行目: dis4
    display.setCursor(0, 52);
    display.print(F("C_back: "));
    display.print(correct_left, 1);
    display.print(F(" cm"));

    // 画面に反映
    display.display();
    
    Serial.println(correct_front);
    delay(50);
}

void display_IR(float ir_deg, bool is_detected, bool is_moving, int ir_dis)
{
    display.clearDisplay(); // 画面バッファをクリア

    display.setTextSize(1);              // 文字の大きさを1倍に設定
    display.setTextColor(SSD1306_WHITE); // 文字の色白

    // 1行目: タイトル
    display.setCursor(0, 0);                      // 書き始める位置を0,0の座標に設定
    display.println(F("--- IR Sensor Data ---")); // F("")はデータをフラッシュメモリに置くことで節約

    // 2行目: ir_deg
    display.setCursor(0, 13);
    display.print(F("IR Angle: "));
    display.print(ir_deg, 1); // ,1は小数点以下1桁まで表示するという意味
    display.print(F(" deg"));

    // 3行目: is_detected
    display.setCursor(0, 26);
    display.print(F("Detected: "));
    if (is_detected)
        display.println(F("Yes"));
    else
        display.println(F("No"));

    // 4行目:
    display.setCursor(0, 39);
    display.print(F("Moving:"));
    if (is_detected)
        display.println(F("Yes"));
    else
        display.println(F("No"));

    // 5行目:
    display.setCursor(0, 52);
    display.print(F("Dis:"));
    display.println(ir_dis, 1);
    // 画面に反映
    display.display();
}

void display_Line(float line_angle, bool line_detected, float side_line_angle, bool side_line_detected)
{
    display.clearDisplay(); // 画面バッファをクリア

    display.setTextSize(1);              // 文字の大きさを1倍に設定
    display.setTextColor(SSD1306_WHITE); // 文字の色白

    // 1行目: タイトル
    display.setCursor(0, 0);                    // 書き始める位置を0,0の座標に設定
    display.println(F("- Line Sensor Data -")); // F("")はデータをフラッシュメモリに置くことで節約

    // 2行目: line_angle
    display.setCursor(0, 12);
    display.print(F("Line Angle:"));
    display.print(line_angle, 1); // ,1は小数点以下1桁まで表示するという意味

    // 3行目: line_detected
    display.setCursor(0, 24);
    display.print(F("Line Detected: "));
    if (line_detected)
        display.println(F("Yes"));
    else
        display.println(F("No"));

    // 4行目: side_line_angle
    display.setCursor(0, 36);
    display.print(F("Side Line Angle:"));
    display.print(side_line_angle, 1);

    // 5行目: side_line_detected
    display.setCursor(0, 48);
    display.println(F("Side Line Detected: "));
    if (side_line_detected)
        display.println(F("Yes"));
    else
        display.println(F("No"));

    // 画面に反映
    display.display();
}

void display_gyro(double gyro_deg, int pid_control)
{
    display.clearDisplay(); // 画面バッファをクリア

    display.setTextSize(1);              // 文字の大きさを1倍に設定
    display.setTextColor(SSD1306_WHITE); // 文字の色白

    // 1行目: タイトル
    display.setCursor(0, 0);                   // 書き始める位置を0,0の座標に設定
    display.println(F("---- Gyro Data ----")); // F("")はデータをフラッシュメモリに置くことで節約

    // 2行目: gyro_deg
    display.setCursor(0, 16);
    display.print(F("Gyro Angle: "));
    display.print(gyro_deg, 1); // ,1は小数点以下1桁まで表示するという意味
    display.print(F(" deg"));

    // 3行目: pid_control
    display.setCursor(0, 48);
    display.print(F("PID Control: "));
    display.print(pid_control);

    // 画面に反映
    display.display();
}

void display_SelectMenu(int mode)
{
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    // タイトル
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("== MENU SELECT =="));

    // モード一覧（0: START, 1: ULTRA, 2: IR, 3: GYRO）
    display.setCursor(10, 16);
    if (mode == 0)
        display.print(F("> START"));
    else
        display.print(F("  START"));

    display.setCursor(10, 28);
    if (mode == 1)
        display.print(F("> ULTRA"));
    else
        display.print(F("  ULTRA"));

    display.setCursor(10, 40);
    if (mode == 2)
        display.print(F("> IR"));
    else
        display.print(F("  IR"));

    display.setCursor(10, 52);
    if (mode == 3)
        display.print(F("> GYRO"));
    else
        display.print(F("  GYRO"));

    display.display();
}

/*while(!start_button == 1)
{
    //モーター駆動のプログラム
}*/
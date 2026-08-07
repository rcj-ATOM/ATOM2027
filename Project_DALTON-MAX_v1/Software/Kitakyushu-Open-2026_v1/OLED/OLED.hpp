#ifndef OLED_HPP
#define OLED_HPP

#include <Arduino.h>

// OLEDの初期化関数
void initOLED();

void display_start();
void display_moveDeg(int move_deg);//大きく動く角度を表示する
void display_Ultra(float correct_front, float correct_left, float correct_right, float correct_back);
void display_IR(float ir_deg, bool is_detected,bool is_moving, int ir_dis);
void display_Line(float line_angle, bool line_detected, float side_line_angle, bool side_line_detected);
void display_gyro(double gyro_deg, int pid_control);
void display_SelectMenu(int mode);



#endif
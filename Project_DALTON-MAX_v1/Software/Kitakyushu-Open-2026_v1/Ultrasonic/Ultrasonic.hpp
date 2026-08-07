#ifndef ULTRASONIC_HPP
#define ULTRASONIC_HPP


#include<Arduino.h>

extern float dis1;//
extern float dis2;//
extern float dis3;//
extern float dis4;//


extern float correct_front;
extern float correct_left;
extern float correct_right;
extern float correct_back;


extern double ultra_x;
extern double ultra_y;

void ultra_init();//マルチプレクサにつながっているピンの初期化
void ultra_dis();//距離を
float getDistance(int trigPin, int echoPin);//ultra_dis()を利用して距離を測定。
void correct_dis(int gyro_deg);//ジャイロの値をもとに、超音波の距離を補正する
float shoot_deg();//シュート時に0度とする角度
//↑360（0）からこの角度を引けばいい。そしたらゴール方向むく
float ultra_line_deg();

#endif
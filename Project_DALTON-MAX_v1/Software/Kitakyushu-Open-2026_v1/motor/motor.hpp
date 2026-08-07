#ifndef MOTOR_HPP
#define MOTOR_HPP

#include <Arduino.h>
#include "hard/Driver_6ch.hpp"

extern void  move_Deg(double deg, int speed);
extern Driver6ch driver;
void motor_stop();
void motor_pid();

#endif
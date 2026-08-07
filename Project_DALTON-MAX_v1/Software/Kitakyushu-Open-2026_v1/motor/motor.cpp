// モーターは右、前が正で左、後ろが負になるようにする。

#include "motor.hpp"
#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <SPI.h>
#include "process/motor.hpp"
#include "hard/IR.hpp"
#include "hard/Driver_6ch.hpp"
#include "hard/gyro.hpp"

Driver6ch driver(1);
extern int pid_control();

void move_Deg(double deg, int speed)
{
    int motor[] = {315, 45, 225, 135};
    int motor_speed[] = {0, 0, 0, 0};
    // 初期値

    int pid_val = pid_control();

    for (int i = 0; i < 4; i++)
    {
        motor_speed[i] = sin((motor[i] - deg) * PI / 180) * speed;
        motor_speed[i] = motor_speed[i] + pid_val;

        if (motor_speed[i] > 100)
        {
            motor_speed[i] = 100;
            // 100超えたら100にする
        }
        else if (motor_speed[i] < -100)
        {
            motor_speed[i] = -100;
        }
    }
    driver.move(-motor_speed[0], motor_speed[1], motor_speed[2], -motor_speed[3]); // モーターの回転する向きを逆にしたいなら、-motor_speed[i]にすればいい
}

void motor_stop()
{
    driver.move(0, 0, 0, 0);
    delay(100);
}

void motor_pid()
{
    int pid_val = pid_control();
    driver.move(-pid_val, pid_val, pid_val, -pid_val);
    Serial.println(pid_val);
    delay(100);
}

// move_Deg(ir_deg, 100);
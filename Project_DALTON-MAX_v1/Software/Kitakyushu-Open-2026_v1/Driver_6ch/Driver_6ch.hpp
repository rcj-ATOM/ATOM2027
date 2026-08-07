#ifndef SIX_CH_DRIVER_HPP
#define SIX_CH_DRIVER_HPP

#include <Arduino.h>

class Driver6ch
{
  public://外から使える
	Driver6ch(int pin);
	void Init();
	void move(int a, int b, int c, int d);
  private:
	int PinNo = 0;//初期値
};

#endif
/*
 *DSR1202.cpp
 *
 *created by anbara
 */


#include <Arduino.h>
#include "hard/Driver_6ch.hpp"

int decide = 1;

Driver6ch::Driver6ch(int pin)
{
	PinNo = pin;
    //このクラスがどのシリアルポートを使うのか
    //pinの値はmain.cppなどで定義する
}

void Driver6ch::Init()//Serial.beginだよ
{
	
	if(PinNo == 0)
	{
		Serial.begin(19200);
	}
	else if(PinNo == 2)
	{
		Serial2.begin(19200);
	}
	else
	{
		Serial1.begin(19200);
	}
}

void Driver6ch::move(int a, int b, int c, int d)
{
	int val = 0;
	int input[4] = {a, b, c, d};
	//int output[4] = {0, 0, 0, 0};
	String StringA = "0";//モーター1の指示
	String StringB = "0";//モーター2の指示
	String StringC = "0";//モーター3の指示
	String StringD = "0";//モーター4の指示
	String StringX = "0";//50の部分
	String StringY = "0";//F or R(前進　or　後退)
	String StringZ = "0";//モーター1、2、3、4
	String String0 = "0";//50の前に0を足す

    //これを使って6chへの一つの指示を完成させる　例：1F050

	StringX = String(1);
	val = input[0];//a（モーター１）の出力をvalに代入（-100~100まで）。そしてaはcos()*powerみたいなので出す
	if (val < 0 && val >= -100)
	{
		StringY = String('R');//-〇という数字になるはずだからR
		val = abs(val);//val＝abs（〇）という風に〇の絶対値をvalに代入
		StringZ = String(val);
	}
	else if (val >= 0 && val <= 100)
	{
		StringY = String('F');//回転の向きが反対だった場合、ここのFと上のRを入れ替える。
		StringZ = String(val);
	}
	else
	{
		StringY = String('F');
		StringZ = String(0);
	}

	if (val < 10)//一桁なら00を足す
	{
		String0 = String("00");
		StringZ = String0 + StringZ;//StringZを初めに0を含んだ3桁に
	}
	else if (val < 100)//二桁なら0を足す
	{
		String0 = String('0');
		StringZ = String0 + StringZ;//StringZを初めに0を含んだ3桁に
	}
	else
	{
		String0 = String("");
	}
	StringA = StringX + StringY + StringZ;


	StringX = String(2);
	val = input[1];
	if (val < 0 && val >= -100)
	{
		StringY = String('R');
		val = abs(val);
		StringZ = String(val);
	}
	else if (val >= 0 && val <= 100)
	{
		StringY = String('F');
		StringZ = String(val);
	}
	else
	{
		StringY = String('F');
		StringZ = String(0);
	}
	if (val < 10)
	{
		String0 = String("00");
		StringZ = String0 + StringZ;
	}
	else if (val < 100)
	{
		String0 = String('0');
		StringZ = String0 + StringZ;
	}
	else
	{
	}
	StringB = StringX + StringY + StringZ;


	StringX = String(3);
	val = input[2];
	if (val < 0 && val >= -100)
	{
		StringY = String('R');
		val = abs(val);
		StringZ = String(val);
	}
	else if (val >= 0 && val <= 100)
	{
		StringY = String('F');
		StringZ = String(val);
	}
	else
	{
		StringY = String('F');
		StringZ = String(0);
	}
	if (val < 10)
	{
		String0 = String("00");
		StringZ = String0 + StringZ;
	}
	else if (val < 100)
	{
		String0 = String('0');
		StringZ = String0 + StringZ;
	}
	else
	{
	}
	StringC = StringX + StringY + StringZ;


	StringX = String(4);
	val = input[3];
	if (val < 0 && val >= -100)
	{
		StringY = String('R');
		val = abs(val);
		StringZ = String(val);
	}
	else if (val >= 0 && val <= 100)
	{
		StringY = String('F');
		StringZ = String(val);
	}
	else
	{
		StringY = String('F');
		StringZ = String(0);
	}
	if (val < 10)
	{
		String0 = String("00");
		StringZ = String0 + StringZ;
	}
	else if (val < 100)
	{
		String0 = String('0');
		StringZ = String0 + StringZ;
	}
	else
	{
	}
	StringD = StringX + StringY + StringZ;
	
	/* 	if(21 == LOW)
		{
			int decide = 1;
		}
	if(decide == 1)
	{ */
		if(PinNo == 0)
		{
			Serial.println(StringA + StringB + StringC + StringD + "5F0006F000");
		}
		else if(PinNo == 2)
		{
			Serial2.println(StringA + StringB + StringC + StringD + "5F0006F000");
		}
		else
		{
			Serial1.println(StringA + StringB + StringC + StringD + "5F0006F000");
		}
	/* }
	else{} */
}
//これでいけんかったらボーレートを115200から19200にしてみる
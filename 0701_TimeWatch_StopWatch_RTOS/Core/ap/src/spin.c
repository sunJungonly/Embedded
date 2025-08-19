/*
 * spin.c
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */


#include "spin.h"

void Spin_Init()
{
	Motor_Init(&htim1, TIM_CHANNEL_1);
}

void Spin_PowerOn()
{
	Motor_Start();
//	Motor_SetFreq(1047);
//	Motor_Start();
//	HAL_Delay(200); //blocking
//	Motor_SetFreq(1319);
//	HAL_Delay(200);
//	Motor_SetFreq(1568);
//	HAL_Delay(200);
//	Motor_SetFreq(2039);
//	HAL_Delay(200);
//	Motor_Stop();
}

void Spin_PowerOff()
{
//	Motor_Stop();
}

void Spin_ChangeMode()
{
	static uint8_t mode = 0;
		mode = (mode + 1) % 3;

		switch(mode) {
		case 0:
			Motor_SetFreq(1000);  // 느리게
			break;
		case 1:
			Motor_SetFreq(2000);  // 중간
			break;
		case 2:
			Motor_SetFreq(3000);  // 빠르게
			break;
		}
}

void Spin_Alarm()
{
	for (int i = 0; i < 3; i++) {
			Motor_SetFreq(2000);
			Motor_Start();
			HAL_Delay(150);
			Motor_Stop();
			HAL_Delay(100);
		}
}

/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: rhoblack
 */

#include "ap_main.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2) {
		FND_DispDataCallBack();

		TimeWatch_IncTimeCallBack();
		StopWatch_IncTimeCallBack();
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART2) {
		Listener_UartCallBack();
	}
}


int ap_main()
{

	HAL_TIM_Base_Start_IT(&htim2);
//	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	while(1)
	{

		Sonic_Trig();
//		for(uint32_t freq = 1; freq < 10000-1; freq++){
//			__HAL_TIM_SET_AUTORELOAD(&htim3, freq); //__ 언더바 2개 매크로
//			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, freq/2);
//
//			HAL_Delay(1);
//		}
				Listener_Excute();
				Controller_Excute();
				Presenter_Excute();
	}

	return 0;
}

void ap_init()
{
	Listener_Init();
	Presenter_Init();
//	Sound_PowerOn();
	Sound_Init();
	Sonic_Init();
	Motor_Init(&htim1, TIM_CHANNEL_1);
}




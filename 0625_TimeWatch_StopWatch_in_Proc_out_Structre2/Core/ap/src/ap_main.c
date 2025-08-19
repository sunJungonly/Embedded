/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "ap_main.h"

//typedef enum { TIME_WATCH, STOP_WATCH }watch_state_t;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	// interrupt 걸리면 실행할 함수 여기에 적으면 되는거임
	if(htim->Instance == TIM2) {
		FND_DispDataCallBack(); // 1ms로 계속 display

		TimeWatch_IncTimeCallBack();
		StopWatch_IncTimeCallBack();
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART2){
		Listener_UartCallBack();
	}
}

int ap_main()
{
	HAL_TIM_Base_Start_IT(&htim2); // timer 시작하라고 interrupt
//	LCD_writeStringXY(0, 2, "HELLO WORLD!");
//	LCD_writeStringXY(1, 2, "HELLO STM32!");
	while (1)
	{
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
}

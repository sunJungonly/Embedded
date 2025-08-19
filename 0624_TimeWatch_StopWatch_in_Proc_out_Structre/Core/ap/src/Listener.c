/*
 * Listener.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */


#include "Listener.h"
#include <stdio.h>
#include "usart.h"

static void Listener_CheckButton();

void Listener_Init()
{
	Button_Init(&hBtnMode, GPIOB, GPIO_PIN_5);
	Button_Init(&hBtnRunStop, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnClear, GPIOA, GPIO_PIN_10);
}

void Listener_Excute()
{
	//	Listener_Uart_Rx();
	Listener_CheckButton();
}


void Listener_CheckButton()
{
	char str = 0;
	inputData_TypeDef inputData;
	HAL_UART_Receive(&huart2, (uint8_t *)&str, 1, 100);

	if (Button_GetState(&hBtnMode) == ACT_RELEASED || (str == 'm' )) {
		inputData.id = MODE;
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData); //data 가공해서 전달
		str = 0;

	}
	else if (Button_GetState(&hBtnRunStop) == ACT_PUSHED || (str == 'r' )|| (str == 's' )) {
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
		str = 0;

	}
	else if (Button_GetState(&hBtnClear) == ACT_PUSHED || (str == 'c')) {
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
		str = 0;

	}
}

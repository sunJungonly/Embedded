/*
 * Listener.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#include "Listener.h"
#include <stdio.h>
#include "usart.h"

static void Listener_CheckButton(); // static으로 선언하면 외부에서 호출 못함
static void Listener_CheckUart();

static uint8_t rcvData = 0;
static Que_TypeDef uartRxQue;

void Listener_Init()
{
	Button_Init(&hBtnMode, GPIOB, GPIO_PIN_5);
	Button_Init(&hBtnRunStop, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnClear, GPIOA, GPIO_PIN_10);
	Que_Init(&uartRxQue);
	HAL_UART_Receive_IT(&huart2, &rcvData, 1); // uart recv interrupt Enable
}

void Listener_Excute() // btn이 눌렸나만 감시
{
	Listener_CheckButton();
	Listener_CheckUart();
}

void Listener_CheckButton()
{
	static uint32_t prevChkBtnTime = 0;
	uint32_t curTick = HAL_GetTick(); // 1ms마다 tick++해주는 함수
	if(curTick - prevChkBtnTime < 100){ // 100ms 미만이면
		return; // 빠져나와라
	}
	prevChkBtnTime = curTick;

	inputData_TypeDef inputData;
//	char command;
//	HAL_UART_Receive(&huart2, (uint8_t *)&command, 1, 10);

	if((Button_GetState(&hBtnMode) == ACT_RELEASED)){ // 버튼 눌리면
		inputData.id = MODE; // 가공 해서
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData); // 메세지 던지기
	}
	else if((Button_GetState(&hBtnRunStop) == ACT_PUSHED)){
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
	else if((Button_GetState(&hBtnClear) == ACT_PUSHED)){
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
}

void Listener_CheckUart()
{
	if(isQueEmpty(&uartRxQue)){
		return;
	}
	int uartRxData = deQue(&uartRxQue);

	inputData_TypeDef inputData;

	if(uartRxData == 'm'){ // 버튼 눌리면
		inputData.id = MODE; // 가공 해서
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData); // 메세지 던지기
	}
	else if(uartRxData == 'r'){
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
	else if(uartRxData == 's'){
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
	else if(uartRxData == 'c'){
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
}

void Listener_UartCallBack()
{
	enQue(&uartRxQue, rcvData);
	HAL_UART_Receive_IT(&huart2, &rcvData, 1); // interrupt enable
}

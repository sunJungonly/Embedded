/*
 * Listener_StopWatch.c
 *
 *  Created on: Jul 3, 2025
 *      Author: kccistc
 */


#include "Listener_StopWatch.h"

Button_Handler_t hBtnRunStop;
Button_Handler_t hBtnClear;

void Listener_StopWatch_CheckButton();

void Listener_StopWatchInit()
{
	//button init
	Button_Init(&hBtnRunStop, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnClear, GPIOA, GPIO_PIN_10);
}

void Listener_StopWatchExcute()
{
	//check button event
	Listener_StopWatch_CheckButton();
}

void Listener_StopWatch_CheckButton()
{
	if (Button_GetState(&hBtnRunStop) == ACT_PUSHED){
		osMessagePut(stopWatchEventMsgBox, EVENT_RUN_STOP, 0);
	}
	else if (Button_GetState(&hBtnClear) == ACT_PUSHED){
		osMessagePut(stopWatchEventMsgBox, EVENT_CLEAR, 0);
	}
}


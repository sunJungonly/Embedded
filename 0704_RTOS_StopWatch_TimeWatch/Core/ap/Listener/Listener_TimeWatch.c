/*
 * Listener_TimeWatch.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Listener_TimeWatch.h"

Button_Handler_t hBtnTimeModify;
Button_Handler_t hBtnTimePlus;

void Listener_TimeWatch_CheckButton();

void Listener_TimeWatchInit()
{
	//button init
	Button_Init(&hBtnTimeModify, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnTimePlus, GPIOA, GPIO_PIN_10);
}

void Listener_TimeWatchExcute()
{
	//check button event
	Listener_TimeWatch_CheckButton();
}

void Listener_TimeWatch_CheckButton()
{
	if (Button_GetState(&hBtnTimeModify) == ACT_RELEASED){
		osMessagePut(timeWatchEventMsgBox, EVENT_TIME_MODIFY, 0);
	}
	else if (Button_GetState(&hBtnTimePlus) == ACT_RELEASED){
		osMessagePut(timeWatchEventMsgBox, EVENT_TIME_SET, 0);
	}
}

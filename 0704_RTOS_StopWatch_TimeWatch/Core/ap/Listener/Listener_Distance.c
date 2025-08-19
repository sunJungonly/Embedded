/*
 * Listener_Distance.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */
#include "Listener_Distance.h"

Button_Handler_t hBtnDistance;

void Listener_Distance_CheckButton();

void Listener_DistanceInit()
{
	Sonic_Init();
	Button_Init(&hBtnDistance, GPIOB, GPIO_PIN_3);
}

void Listener_DistanceExcute()
{
	Listener_Distance_CheckButton();
}


void Listener_Distance_CheckButton()
{
	if (Button_GetState(&hBtnDistance) == ACT_RELEASED){
		osMessagePut(distanceEventMsgBox, EVENT_DISTANCE, 0);
	}
}

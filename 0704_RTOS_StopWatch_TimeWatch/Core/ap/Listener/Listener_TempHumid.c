/*
 * Listener_TempHumid.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Listener_TempHumid.h"

Button_Handler_t hBtnTemp;
Button_Handler_t hBtnHumid;

void Listener_TempHumid_CheckButton();

void Listener_TempHumidInit()
{
	dht11_Init(&htim2, GPIOA, GPIO_PIN_8); //TIM3, A8
//	dht11_Init(htim, port, pin)
	Button_Init(&hBtnTemp, GPIOB, GPIO_PIN_3); // mode
	Button_Init(&hBtnHumid, GPIOA, GPIO_PIN_10); // 측정
}

void Listener_TempHumidExcute()
{
	Listener_TempHumid_CheckButton();
}

void Listener_TempHumid_CheckButton()
{
	if (Button_GetState(&hBtnTemp) == ACT_PUSHED){
		osMessagePut(tempEventMsgBox, EVENT_TEMP, 0);
	}
	else if (Button_GetState(&hBtnHumid) == ACT_PUSHED){
		osMessagePut(tempEventMsgBox, EVENT_HUMID, 0);
	}
}

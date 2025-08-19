/*
 * Listener.c
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */


#include "Listener.h"
#include "usart.h"

static void Listener_CheckButton();
static void Listener_CheckUart();
static void Listener_CheckSonic();

static uint8_t rcvData = 0;
static Que_TypeDef uartRxQue;

void Listener_Init()
{
	Button_Init(&hBtnMode, GPIOB, GPIO_PIN_5);
	Button_Init(&hBtnRunStop, GPIOB, GPIO_PIN_3);
	Button_Init(&hBtnClear, GPIOA, GPIO_PIN_10);

	Que_Init(&uartRxQue);
	HAL_UART_Receive_IT(&huart2, &rcvData, 1); // uart recv interrupt enable
}

void Listener_Excute()
{
	Listener_CheckButton();
	Listener_CheckUart();
	Listener_CheckSonic();
}

void Listener_CheckButton()
{
	static uint32_t prevChkBtnTime = 0;
	uint32_t curTick = HAL_GetTick();
	if (curTick - prevChkBtnTime < 100) {
		return;
	}

	inputData_TypeDef inputData;

	prevChkBtnTime = curTick;

	if (Button_GetState(&hBtnMode) == ACT_RELEASED) {
		inputData.id = MODE;
		inputData.data = MODE_ACT;
		Controller_SetInputData(inputData);
		//		Motor_Start();
		//		Servo_SetAngle(0);
		//		HAL_Delay(500);
		//		Servo_SetAngle(90);
		//		HAL_Delay(500);
	}
	else if (Button_GetState(&hBtnRunStop) == ACT_PUSHED) {
		inputData.id = STOPWATCH_RUN_STOP;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
	else if (Button_GetState(&hBtnClear) == ACT_PUSHED) {
		inputData.id = STOPWATCH_CLEAR;
		inputData.data = STOPWATCH_ACT;
		Controller_SetInputData(inputData);
	}
}



void Listener_CheckUart()
{
	static char buffer[5] = {0};  // 최대 4자리 + 널
	static int idx = 0;

	while (!isQueEmpty(&uartRxQue))  // 큐에 남은 게 있으면 다 꺼냄
	{
		char rx = deQue(&uartRxQue);

		if (rx >= '0' && rx <= '9' && idx < 4)
		{
			buffer[idx++] = rx;
		}

		if (idx == 4)
		{
			buffer[4] = '\0';  // null 종료

			int hour = (buffer[0] - '0') * 10 + (buffer[1] - '0');
			int min  = (buffer[2] - '0') * 10 + (buffer[3] - '0');

			Controller_rcvAlarmTime(hour, min);

			idx = 0;
			break;  // 여기 중요!
		}
	}

}

static void Listener_CheckSonic()
{
    static uint32_t prevTrigTime = 0;
    uint32_t curTick = HAL_GetTick();

    if (curTick - prevTrigTime < 500)  // 0.5초 주기
        return;

    prevTrigTime = curTick;

    // 1. Trig 신호 주기
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
    delay_us(10);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);

    // 2. 거리 측정
    uint16_t dist = Sonic_GetDist();

    // 3. Controller에 거리 전달
    Controller_US_DistComp(dist);
}

void Listener_UartCallBack()
{
	enQue(&uartRxQue, rcvData);
	HAL_UART_Receive_IT(&huart2, &rcvData, 1); // interrupt enable
}

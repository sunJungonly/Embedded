/*
 * Controller.c
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */
#include "Controller.h"
#include <stdio.h>


typedef enum {S_TIME_WATCH, S_STOP_WATCH} watchModeState_t;

inputData_TypeDef controlData = {0};
static watchModeState_t modeState = TIME_WATCH;
static watch_t alarmTime;
BuzzerState buzzerState = BUZZ_IDLE;
//static BuzzerState buzzerState = BUZZ_IDLE;
static uint32_t alarmStartTick = 0;

void Controller_Mode();

void Controller_Excute()
{
	Controller_Mode();

}

void Controller_SetInputData(inputData_TypeDef inputData)
{
	if (inputData.id == MODE) {
		controlData.id = MODE;
		controlData.data = MODE_ACT;
	}
	else if (inputData.id == STOPWATCH_RUN_STOP) {
		controlData.id = STOPWATCH_RUN_STOP;
		controlData.data = STOPWATCH_ACT;
	}
	else if (inputData.id == STOPWATCH_CLEAR) {
		controlData.id = STOPWATCH_CLEAR;
		controlData.data = STOPWATCH_ACT;
	}
}

void Controller_Mode()
{
	switch(modeState)
	{
	case S_TIME_WATCH:
		if (controlData.id == MODE) {
			controlData.id = NO_CONTROL;
			modeState = S_STOP_WATCH;
		}
		TimeWatch_Excute();
		break;
	case S_STOP_WATCH:
		if (controlData.id == MODE) {
			controlData.id = NO_CONTROL;
			modeState = S_TIME_WATCH;
		}
		StopWatch_Excute();
		break;
	}
}

void Controller_rcvAlarmTime(uint8_t hour, uint8_t min)
{
	alarmTime.hour = hour;
	alarmTime.min  = min;
	printf("ALARM: %02d:%02d\n", alarmTime.hour, alarmTime.min);
}


uint16_t Controller_NotifyPresenter() //presenter에 uart로 벋은 알람시각 전송
{
	//	alarmTime.hour = hour;
	//	alarmTime.min = min;

	//	int alarmTime = hour*60 + min;
	//	return alarmTime;
	return alarmTime.hour * 60 + alarmTime.min;
	//	Presenter_LcdAlarmSet(alarmTime.hour, alarmTime.min);
}


uint16_t Controller_CompAlarmTime()
{

	watch_t now = Timewatch_GetCurrentTime();

	int currentTotalMin = now.hour * 60 + now.min;
	int alarmTotalMin = alarmTime.hour * 60 + alarmTime.min;

	int diff = alarmTotalMin - currentTotalMin;
	if (diff < 0) diff += 24*60;
	printf("DIFF: %d min\n", diff);
	return diff;
	//	Presenter_LcdRemainingTime(diff);
}

uint16_t Controller_SetAlarmTime()// 알람이 울리는 지 결정
{
	watch_t now = Timewatch_GetCurrentTime();

	if (now.hour == alarmTime.hour && now.min == alarmTime.min && now.sec == 0) return 1;
	else return 0;
}

void Controller_US_DistComp(uint16_t distance)
{
	//   if(buzzerState == BUZZ_ACTIVE && distance < 10){
	//      Presenter_Buzzer_Off();
	//      buzzerState = BUZZ_OFF;
	//   }
	if (buzzerState == BUZZ_ACTIVE && distance < 10) {
		Presenter_Buzzer_Off();
		buzzerState = BUZZ_OFF;
//		Motor_Stop();   // 추가: 모터도 멈추기
	}
}

void Controller_AlarmTick()
{
	uint32_t now = HAL_GetTick();

	switch(buzzerState)
	{
	case BUZZ_IDLE:
		if (buzzerState == BUZZ_IDLE) { // if(isAlarmTime(now)){
			//         Presenter_Buzzer_On();
			alarmStartTick = now;
			buzzerState = BUZZ_ACTIVE;
		}
		break;
	case BUZZ_ACTIVE:
		//      Presenter_Buzzer_On();
		break;
	case BUZZ_OFF:
		break;
	}
}

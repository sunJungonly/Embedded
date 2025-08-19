/*
 * Presenter.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#include "Presenter.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"
#include "stopWatch.h"
#include "timeWatch.h"

static void Presenter_DispTimeWatch(watch_t watchData);
static void Presenter_DispStopWatch(watch_t watchData);
static void Presenter_DispFndStopWatch(watch_t watchData);
static void Presenter_DispFndTimeWatch(watch_t watchData);
void Presenter_DispMonitorTimeWatch(watch_t watchData);
void Presenter_DispMonitorStopWatch(watch_t watchData);
//void Presenter_DispLcdTimeWatch(watch_t watchData);
//void Presenter_DispLcdStopWatch(watch_t watchData);
void Presenter_LcdAlarmSet(watch_t alarmTime);
void Presenter_LcdRemainingTime(watch_t diff);

static watch_t dispData = { TIME_WATCH, 0, 0, 0, 0 };

void Presenter_Init()
{
	LCD_Init(&hi2c1);
}

void Presenter_OutData(watch_t watchData) // 시계 data or stopwatch data
{
	memcpy(&dispData, &watchData, sizeof(watch_t));
}

void Presenter_Excute(watch_t alarmTime, watch_t diff)
{
	Presenter_LcdAlarmSet(alarmTime);
	Presenter_LcdRemainingTime(diff);
	if(dispData.id == TIME_WATCH){
		Presenter_DispTimeWatch(dispData);
	}
	else { // STOP_WATCH
		Presenter_DispStopWatch(dispData);
	}
//	Presenter_DispLcdTimeWatch(timeWatch);
//	Presenter_DispLcdStopWatch(stopWatch);

}

void Presenter_DispTimeWatch(watch_t watchData)
{
	Presenter_DispFndTimeWatch(watchData);
	Presenter_DispMonitorTimeWatch(watchData);
}

void Presenter_DispStopWatch(watch_t watchData)
{
	Presenter_DispFndStopWatch(watchData);
	Presenter_DispMonitorStopWatch(watchData);
}

void Presenter_DispFndTimeWatch(watch_t watchData)
{
	FND_WriteData(watchData.hour * 100 + watchData.min);

	FND_WriteDp(FND_DP_1000|FND_DP_10, FND_DP_OFF);

	if(watchData.msec < 500) FND_WriteDp(FND_DP_100, FND_DP_ON);
	else FND_WriteDp(FND_DP_100, FND_DP_OFF);
}

void Presenter_DispFndStopWatch(watch_t watchData)
{
	FND_WriteData((watchData.min % 10 * 1000) + (watchData.sec * 10) + (watchData.msec/100));

	FND_WriteDp(FND_DP_100|FND_DP_1, FND_DP_OFF);

	if (watchData.msec / 10 % 10 < 5){
	   FND_WriteDp(FND_DP_10, FND_DP_ON);
	}
	else{
	   FND_WriteDp(FND_DP_10, FND_DP_OFF);
	}
    if (watchData.msec < 500){
       FND_WriteDp(FND_DP_1000, FND_DP_ON);
    }
    else{
       FND_WriteDp(FND_DP_1000, FND_DP_OFF);
    }
}

void Presenter_DispMonitorTimeWatch(watch_t watchData)
{
	char str[50];
	sprintf(str, "Time Watch : %02d:%02d:%02d:%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	char str1[50];
	sprintf(str1, "Time Watch : %02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

void Presenter_DispMonitorStopWatch(watch_t watchData)
{
	char str[50];
	sprintf(str, "Stop Watch : %02d:%02d:%02d:%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	char str2[50];
	sprintf(str2, "%02d:%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

//void Presenter_DispLcdTimeWatch(watch_t watchData)
//{
//	char str1[50];
//	sprintf(str1, "%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec);
//	LCD_writeStringXY(0, 2, str1);
//}

//void Presenter_DispLcdStopWatch(watch_t watchData)
//{
//	char str2[50];
//	sprintf(str2, "%02d:%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec, watchData.msec/10);
//	LCD_writeStringXY(1, 2, str2);
//}

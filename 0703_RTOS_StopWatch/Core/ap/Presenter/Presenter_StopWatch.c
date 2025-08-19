/*
 * Presenter_StopWatch.c
 *
 *  Created on: Jul 3, 2025
 *      Author: kccistc
 */


#include "Presenter_StopWatch.h"
#include <stdio.h>
#include <string.h>

void Presenter_StopWatch_FND(stopWatch_t StopWatchData);
void Presenter_StopWatch_LCD(stopWatch_t StopWatchData);

void Presenter_StopWatchInit()
{
	LCD_Init(&hi2c1);
}

void Presenter_StopWatchExcute()
{
	stopWatch_t StopWatchData;
	stopWatch_t *pStopWatchData;

	osEvent evt = osMailGet(stopWatchDataMailBox, osWaitForever);
	if (evt.status == osEventMail){
		pStopWatchData = evt.value.p;
		memcpy(&StopWatchData, pStopWatchData, sizeof(stopWatch_t));
		osMailFree(stopWatchDataMailBox, pStopWatchData);
	}
		Presenter_StopWatch_FND(StopWatchData);
		Presenter_StopWatch_LCD(StopWatchData);
}

void Presenter_StopWatch_FND(stopWatch_t StopWatchData)
{
	FND_WriteData(StopWatchData.min%10*100 + StopWatchData.sec%100*10 +StopWatchData.msec/100);

	if (StopWatchData.msec%100 < 50){
		FND_WriteDp(FND_DP_10, FND_DP_ON);
	}
	else {
		FND_WriteDp(FND_DP_10, FND_DP_OFF);
	}
	if (StopWatchData.msec < 500){
		FND_WriteDp(FND_DP_1000, FND_DP_ON);
	}
	else {
		FND_WriteDp(FND_DP_1000, FND_DP_OFF);
	}
}

void Presenter_StopWatch_LCD(stopWatch_t StopWatchData)
{
	char str[30];
	static eStopWatchState_t prevStopWatchState = 10;
	eStopWatchState_t stopWatchState =	Model_GetStopWatchState();
	if (stopWatchState != prevStopWatchState){
		prevStopWatchState = stopWatchState;
		if (stopWatchState ==  S_STOPWATCH_STOP){
			sprintf(str, "STOP");
		}
		if (stopWatchState ==  S_STOPWATCH_RUN){
			sprintf(str, "RUN ");
		}
		if (stopWatchState ==  S_STOPWATCH_CLEAR){
			sprintf(str, "CLEAR");
		}
		LCD_writeStringXY(0, 0, str);
	}

	sprintf(str, "%02d:%02d:%02d:%02d", StopWatchData.hour, StopWatchData.min, StopWatchData.sec, StopWatchData.msec/10);
	LCD_writeStringXY(1, 0, str);
}

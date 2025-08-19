/*
 * Controller.c
 *
 *  Created on: Jul 3, 2025
 *      Author: kccistc
 */


#include "Controller.h"

void Controller_CheckEventMode();

void Controller_Init()
{
	TimeWatch_Init();
	StopWatch_Init();
	Distance_Init();
	TempHumid_Init();
}

void Controller_Excute()
{
	eModeState_t state = Model_GetModeState();

	switch (state)
	{
	case S_TIMEWATCH_MODE:
		TimeWatch_Excute();
		break;
	case S_STOPWATCH_MODE:
		StopWatch_Excute();
		break;
	case S_DISTANCE_MODE:
		Distance_Excute();
		break;
	case S_TEMP_HUMID_MODE:
		TempHumid_Excute();
		break;
	}

	Controller_CheckEventMode();
}

void Controller_CheckEventMode()
{
	osEvent evt = osMessageGet(modeEventMsgBox, 0);
	uint16_t evtState;

	if (evt.status == osEventMessage){
		evtState = evt.value.v;
		if(evtState != EVENT_MODE){
			return;
		}

		eModeState_t state = Model_GetModeState();

		if(state == S_TIMEWATCH_MODE){
			Model_SetModeState(S_STOPWATCH_MODE);
			stopWatch_t *pStopWatchData = osMailAlloc(stopWatchDataMailBox, 0);
			memcpy(pStopWatchData, &stopWatchData, sizeof(stopWatch_t));
			osMailPut(stopWatchDataMailBox, pStopWatchData);
		}
		else if(state == S_STOPWATCH_MODE){
			Model_SetModeState(S_DISTANCE_MODE);
			timeWatch_t *pTimeWatchData = osMailAlloc(timeWatchDataMailBox, 0);
			memcpy(pTimeWatchData, &timeWatchData, sizeof(timeWatch_t));
			osMailPut(timeWatchDataMailBox, pTimeWatchData);
		}
		else if(state == S_DISTANCE_MODE){
			Model_SetModeState(S_TEMP_HUMID_MODE);
			us_distance_t *pDistData = osMailAlloc(distanceDataMailBox, 0);
			memcpy(pDistData, &distData, sizeof(us_distance_t));
			osMailPut(distanceDataMailBox, pDistData);
		}
		else if(state == S_TEMP_HUMID_MODE){
			Model_SetModeState(S_TIMEWATCH_MODE);
			temp_t *pTempData = osMailAlloc(tempDataMailBox, 0);
			memcpy(pTempData, &tempData, sizeof(temp_t));
			osMailPut(tempDataMailBox, pTempData);
		}
	}
}

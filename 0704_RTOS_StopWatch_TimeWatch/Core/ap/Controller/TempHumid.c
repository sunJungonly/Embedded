/*
 * TempHumid.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#include "TempHumid.h"
#include <string.h>
#include "cmsis_os.h"

temp_t tempData;

void TempHumid_temp();
void TempHumid_humid();
void TempHumid_return();

void TempHumid_Init()
{
	tempData.temp = 0;
	tempData.humid = 0;

	temp_t *pTempData = osMailAlloc(tempDataMailBox, 0);
	memcpy(pTempData, &tempData, sizeof(temp_t));
	osMailPut(tempDataMailBox, pTempData);
}

void TempHumid_Excute()
{
	eTempState_t state = Model_GetTempState();

	switch(state)
	{
	case S_TEMP:
		TempHumid_temp();
		break;
	case S_HUMID:
		TempHumid_humid();
		break;
	default:
		break;
	}
}

void TempHumid_temp()
{
	osEvent evt = osMessageGet(tempEventMsgBox, 0); //0이면 nonblocking 있나 없나 체크하고 바로 넘어감
	uint16_t evtState;

	if (evt.status == osEventMessage){
		evtState = evt.value.v;

		if(evtState == EVENT_HUMID){ // 측정 버튼
			dht11_flag = 1;
			dht11_CallBack();
			TempHumid_return();
		}
		else if(evtState == EVENT_TEMP){ // mode 버튼
			Model_SetTempState(S_HUMID);
		}
		else dht11_flag = 0;
	}
}

void TempHumid_humid()
{
	osEvent evt = osMessageGet(tempEventMsgBox, 0); //0이면 nonblocking 있나 없나 체크하고 바로 넘어감
	uint16_t evtState;

	if (evt.status == osEventMessage){
		evtState = evt.value.v;

		if(evtState == EVENT_HUMID){ // 측정 버튼
			dht11_flag = 1;
			dht11_CallBack();
			TempHumid_return();
		}
		else if(evtState == EVENT_TEMP){ // mode 버튼
			Model_SetTempState(S_TEMP);
		}
		else dht11_flag = 0;
	}
}

void TempHumid_return()
{
	tempData.temp = dht11_GetTemp();
	tempData.humid = dht11_GetHumid();

	temp_t *pTempData = osMailAlloc(tempDataMailBox, 0);
	memcpy(pTempData, &tempData, sizeof(temp_t));
	osMailPut(tempDataMailBox, pTempData);
}

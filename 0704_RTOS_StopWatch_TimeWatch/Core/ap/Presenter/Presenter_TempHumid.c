/*
 * Presenter_TempHumid.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Presenter_TempHumid.h"
#include <stdio.h>
#include <string.h>

void Presenter_TempHumid_FND(temp_t TempData);
void Presenter_TempHumid_LCD(temp_t TempData);

void Presenter_TempHumidInit()
{
	LCD_Init(&hi2c1);
}

void Presenter_TempHumidExcute()
{
	static temp_t TempData;
	temp_t *pTempData;

	osEvent evt = osMailGet(tempDataMailBox, 0);
	if (evt.status == osEventMail){
		pTempData = evt.value.p;
		memcpy(&TempData, pTempData, sizeof(temp_t));
		osMailFree(tempDataMailBox, pTempData);

		Presenter_TempHumid_FND(TempData);
		Presenter_TempHumid_LCD(TempData);
	}
}

void Presenter_TempHumid_FND(temp_t TempData)
{
	static eTempState_t prevTempState = 10;
	eTempState_t tempState =	Model_GetTempState();
	if (tempState != prevTempState){
		prevTempState = tempState;
		if (tempState ==  S_TEMP){
			FND_WriteData(TempData.temp >> 8);
		}
		else if (tempState ==  S_HUMID){
			FND_WriteData(TempData.humid >> 8);
		}
	}
}

void Presenter_TempHumid_LCD(temp_t TempData)
{
	char str[30];
	char str1[30];
	static eTempState_t prevTempState = 10;
	eTempState_t tempState = Model_GetTempState();
	if (tempState != prevTempState){
		prevTempState = tempState;
		if (tempState ==  S_TEMP){
			sprintf(str, "TEMP:   ");
			sprintf(str1, "%02d'C", TempData.temp >> 8);
		}
		else if (tempState ==  S_HUMID){
			sprintf(str, "HUMID:   ");
			sprintf(str1, "%02d%% ", TempData.humid >> 8);
		}
		LCD_writeStringXY(1, 0, str);
		LCD_writeStringXY(1, 7, str1);
	}
//	sprintf(str1, "%02d", tempData.temp);
}

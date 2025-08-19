/*
 * Presenter_Distance.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Presenter_Distance.h"
#include <stdio.h>
#include <string.h>

void Presenter_Distance_FND(us_distance_t DistanceData);
void Presenter_Distance_LCD(us_distance_t DistanceData);

void Presenter_DistanceInit()
{
	LCD_Init(&hi2c1);
}

void Presenter_DistanceExcute()
{
	static us_distance_t DistanceData;
	us_distance_t *pDistanceData;

	osEvent evt = osMailGet(distanceDataMailBox, 0);
	if (evt.status == osEventMail){
		pDistanceData = evt.value.p;
		memcpy(&DistanceData, pDistanceData, sizeof(us_distance_t));
		osMailFree(distanceDataMailBox, pDistanceData);

		Presenter_Distance_FND(DistanceData);
		Presenter_Distance_LCD(DistanceData);
	}
}


void Presenter_Distance_FND(us_distance_t distData)
{
	FND_WriteData(distData.dist);
}

void Presenter_Distance_LCD(us_distance_t distData)
{
	char str[30];
	static eDistanceState_t prevDistanceState = 10;
	eDistanceState_t distanceState =	Model_GetDistanceState();
	if (distanceState != prevDistanceState){
		prevDistanceState = distanceState;
		if (distanceState ==  S_US_DISTANCE){
//			sprintf(str, "DISTANCE");
		}
//		if (distanceState ==  S_US_MEASURE){
//			sprintf(str, "MEASURING");
//		}
//		LCD_writeStringXY(0, 11, str);
	}

	sprintf(str, "%d     ", distData.dist);
	LCD_writeStringXY(1, 0, str);
}

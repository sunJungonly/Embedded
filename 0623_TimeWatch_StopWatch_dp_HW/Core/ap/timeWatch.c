/*
 * timewatch.c
 *
 *  Created on: Jun 23, 2025
 *      Author: kccistc
 */

#include "timeWatch.h"

typedef struct {
	uint16_t msec;
	uint8_t sec;
	uint8_t min;
	uint8_t hour;
}timeWatch_t;

timeWatch_t timeWatch = {0, 0, 0, 12};
static int dot = 0;

void TimeWatch_IncTimeCallBack()
{
	if (timeWatch.msec < 1000-1){
		timeWatch.msec++;

		// 0.5초마다 dot on/off (toggle 방식)
		if (timeWatch.msec < 500) {
			dot = 0b0100;  // dot ON (예: 시:분 사이 점)
		} else {
			dot = 0b0000;  // dot OFF
		}

		return;
}
timeWatch.msec = 0;

if (timeWatch.sec < 60-1) {
	timeWatch.sec++;
	return;
}
timeWatch.sec = 0;

if (timeWatch.min < 60-1) {
	timeWatch.min++;
	return;
}
timeWatch.min = 0;

if (timeWatch.hour < 24-1) {
	timeWatch.hour++;
	return;
}
timeWatch.hour = 0;

}
void TimeWatch_Excute()
{
	FND_WriteData(timeWatch.hour*100 + timeWatch.min);
	FND_DP(dot);
}

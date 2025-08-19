/*
 * Distance.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Distance.h"
#include <string.h>
#include "cmsis_os.h"

us_distance_t distData;

void Driver_Distance();

void Distance_Init()
{
	distData.dist = 0;

	us_distance_t *pDistData = osMailAlloc(distanceDataMailBox, 0);
	memcpy(pDistData, &distData, sizeof(us_distance_t));
	osMailPut(distanceDataMailBox, pDistData);
}

void Driver_Distance()
{
	distData.dist = Sonic_GetDist();

	us_distance_t *pDistanceData = osMailAlloc(distanceDataMailBox, 0);
	memcpy(pDistanceData, &distData, sizeof(us_distance_t));
	osMailPut(distanceDataMailBox, pDistanceData);
}

void Distance_Excute()
{
//	eDistanceState_t state = Model_GetDistanceState();

	osEvent evt = osMessageGet(distanceEventMsgBox, 0); //0이면 nonblocking 있나 없나 체크하고 바로 넘어감
	uint16_t evtState;

	if (evt.status == osEventMessage){
		evtState = evt.value.v;

		if(evtState == EVENT_DISTANCE){
			Sonic_Trig();
			Driver_Distance();
		}
	}
}

//	static us_distance_t prevDistanceData;

//	if (memcmp(&distData, &prevDistanceData, sizeof(us_distance_t))){//memory compare //stopWatchData와 prevStopWatchData가 다르면 수행
//		memcpy(&prevDistanceData, &distData, sizeof(us_distance_t));
//		us_distance_t *pDistanceData = osMailAlloc(distanceDataMailBox, 0);
//		memcpy(pDistanceData, &distData, sizeof(us_distance_t));
//		osMailPut(distanceDataMailBox, pDistanceData);
//	}




/*
 * Model_Distance.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Model_Distance.h"


static eDistanceState_t distanceState = S_US_DISTANCE;

//us_distance_t dist;
//dist = Sonic_GetDist();

osMessageQId distanceEventMsgBox;
osMessageQDef(distanceEventQueue, 4, uint16_t);

osMailQId distanceDataMailBox;
osMailQDef(distanceDataQueue, 4, us_distance_t);

void Model_DistanceInit()
{
	distanceEventMsgBox = osMessageCreate(osMessageQ(distanceEventQueue), NULL);
	distanceDataMailBox = osMailCreate(osMailQ(distanceDataQueue), NULL);
}

void Model_SetDistanceState(eDistanceState_t state)//상태 저장하는
{
	distanceState = state;
}

eDistanceState_t Model_GetDistanceState()
{
	return distanceState;
}

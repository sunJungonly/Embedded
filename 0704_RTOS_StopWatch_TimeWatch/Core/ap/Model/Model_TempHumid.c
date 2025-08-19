/*
 * Model_TempHumid.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */


#include "Model_TempHumid.h"

static eTempState_t tempState = S_TEMP;

osMessageQId tempEventMsgBox;
osMessageQDef(tempEventQueue, 4, uint16_t);

osMailQId tempDataMailBox;
osMailQDef(tempDataQueue, 4, temp_t);

void Model_TempInit()
{
	tempEventMsgBox = osMessageCreate(osMessageQ(tempEventQueue), NULL);
	tempDataMailBox = osMailCreate(osMailQ(tempDataQueue), NULL);
}

void Model_SetTempState(eTempState_t state)//상태 저장하는
{
	tempState = state;
}

eTempState_t Model_GetTempState()
{
	return tempState;
}

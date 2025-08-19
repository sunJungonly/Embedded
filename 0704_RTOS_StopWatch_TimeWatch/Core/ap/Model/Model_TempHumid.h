/*
 * Model_TempHumid.h
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#ifndef AP_MODEL_MODEL_TEMPHUMID_H_
#define AP_MODEL_MODEL_TEMPHUMID_H_

#include <stdint.h>
#include "cmsis_os.h"

typedef enum {
	S_TEMP,
	S_HUMID
} eTempState_t;

typedef enum {EVENT_TEMP, EVENT_HUMID} eTemp_t;

typedef struct{
	uint16_t temp;
	uint16_t humid;
}temp_t;

extern osMessageQId tempEventMsgBox;
extern osMailQId tempDataMailBox;

void Model_TempInit();
void Model_SetTempState(eTempState_t state);
eTempState_t Model_GetTempState();

#endif /* AP_MODEL_MODEL_TEMPHUMID_H_ */

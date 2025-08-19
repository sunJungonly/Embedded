/*
 * TempHumid.h
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#ifndef AP_CONTROLLER_TEMPHUMID_H_
#define AP_CONTROLLER_TEMPHUMID_H_
#include <stdint.h>
#include "cmsis_os.h"
#include "Model_TempHumid.h"
#include "dht11.h"

extern temp_t tempData;

void TempHumid_Init();
void TempHumid_Excute();

#endif /* AP_CONTROLLER_TEMPHUMID_H_ */

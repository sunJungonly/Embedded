/*
 * Distance.h
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#ifndef AP_CONTROLLER_DISTANCE_H_
#define AP_CONTROLLER_DISTANCE_H_
#include "UltraSonic.h"
#include "Model_Distance.h"

extern us_distance_t distData;

void Distance_Init();
void Distance_Excute();

#endif /* AP_CONTROLLER_DISTANCE_H_ */

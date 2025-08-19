/*
 * UltraSonic.h
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_ULTRASONIC_ULTRASONIC_H_
#define DRIVER_ULTRASONIC_ULTRASONIC_H_

#include "stm32f4xx_hal.h"
#include "DWT.h"

void Sonic_Init();
void Sonic_Trig();
uint16_t Sonic_GetDist();

#endif /* DRIVER_ULTRASONIC_ULTRASONIC_H_ */

/*
 * spin.h
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_SPIN_H_
#define AP_INC_SPIN_H_

#include "stm32f4xx_hal.h"
#include "motor.h"
#include "tim.h"
#include "Button.h"

void Spin_Init();
void Spin_PowerOn();
void Spin_PowerOff();
void Spin_ChangeMode();
void Spin_Alarm();

#endif /* AP_INC_SPIN_H_ */

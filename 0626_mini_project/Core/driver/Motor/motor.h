/*
 * Motor.h
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#ifndef AP_INC_MOTOR_H_
#define AP_INC_MOTOR_H_

#include "stm32f4xx_hal.h"
#include "tim.h"

void Motor_Init(TIM_HandleTypeDef *hTim, uint32_t channel);
void Motor_Speed(uint32_t freq);
void Motor_Start();
void Motor_Stop();
void Servo_SetAngle(uint8_t angle);

#endif /* AP_INC_MOTOR_H_ */

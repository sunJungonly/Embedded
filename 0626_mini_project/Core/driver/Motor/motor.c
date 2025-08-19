/*
 * Motor.c
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#include "Motor.h"

static TIM_HandleTypeDef *hbuzzerTim;
static uint32_t buzzerTimChannel;

void Motor_Init(TIM_HandleTypeDef *hTim, uint32_t channel)
{
	hbuzzerTim = hTim;
	buzzerTimChannel = channel;
}

void Motor_Speed(uint32_t freq)
{
	__HAL_TIM_SET_AUTORELOAD(&htim1, 1000000/freq - 1);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 1000000/freq/2 - 1);
}

void Servo_SetAngle(uint8_t angle)  // angle: 0~180
{
    uint16_t pulse = 500 + ((angle * 2000) / 180);  // 500~2500us
    __HAL_TIM_SET_COMPARE(hbuzzerTim, buzzerTimChannel, pulse);
}

void Motor_Start()
{
	HAL_TIM_PWM_Start(hbuzzerTim, buzzerTimChannel);
}

void Motor_Stop()
{
	HAL_TIM_PWM_Stop(hbuzzerTim, buzzerTimChannel);
}

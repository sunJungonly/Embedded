/*
 * UltraSonic.c
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#include "UltraSonic.h"

void Sonic_Init()
{
	DWT_Init();
}

void Sonic_Trig() // 10us GPIO_OUT high
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);   // trig signal
	delay_us(10);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // trig signal
}

uint16_t Sonic_GetDist()
{
//	uint32_t start_time = 0, end_time = 0;
//	while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_RESET);
//
//	start_time = DWT->CYCCNT;
//
//	while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_SET);



    uint32_t timeout = 100000;  // 적당한 카운트 수(조절 필요)
    uint32_t count = 0;

    while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_RESET)
    {
        if (++count > timeout) return 0;  // 타임아웃 발생, 거리 0 반환
    }

    uint32_t start_time = DWT->CYCCNT;

    count = 0;
    while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == GPIO_PIN_SET)
    {
        if (++count > timeout) return 0;  // 타임아웃 발생, 거리 0 반환
    }

    uint32_t end_time = DWT->CYCCNT;

	uint32_t cycles = end_time - start_time;
	uint32_t duration_us = cycles / (SystemCoreClock / 1000000);

	float distance = duration_us * 0.017;

	return distance;
}

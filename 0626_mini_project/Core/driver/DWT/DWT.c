/*
 * DWT.c
 *
 *  Created on: Jun 26, 2025
 *      Author: kccistc
 */

#include "DWT.h"

void DWT_Init()
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;  // DWT 접근 허용
	DWT->CYCCNT = 0;                                 // 초기화
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;             // CYCCNT 활성화
}

void delay_us(uint32_t us)
{
	uint32_t cycles = us * (SystemCoreClock / 1000000);
	uint32_t start = DWT->CYCCNT;
	while((DWT->CYCCNT - start) < cycles);
}

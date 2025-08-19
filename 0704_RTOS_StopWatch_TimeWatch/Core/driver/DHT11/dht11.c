/*
 * dht11.c
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#include "dht11.h"
static void microDelay(uint16_t delay);
static void set_dht11_gpio_mode(uint8_t pMode);
static void dht11_SendStartSignal();
static int dht11_RecvResponse();
static int dht11_RecvBitData();
int dht11_flag=0;
static TypeDef_Dht11_t dht;
enum {
	INPUT, OUTPUT
};

void microDelay(uint16_t delay) {
	__HAL_TIM_SET_COUNTER(dht.htim, 0);
	while (__HAL_TIM_GET_COUNTER(dht.htim) < delay)
		;
}

void dht11_Init(TIM_HandleTypeDef *htim, GPIO_TypeDef *port, uint16_t pin) {
	dht.htim = htim;
	dht.port = port;
	dht.pin = pin;
}

void set_dht11_gpio_mode(uint8_t pMode) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	if (pMode == OUTPUT) {
		GPIO_InitStruct.Pin = dht.pin;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(dht.port, &GPIO_InitStruct);
	} else if (pMode == INPUT) {
		GPIO_InitStruct.Pin = dht.pin;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(dht.port, &GPIO_InitStruct);
	}
}

void dht11_CallBack() {
	if(!dht11_flag) return;
	uint8_t Data[40];
	uint8_t bit;
	uint8_t humIntVal, tempIntVal, humDeciVal, tempDeciVal, parityVal,
			genParity;
	dht11_SendStartSignal();
	if (dht11_RecvResponse() == -1)
		return;
	for (int i = 0; i < 40; i++) {
		bit = dht11_RecvBitData();
		if (bit == -1)
			return;
		Data[i] = bit;
	}
	for (int i = 0; i < 8; i++) {
		humIntVal <<= 1;
		humIntVal |= Data[i];
	}
	for (int i = 8; i < 16; i++) {
		humDeciVal <<= 1;
		humDeciVal |= Data[i];
	}
	for (int i = 16; i < 24; i++) {
		tempIntVal <<= 1;
		tempIntVal |= Data[i];
	}
	for (int i = 24; i < 32; i++) {
		tempDeciVal <<= 1;
		tempDeciVal |= Data[i];
	}

	for (int i = 32; i < 40; i++) {
		parityVal <<= 1;
		parityVal |= Data[i];
	}

	genParity = humIntVal + humDeciVal + tempIntVal + tempDeciVal;

	if (genParity == parityVal) {
		dht.temperature_int = tempIntVal;
		dht.humidty_int = humIntVal;
		dht.temperature_decimal = tempDeciVal;
		dht.humidty_decimal = humDeciVal;
	}
	//__enable_irq(); //enable all interrupts
	dht11_flag = 0;
}

void dht11_SendStartSignal() {
	set_dht11_gpio_mode(OUTPUT); // 출력모드
	HAL_GPIO_WritePin(dht.port, dht.pin, GPIO_PIN_RESET); // 출력:0
	HAL_Delay(18);					//18ms

	//__disable_irq();			// 정확한 타이밍을 위한 IRQ 동작해제(다른 인터럽트 해제), 필요한지 아직 모름;

	HAL_GPIO_WritePin(dht.port, dht.pin, GPIO_PIN_SET); // 출력:1
	microDelay(40);

	set_dht11_gpio_mode(INPUT);  // 이제 입력모드
}

int dht11_RecvResponse() {
	uint16_t mTime1 = 0, mTime2 = 0;
	__HAL_TIM_SET_COUNTER(dht.htim, 0);			//set timer counter to zero
	while (HAL_GPIO_ReadPin(dht.port, dht.pin) == GPIO_PIN_SET) { // 0이면 지나감
		if ((uint16_t) __HAL_TIM_GET_COUNTER(dht.htim) > 500) { // 500us 지나면 에러
			//__enable_irq();
			return -1;
		}
	}
	__HAL_TIM_SET_COUNTER(dht.htim, 0);
	while (HAL_GPIO_ReadPin(dht.port, dht.pin) == GPIO_PIN_RESET) { //1되야 지나감
		if ((uint16_t) __HAL_TIM_GET_COUNTER(dht.htim) > 500) {
			//__enable_irq();
			return -1;
		}
	}
	mTime1 = (uint16_t) __HAL_TIM_GET_COUNTER(dht.htim);
	__HAL_TIM_SET_COUNTER(dht.htim, 0);
	while (HAL_GPIO_ReadPin(dht.port, dht.pin) == GPIO_PIN_SET) { // 0되야 지나감
		if ((uint16_t) __HAL_TIM_GET_COUNTER(dht.htim) > 500) {
			//__enable_irq();
			return -1;
		}
	}
	mTime2 = (uint16_t) __HAL_TIM_GET_COUNTER(dht.htim);

	//if answer is wrong return
	if (mTime1 < 60 && mTime1 > 100 && mTime2 < 60 && mTime2 > 100) {
		//__enable_irq();
		return -1;
	}
	return 1;
}

int dht11_RecvBitData() {
	uint16_t mTime1 = 0;
	__HAL_TIM_SET_COUNTER(dht.htim, 0);
	while (HAL_GPIO_ReadPin(dht.port, dht.pin) == GPIO_PIN_RESET) {
		if ((uint16_t) __HAL_TIM_GET_COUNTER(dht.htim) > 500) {
			//__enable_irq();
			return -1;
		}

	}
	__HAL_TIM_SET_COUNTER(dht.htim, 0);
	while (HAL_GPIO_ReadPin(dht.port, dht.pin) == GPIO_PIN_SET) {
		if ((uint16_t) __HAL_TIM_GET_COUNTER(dht.htim) > 500) {
			//__enable_irq();
			return -1;
		}

	}
	mTime1 = (uint16_t) __HAL_TIM_GET_COUNTER(dht.htim);

	//check pass time in high state
	//50us 이하면 0
	if (mTime1 < 50) {
		return 0;
	} else {	//이상이면 1
		return 1;
	}
}

uint16_t dht11_GetTemp() {
	return (dht.temperature_int << 8) + (dht.temperature_decimal);
}
uint16_t dht11_GetHumid() {
	return (dht.humidty_int << 8) + (dht.humidty_decimal);
}


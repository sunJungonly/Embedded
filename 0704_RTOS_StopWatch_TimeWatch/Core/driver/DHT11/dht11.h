/*
 * dht11.h
 *
 *  Created on: Jul 4, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_DHT11_DHT11_H_
#define DRIVER_DHT11_DHT11_H_

#include "stm32f4xx_hal.h"

typedef struct {
	GPIO_TypeDef *port;	///GPIO Port ex:GPIOA
	uint16_t pin; ///GPIO pin ex:GPIO_PIN_2
	TIM_HandleTypeDef *htim; /// timer for measure time ex:htim3
	uint8_t temperature_int; ///Temperature value
	uint8_t temperature_decimal;
	uint8_t humidty_int; ///humidity value
	uint8_t humidty_decimal; ///humidity value
	uint8_t check_sum;
} TypeDef_Dht11_t;
extern int dht11_flag;

void dht11_Init(TIM_HandleTypeDef *htim, GPIO_TypeDef *port, uint16_t pin);
void dht11_CallBack();
uint16_t dht11_GetTemp();
uint16_t dht11_GetHumid();

#endif /* DRIVER_DHT11_DHT11_H_ */

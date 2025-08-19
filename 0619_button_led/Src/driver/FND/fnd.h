/*
 * fnd.h
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_FND_FND_H_
#define DRIVER_FND_FND_H_
#include <stdint.h>
#include "stm32f411xe.h"
#include "GPIO.h"

typedef struct {
	GPIO_TypeDef *GPIOx; //GPIO자페가 주소라서 * 해야됨
	uint32_t pinNum;
	uint32_t prevState;
}fnd_Handler_t;



void fnd_init();
void fnd_font(uint8_t font);

void fnd_comm(uint8_t comm);

void split_digits(uint16_t num);

void FND_Update(uint16_t num);

#endif /* DRIVER_FND_FND_H_ */

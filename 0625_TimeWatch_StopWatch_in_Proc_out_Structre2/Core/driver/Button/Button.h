/*
 * Button.h
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_BUTTON_BUTTON_H_
#define DRIVER_BUTTON_BUTTON_H_
#include "stm32f4xx_hal.h" // HAL Driver 불러오기 !!

typedef enum { NO_ACT, ACT_PUSHED, ACT_RELEASED } button_state_t;

typedef struct{
	GPIO_TypeDef *GPIOx;
	uint16_t pinNum;
	uint32_t prevState; // prevState가 static이라서 독립적인 메모리인데 버튼마다 다 필요함❗❗❗
}Button_handler_t; // 버튼 하드웨어를 조절하기 위한 핸들러

extern Button_handler_t hBtnMode;
extern Button_handler_t hBtnRunStop;
extern Button_handler_t hBtnClear;

void Button_Init(Button_handler_t *hbtn, GPIO_TypeDef *GPIOx, uint16_t pinNum);
button_state_t Button_GetState(Button_handler_t *hbtn);
#endif /* DRIVER_BUTTON_BUTTON_H_ */

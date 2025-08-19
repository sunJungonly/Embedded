#include "Button.h"

enum { PUSHED, RELEASED };

Button_handler_t hBtnMode;
Button_handler_t hBtnRunStop;
Button_handler_t hBtnClear;

void Button_Init(Button_handler_t *hbtn, GPIO_TypeDef *GPIOx, uint16_t pinNum)
{
	hbtn->GPIOx = GPIOx;
	hbtn->pinNum = pinNum;
	hbtn->prevState = RELEASED;
}

button_state_t Button_GetState(Button_handler_t *hbtn)
{
//	static uint32_t prevState = RELEASED; // static -> scope 빠져나와도 계속 기존값 유지
	uint32_t curState;
	curState = HAL_GPIO_ReadPin(hbtn->GPIOx, hbtn->pinNum); // normal state is high.

	if((hbtn->prevState == RELEASED) && (curState == PUSHED)){ // button released -> pushed
		HAL_Delay(2); // debounce
		hbtn->prevState = PUSHED;
		return ACT_PUSHED;
	}
	else if((hbtn->prevState == PUSHED) && (curState == RELEASED)){ // button pushed -> released
		HAL_Delay(2); // debounce
		hbtn->prevState = RELEASED;
		return ACT_RELEASED;
	}
	return NO_ACT;
}

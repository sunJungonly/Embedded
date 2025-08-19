/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "ap_main.h"

button_Handler_t hBtnRun;
button_Handler_t hBtnClear;
button_Handler_t hBtnMode;

void TIM2_IRQHandler(void) //1ms 걸리는 interrupt
{
	incTick();
	FND_DispData();
	TIM_ClearUIFlag(TIM2);
}

typedef enum{ STOP, RUN, CLEAR }state;

int ap_main()
{

	uint8_t data = 1;
	uint16_t counter = 0;
	int led_state = STOP;

	uint32_t prevCounterTime = 0;

	while(1)
	{
		if (getTick() - prevCounterTime >= 100){
			prevCounterTime = getTick();
			FND_WriteData(counter++);
		}

		//		FND_DispData();


		switch (led_state)
		{
		case STOP:
//			if (Button_GetState(&hBtnRight) == ACT_RELEASED) led_state = RIGHT;
//			else if(Button_GetState(&hBtnOnOff) == ACT_RELEASED) led_state = ONOFF;
//			data = (data >> 1) | (data << 7);
//			LedBar_Write(data);
			break;
		case RUN:
//			if (Button_GetState(&hBtnLeft) == ACT_RELEASED) led_state = LEFT;
//			else if(Button_GetState(&hBtnOnOff) == ACT_RELEASED) led_state = ONOFF;
//			data = (data << 1) | (data >> 7);
//			LedBar_Write(data);
			break;
		case CLEAR:
//			if (Button_GetState(&hBtnLeft) == ACT_RELEASED) led_state = LEFT;
//			else if (Button_GetState(&hBtnRight) == ACT_RELEASED) led_state = RIGHT;
//			LedBar_Write(0x00);
			break;
		}

//		delay(10);

	}
	return 0;
}

void ap_init()
{
	SystemClock_Init();
	LedBar_Init();
	Button_Init(&hBtnRun, GPIOB, 5);
	Button_Init(&hBtnClear, GPIOB, 3);
	Button_Init(&hBtnMode, GPIOA, 10);
	FND_Init();
	TIM_Init(TIM2, 16-1, 1000-1);
	TIM_CntStart(TIM2);
	TIM_UIEnable(TIM2); // 실행 안 하면 interrupt 안됨
	NVIC_EnableIRQ(TIM2_IRQn);

}

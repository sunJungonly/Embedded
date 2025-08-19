/*
 * ap_main.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "ap_main.h"

button_Handler_t hBtnStop;
button_Handler_t hBtnRun;
button_Handler_t hBtnClear;

typedef enum{STOP, RUN, CLEAR}state;

int ap_main()
{

	uint16_t counter = 0;
	uint32_t clk_counter = 0;
	int fnd_state = STOP;


	while(1)
	{

		switch (fnd_state)
		{
		case STOP:
			FND_Update(counter);
			if (Button_GetState(&hBtnRun) == ACT_RELEASED) fnd_state = RUN;
			else if(Button_GetState(&hBtnClear) == ACT_RELEASED) fnd_state = CLEAR;
			break;
		case RUN:
			if(clk_counter == 10000)
			{
				clk_counter=0;
				counter = (counter == 9999) ? 0 : counter + 1;
				FND_Update(counter);
			}
			else {

				FND_Update(counter);
				clk_counter = clk_counter + 1;
			}
			if (Button_GetState(&hBtnStop) == ACT_RELEASED) fnd_state = STOP;
			break;
		case CLEAR:
			counter = 0;
			FND_Update(counter); // 0 표시
			fnd_state = STOP;
			break;
		}
	}
	return 0;
}

void ap_init()
{
	SystemClock_Init();
	LedBar_Init();
	fnd_init();
	Button_Init(&hBtnStop, GPIOB, 5);
	Button_Init(&hBtnRun, GPIOB, 3);
	Button_Init(&hBtnClear, GPIOA, 10);
}

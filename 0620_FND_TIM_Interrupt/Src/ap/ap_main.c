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

typedef struct {
	uint32_t ms;
	uint32_t s;
	uint32_t m;
	uint32_t h;
}Time_TypeDef;

Time_TypeDef StopWatch;
Time_TypeDef Watch;

typedef enum{ STOP, RUN, CLEAR, WATCH }state;

int ap_main()
{

	//	uint8_t data = 1;
	//		uint16_t counter = 0;
	//	int led_state = STOP;
	state fnd_state = STOP;

	uint32_t prevCounterTime = 0;
	uint32_t prevCounterTimeRUN = 0;
	uint32_t prevCounterTime1 = 0;
	StopWatch.ms = 0;
	StopWatch.s = 0;
	StopWatch.m = 0;
	Watch.ms = 0;
	Watch.m = 11;
	Watch.s = 0;

	static int dot = 0;
	static int dot_tick_10 = 0;
	static int dot_tick_100 = 0;


	while(1)
	{


		if (getTick() - prevCounterTime >= 100)
		{
			prevCounterTime = getTick();
			Watch.ms ++;
			if (Watch.ms == 10){
				Watch.ms = 0;
				Watch.s ++;
			}
			if (Watch.s >= 60)
			{
				Watch.s = 0;
				Watch.m ++;
			}

			if(Watch.m == 60)
			{
				Watch.m = 0;
			}
		}

		if(getTick() - prevCounterTime1 >= 10)
		{
			prevCounterTime1 = getTick();

			if(dot_tick_10 == 10){
				dot_tick_10 = 0;
			}
			else {
				dot_tick_10++;
			}
			if(dot_tick_100 == 100){
				dot_tick_100 = 0;
			}
			else {
				dot_tick_100++;
			}
		}



		//					FND_WriteData(counter++);

		FND_DP(dot);

		switch (fnd_state)
		{
		case STOP:
			FND_WriteData(StopWatch.ms + StopWatch.s*10 + StopWatch.m*1000);
			if (Button_GetState(&hBtnRun) == ACT_RELEASED) fnd_state = RUN;
			if (Button_GetState(&hBtnMode) == ACT_RELEASED) fnd_state = WATCH;
			else if(Button_GetState(&hBtnClear) == ACT_RELEASED) fnd_state = CLEAR;
			//			data = (data >> 1) | (data << 7);
			//			LedBar_Write(data);
			break;
		case RUN:
			if (getTick() - prevCounterTimeRUN >= 100){
				prevCounterTimeRUN = getTick();

				StopWatch.ms ++;
				if (StopWatch.ms == 10){
					StopWatch.ms = 0;
					StopWatch.s ++;
				}
				if (StopWatch.s >= 60)
				{
					StopWatch.s = 0;
					StopWatch.m ++;
				}

				if(StopWatch.m == 60)
				{
					StopWatch.m = 0;
				}
			}

			if (Button_GetState(&hBtnRun) == ACT_RELEASED) fnd_state = STOP;
			if (Button_GetState(&hBtnMode) == ACT_RELEASED) fnd_state = WATCH;

			if(dot_tick_10 < 5){
				if(dot_tick_100 < 50){
					dot = 0b1010;
				}
				else{
					dot = 0b0010;
				}
			}
			else {
				if(dot_tick_100 < 50){
					dot = 0b1000;
				}
				else{
					dot = 0b0000;
				}
			}

			FND_WriteData(StopWatch.ms + StopWatch.s*10 + StopWatch.m*1000);
			break;
		case CLEAR:
			StopWatch.ms = 0;
			StopWatch.s = 0;
			StopWatch.m = 0;
			FND_WriteData(0);
			fnd_state = STOP;
			//			LedBar_Write(0x00);
			break;
		case WATCH:
			FND_WriteData(Watch.s + Watch.m*100);
			if (Button_GetState(&hBtnMode) == ACT_RELEASED) fnd_state = STOP;
			if(dot_tick_100 < 50){
				dot = 0b0100;
			}
			else{
				dot = 0b0000;
			}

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

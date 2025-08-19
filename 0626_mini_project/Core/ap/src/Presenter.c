/*
 * Presenter.c
 *
 *  Created on: Jun 24, 2025
 *      Author: kccistc
 */

#include "Presenter.h"
#include <string.h>
#include <stdio.h>
#include "usart.h"
#include "stopWatch.h"
#include "timeWatch.h"

static void Presenter_DispTimeWatch(watch_t watchData);
static void Presenter_DispStopWatch(watch_t watchData);
static void Presenter_DispFndStopWatch(watch_t watchData);
static void Presenter_DispFndTimeWatch(watch_t watchData);
void Presenter_DispMonitorTimeWatch(watch_t watchData);
void Presenter_DispMonitorStopWatch(watch_t watchData);
void Presenter_DispLcdTimeWatch(watch_t watchData);
void Presenter_DispLcdStopWatch(watch_t watchData);
//void Presenter_LcdAlarmSet(uint8_t hour, uint8_t min);
void Presenter_LcdAlarmSet(uint16_t alarm_time);
void Presenter_LcdRemainingTime(uint16_t remaining_min);
void Presenter_Alarm();
void check_diff();

static watch_t dispData = { TIME_WATCH, 0, 0, 0, 0 };

void Presenter_Init()
{
	LCD_Init(&hi2c1);
}

void Presenter_OutData(watch_t watchData) // 시계 data or stopwatch data
{
	memcpy(&dispData, &watchData, sizeof(watch_t));
}

void Presenter_Excute()
{

    uint16_t totalAlarmMin = Controller_NotifyPresenter();
    uint16_t compareTime = Controller_CompAlarmTime();

    Presenter_LcdAlarmSet(totalAlarmMin);
	Presenter_LcdRemainingTime(compareTime);

	Presenter_Alarm();
//	check_diff(compareTime);

	if(dispData.id == TIME_WATCH){
		Presenter_DispTimeWatch(dispData);
	}
	else { // STOP_WATCH
		Presenter_DispStopWatch(dispData);
	}

}


void Presenter_DispTimeWatch(watch_t watchData)
{
	Presenter_DispFndTimeWatch(watchData);
	Presenter_DispMonitorTimeWatch(watchData);
}

void Presenter_DispStopWatch(watch_t watchData)
{
	Presenter_DispFndStopWatch(watchData);
	Presenter_DispMonitorStopWatch(watchData);
}

void Presenter_DispFndTimeWatch(watch_t watchData)
{
	FND_WriteData(watchData.hour * 100 + watchData.min);

	FND_WriteDp(FND_DP_1000|FND_DP_10, FND_DP_OFF);

	if(watchData.msec < 500) FND_WriteDp(FND_DP_100, FND_DP_ON);
	else FND_WriteDp(FND_DP_100, FND_DP_OFF);
}

void Presenter_DispFndStopWatch(watch_t watchData)
{
	FND_WriteData((watchData.min % 10 * 1000) + (watchData.sec * 10) + (watchData.msec/100));

	FND_WriteDp(FND_DP_100|FND_DP_1, FND_DP_OFF);

	if (watchData.msec / 10 % 10 < 5){
		FND_WriteDp(FND_DP_10, FND_DP_ON);
	}
	else{
		FND_WriteDp(FND_DP_10, FND_DP_OFF);
	}
	if (watchData.msec < 500){
		FND_WriteDp(FND_DP_1000, FND_DP_ON);
	}
	else{
		FND_WriteDp(FND_DP_1000, FND_DP_OFF);
	}
}

void Presenter_DispMonitorTimeWatch(watch_t watchData)
{
	char str[50];
	sprintf(str, "Time Watch : %02d:%02d:%02d:%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	char str1[50];
	sprintf(str1, "Time Watch : %02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

void Presenter_DispMonitorStopWatch(watch_t watchData)
{
	char str[50];
	sprintf(str, "Stop Watch : %02d:%02d:%02d:%03d\n", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	char str2[50];
	sprintf(str2, "%02d:%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec, watchData.msec);
	HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
}

void Presenter_DispLcdTimeWatch(watch_t watchData)
{
	char str1[50];
	sprintf(str1, "%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec);
	LCD_writeStringXY(0, 2, str1);
}

void Presenter_DispLcdStopWatch(watch_t watchData)
{
	char str2[50];
	sprintf(str2, "%02d:%02d:%02d:%02d", watchData.hour, watchData.min, watchData.sec, watchData.msec/10);
	LCD_writeStringXY(1, 2, str2);
}

//void Presenter_LcdAlarmSet(uint8_t hour, uint8_t min)
//
//{
//	char str3[16];
//	snprintf(str3, sizeof(str3), "%02d:%02d", hour, min);
//	LCD_writeStringXY(0, 0, str3);
//}

void Presenter_LcdAlarmSet(uint16_t alarm_time)
{
	uint8_t a_hour = alarm_time / 60;
	uint8_t a_min = alarm_time % 60;

	char str3[18];
	snprintf(str3, sizeof(str3), "Beep  %02d:%02d", a_hour, a_min);
	LCD_writeStringXY(0, 2, str3);
}

void Presenter_LcdRemainingTime(uint16_t remaining_min)
{
	uint8_t hour = remaining_min / 60;
	uint8_t min = remaining_min % 60;


	char str4[18];
	snprintf(str4, sizeof(str4),  "Zzzz  %02d:%02d", hour, min);
	LCD_writeStringXY(1, 2, str4);
}

//void check_diff(diff)
//{
//	char buf[16];
//	snprintf(buf, sizeof(buf), "Diff:%3d", diff);
//	LCD_writeStringXY(0, 0, buf);
//}

void Presenter_Alarm()
{
	if (Controller_SetAlarmTime())
	{
		uint16_t distance = Sonic_GetDist();
		Controller_US_DistComp(distance);

        if (buzzerState == BUZZ_ACTIVE)
        {
            Motor_Start();
            Buzzer_Start();
        }
        else if (buzzerState == BUZZ_OFF)
        {
            Motor_Stop();
            Buzzer_Stop();
        }
    }
    else
    {
        // 알람시간 아니면 모두 끄기
        Motor_Stop();
        Buzzer_Stop();
        buzzerState = BUZZ_IDLE;
    }
}
//		Motor_Start();
//		Buzzer_Start();
//	}


void Presenter_Buzzer_On()
{
   Sound_PowerOn();
}

void Presenter_Buzzer_Off()
{
   Sound_PowerOff();
   Buzzer_Stop();
}

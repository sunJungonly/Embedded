/*
 * Controller.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_CONTROLLER_H_
#define AP_CONTROLLER_H_

#include "stopWatch.h"
#include "timeWatch.h"
#include "Model_Watch.h"
#include "buzzer.h"
#include "motor.h"

enum {NO_CONTROL, MODE, STOPWATCH_RUN_STOP, STOPWATCH_CLEAR};
enum {MODE_NO_ACT, MODE_ACT, STOPWATCH_NO_ACT, STOPWATCH_ACT};

typedef struct {
	int id;
	int data;
}inputData_TypeDef;

typedef enum {
   BUZZ_IDLE,
   BUZZ_ACTIVE,
   BUZZ_OFF
}BuzzerState;

extern BuzzerState buzzerState ;


void Controller_Excute();
void Controller_SetInputData(inputData_TypeDef inputData);

void Controller_rcvAlarmTime(uint8_t hour, uint8_t min);
uint16_t Controller_NotifyPresenter();
uint16_t Controller_CompAlarmTime();
uint16_t Controller_SetAlarmTime();

void Controller_US_DistComp(uint16_t distance);
void Controller_AlarmTick();

#endif /* AP_CONTROLLER_H_ */

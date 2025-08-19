/*
 * Presenter.h
 *
 *  Created on: Jun 24, 2025
 *      Author: rhoblack
 */

#ifndef AP_PRESENTER_H_
#define AP_PRESENTER_H_

#include "Model_Watch.h"
#include "FND.h"
#include "lcd.h"
#include "LedBar.h"
#include "timeWatch.h"
#include "stopWatch.h"
#include "Controller.h"
#include "motor.h"
#include "buzzer.h"
#include "sound.h"


void Presenter_Init();
void Presenter_OutData(watch_t watchData);
void Presenter_Excute();
void Presenter_Alarm();
void Presenter_Buzzer_On();
void Presenter_Buzzer_Off();


#endif /* AP_PRESENTER_H_ */

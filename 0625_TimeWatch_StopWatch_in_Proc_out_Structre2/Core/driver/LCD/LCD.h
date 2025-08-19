/*
 * LCD.h
 *
 *  Created on: Jun 25, 2025
 *      Author: kccistc
 */

#ifndef DRIVER_LCD_LCD_H_
#define DRIVER_LCD_LCD_H_

#include "stm32f4xx_hal.h"
#include "i2c.h"

void LCD_Init(I2C_HandleTypeDef *hI2C);
void LCD_backLightOn();
void LCD_backLightOFF();
void LCD_writeCharData(uint8_t data);
void LCD_writeStringXY(uint8_t row, uint8_t col, char *str); // 세로 가로

#endif /* DRIVER_LCD_LCD_H_ */

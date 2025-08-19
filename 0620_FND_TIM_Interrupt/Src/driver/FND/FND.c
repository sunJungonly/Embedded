/*
 * FND_RHO.c
 *
 *  Created on: Jun 20, 2025
 *      Author: kccistc
 */


#include "FND.h"

enum { DIGIT_1, DIGIT_10, DIGIT_100, DIGIT_1000 };

typedef struct {
   GPIO_TypeDef *GPIOx;
   uint32_t pinNum;
}FND_TypeDef;

FND_TypeDef fndDigitCom[4] = {
      {GPIOA, 12},
      {GPIOC, 5},
      {GPIOC, 6},
      {GPIOC, 8}
};

FND_TypeDef fndPin[8] = {
      {GPIOA, 11}, // A
      {GPIOB, 12}, // B
      {GPIOB, 2},  // C
      {GPIOB, 1},  // D
      {GPIOB, 15}, // E
      {GPIOB, 14}, // F
      {GPIOB, 13}, // G
      {GPIOC, 4}   // DP
};

static void FND_DispOff(int fndPos);
static void FND_DispOffAll();
static void FND_DispOn(int fndPos);
static void FND_DispDigit(uint16_t digit, uint8_t dp);

static uint16_t fndDispNum = 0; // fnd main data
static uint16_t dotPoint = 0; // fnd main data

void FND_Init()
{
   for(int i=0;i<4;i++){
      GPIO_Init(fndDigitCom[i].GPIOx, fndDigitCom[i].pinNum, OUTPUT);
   }
   for(int i=0;i<8;i++){
      GPIO_Init(fndPin[i].GPIOx, fndPin[i].pinNum, OUTPUT);
   }
}

// write fndDispNum
void FND_WriteData(uint16_t data)
{
   fndDispNum = data;
}

// read fndDispNum
uint16_t FND_ReadData()
{
   return fndDispNum;
}

// display fndDispNum
void FND_DispData()
{
   static int digitPos = 0; // digit position
   // interrupt 발생시 한 자리씩 출력한다.
   digitPos = (digitPos + 1) % 4; // 0~3을 반복하게 만듦

   uint8_t dp = (dotPoint >> digitPos) & 0x01;

   switch(digitPos)
   {
   case DIGIT_1:
      FND_DispOffAll();
      FND_DispDigit(fndDispNum % 10, dp);
      FND_DispOn(digitPos);
      break;
   case DIGIT_10:
      FND_DispOffAll();
      FND_DispDigit(fndDispNum /10 % 10, dp);
      FND_DispOn(digitPos);
      break;
   case DIGIT_100:
      FND_DispOffAll();
      FND_DispDigit(fndDispNum /100 % 10, dp);
      FND_DispOn(digitPos);
      break;
   case DIGIT_1000:
      FND_DispOffAll();
      FND_DispDigit(fndDispNum /1000 % 10, dp);
      FND_DispOn(digitPos);
      break;
   }
}

void FND_DispOff(int fndPos)
{
   // GPIO_Write(GPIOx, PinNum, PIN_SET);
      GPIO_WritePin(fndDigitCom[fndPos].GPIOx, fndDigitCom[fndPos].pinNum, PIN_RESET);
}

void FND_DispOffAll()
{
   // GPIO_Write(GPIOx, PinNum, PIN_SET);
   for(int i=0;i<4;i++){
      GPIO_WritePin(fndDigitCom[i].GPIOx, fndDigitCom[i].pinNum, PIN_RESET);
   }
}

void FND_DispOn(int fndPos)
{
   // GPIO_Write(GPIOx, PinNum, PIN_RESET);
   GPIO_WritePin(fndDigitCom[fndPos].GPIOx, fndDigitCom[fndPos].pinNum, PIN_SET);
}

void FND_DispDigit(uint16_t digit, uint8_t dp)
{


   const uint8_t segFont[10] = {
         0x3F, // 0
         0x06, // 1
         0x5B, // 2
         0x4F, // 3
         0x66, // 4
         0x6D, // 5
         0x7D, // 6
         0x07, // 7
         0x7F, // 8
         0x6F  // 9
   };

   uint8_t segData = segFont[digit];

   if(dp) segData |= 0x80;

   for(int i=0;i<8;i++){
      if(!(segData & (1<<i))){
         GPIO_WritePin(fndPin[i].GPIOx, fndPin[i].pinNum, PIN_SET);
      }
      else {
         GPIO_WritePin(fndPin[i].GPIOx, fndPin[i].pinNum, PIN_RESET);
      }
   }
}


void FND_DP(uint8_t dp)
{
	dotPoint = dp & 0x0F;
}

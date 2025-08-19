/*
 * fnd.c
 *
 *  Created on: Jun 19, 2025
 *      Author: kccistc
 */

#include "fnd.h"
#include "SystemClock.h"

enum{OFF=0, ON};

void fnd_init()
{
	GPIO_Init(GPIOC, 8, OUTPUT);
	GPIO_Init(GPIOC, 6, OUTPUT);
	GPIO_Init(GPIOC, 5, OUTPUT);
	GPIO_Init(GPIOA, 12, OUTPUT);

	GPIO_Init(GPIOA, 11, OUTPUT); // A
	GPIO_Init(GPIOB, 12, OUTPUT); // B
	GPIO_Init(GPIOB, 2, OUTPUT); // C
	GPIO_Init(GPIOB, 1, OUTPUT); // D

	GPIO_Init(GPIOB, 15, OUTPUT); // E
	GPIO_Init(GPIOB, 14, OUTPUT); // F
	GPIO_Init(GPIOB, 13, OUTPUT); // G
	GPIO_Init(GPIOC, 4, OUTPUT); // DP
}

void fnd_font(uint8_t font)
{
	switch(font){
	case 0: // ABCDEF
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 15, PIN_RESET); // E
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 13, PIN_SET); // G
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 1: // BC
		GPIO_WritePin(GPIOA, 11, PIN_SET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_SET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOB, 14, PIN_SET); // F
		GPIO_WritePin(GPIOB, 13, PIN_SET); // G
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 2: // ABGED
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOB, 15, PIN_RESET); // E
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 2,  PIN_SET); // C
		GPIO_WritePin(GPIOB, 14, PIN_SET); // F
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 3: // ABGCD
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOB, 14, PIN_SET); // F
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 4: // FGBC
		GPIO_WritePin(GPIOA, 11, PIN_SET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 1,  PIN_SET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 5: // AFGCD
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_SET); // B
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 6: // FEDCG
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_SET); // B
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 15, PIN_RESET); // E
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 7: // FABC
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_SET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOB, 13, PIN_SET); // G
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 8: // all
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 1,  PIN_RESET); // D
		GPIO_WritePin(GPIOB, 15, PIN_RESET); // E
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	case 9: // ABCFG
		GPIO_WritePin(GPIOA, 11, PIN_RESET); // A
		GPIO_WritePin(GPIOB, 12, PIN_RESET); // B
		GPIO_WritePin(GPIOB, 2,  PIN_RESET); // C
		GPIO_WritePin(GPIOB, 14, PIN_RESET); // F
		GPIO_WritePin(GPIOB, 13, PIN_RESET); // G
		GPIO_WritePin(GPIOB, 1,  PIN_SET); // D
		GPIO_WritePin(GPIOB, 15, PIN_SET); // E
		GPIO_WritePin(GPIOC, 4, PIN_SET); // DP
		break;
	}
}

void fnd_comm(uint8_t comm)
{
	switch(comm){
	case 0:
		GPIO_WritePin(GPIOC, 8, PIN_RESET);
		GPIO_WritePin(GPIOC, 6, PIN_RESET);
		GPIO_WritePin(GPIOC, 5, PIN_RESET);
		GPIO_WritePin(GPIOA, 12, PIN_SET);
		break;
	case 1:
		GPIO_WritePin(GPIOC, 8, PIN_RESET);
		GPIO_WritePin(GPIOC, 6, PIN_RESET);
		GPIO_WritePin(GPIOC, 5, PIN_SET);
		GPIO_WritePin(GPIOA, 12, PIN_RESET);
		break;
	case 2:
		GPIO_WritePin(GPIOC, 8, PIN_RESET);
		GPIO_WritePin(GPIOC, 6, PIN_SET);
		GPIO_WritePin(GPIOC, 5, PIN_RESET);
		GPIO_WritePin(GPIOA, 12, PIN_RESET);
		break;
	case 3:
		GPIO_WritePin(GPIOC, 8, PIN_SET);
		GPIO_WritePin(GPIOC, 6, PIN_RESET);
		GPIO_WritePin(GPIOC, 5, PIN_RESET);
		GPIO_WritePin(GPIOA, 12, PIN_RESET);
		break;
	}
}

static int digits[4] = {0};

void split_digits(uint16_t num)
{
	digits[3] = (num / 1000) % 10;
	digits[2] = (num / 100) % 10;
	digits[1] = (num / 10) % 10;
	digits[0] = num % 10;
}


void FND_Update(uint16_t num)
{
	split_digits(num);

	for(int i=0; i < 4; i++)
	{
		fnd_font(digits[i]); // 해당 숫자에 맞는 세그먼트 점등
		fnd_comm(i);
		delay(5);
	}
}




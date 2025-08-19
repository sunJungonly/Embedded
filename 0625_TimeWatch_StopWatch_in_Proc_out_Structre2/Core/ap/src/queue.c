/*
 * queue.c
 *
 *  Created on: Jun 25, 2025
 *      Author: kccistc
 */

#include "queue.h"

void Que_Init(Que_TypeDef *q) // 구조체로 인한 초기화 함수
{
	q->front = 0;
	q->rear = 0;
}

int isQueFull(Que_TypeDef *q)
{
	return q->front == ((q->rear + 1) % QUE_SIZE);
}

int isQueEmpty(Que_TypeDef *q)
{
	return q->front == q->rear;
}

void enQue(Que_TypeDef *q, int data)
{
	if(isQueFull(q)){ // full 이면 그냥 빠져나오고
		return;
	}
	q->queData[q->rear] = data; // full 아니면 저장 수행
	q->rear = (q->rear+1) % QUE_SIZE;
}

int deQue(Que_TypeDef *q)
{
	if(isQueEmpty(q)){ // empty 이면
		return;
	}
	int data = q->queData[q->front]; // empty 아니면
	q->front = (q->front+1) % QUE_SIZE;
	return data;
}

int peekQue(Que_TypeDef *q) // 제일 앞에 있는 거 확인만 하는 함수
{
	if(isQueEmpty(q)){
		return;
	}
	return q->queData[q->front];
}

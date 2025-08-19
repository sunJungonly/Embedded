/*
 * queue.c
 *
 *  Created on: Jun 25, 2025
 *      Author: rhoblack
 */

#include <my_queue.h>

Que_TypeDef qBtnLed;

void MyQue_Init(Que_TypeDef *q, int type_size)
{
   q->front = 0;
   q->rear = 0;
   q->typeSize = type_size;
   for(int i=0;i<QUE_SIZE;i++){
      q->queData[i] = malloc(q->typeSize);
   }
}

void MyQue_DeInit(Que_TypeDef *q) // malloc free 함수
{
   for(int i=0;i<QUE_SIZE;i++){
      free(q->queData[i]); // 해당 주소를 받으면 heap영역에 할당되어 있는 메모리 주소를 반환해서 해제
   }
}

int MyisQueFull(Que_TypeDef *q)
{
   return q->front == ((q->rear+1) % QUE_SIZE);
}

int MyisQueEmpty(Que_TypeDef *q)
{
   return q->front == q->rear;
}

bool MyenQue(Que_TypeDef *q, void *pData)
{
   if (MyisQueFull(q)) {
      return false;
   }
   memcpy(q->queData[q->rear], pData, q->typeSize);

   q->rear = (q->rear+1) % QUE_SIZE;
   return true;
}

bool MydeQue(Que_TypeDef *q, void *pData)
{
   if (MyisQueEmpty(q)) {
      return false;
   }
   memcpy(pData, q->queData[q->front], q->typeSize);

   q->front = (q->front+1) % QUE_SIZE;
   return true;
}

bool MypeekQue(Que_TypeDef *q, void *pData)
{
   if (MyisQueEmpty(q)) {
      return false;
   }

   memcpy(pData, q->queData[q->front], q->typeSize);
   return true;
}

#ifndef __LED_H
#define __LED_H

#include "stm32f4xx.h"

/* LED初始化 */
void LED_Init(void);

/* 单独控制LED */
void LED1_On(void);
void LED1_Off(void);

void LED2_On(void);
void LED2_Off(void);

void LED3_On(void);
void LED3_Off(void);

/* 全部熄灭 */
void LED_All_Off(void);

#endif
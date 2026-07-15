#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f4xx.h"

/* 蜂鸣器初始化 */
void BEEP_Init(void);

/* 打开蜂鸣器 */
void BEEP_On(void);

/* 关闭蜂鸣器 */
void BEEP_Off(void);

#endif
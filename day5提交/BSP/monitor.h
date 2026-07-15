#ifndef __MONITOR_H
#define __MONITOR_H

#include "stm32f4xx.h"


/*
 * 仓库环境状态
 */
typedef enum
{
    SAFE = 0,       //正常
    WARNING,        //警告
    DANGER          //危险

}Monitor_Status;


/*
 * 监测系统初始化
 */
void Monitor_Init(void);


/*
 * 监测任务
 * 在main循环中周期调用
 */
void Monitor_Task(void);


#endif
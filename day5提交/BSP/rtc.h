#ifndef _RTC_H_
#define _RTC_H_

#include "stm32f4xx.h"

/* RTC初始化 */
u8 BSP_RTC_Init(void);

/* 设置日期和时间 */
ErrorStatus RTC_Set_Date(u8 year,u8 month,u8 date,u8 week);
ErrorStatus RTC_Set_Time(u8 hour,u8 min,u8 sec,u8 ampm);

/* 新增：获取日期和时间 */
void RTC_Get_Time(RTC_TimeTypeDef *time);
void RTC_Get_Date(RTC_DateTypeDef *date);

#endif
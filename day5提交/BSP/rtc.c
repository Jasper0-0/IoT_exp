#include "rtc.h" 
#include "delay.h" //简单延时

//RTC初始化函数
u8 BSP_RTC_Init(void)
{
    RTC_InitTypeDef RTC_InitStructure;
    u16 retry = 0X1FFF; 
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);  //使能PWR时钟
    PWR_BackupAccessCmd(ENABLE);       //使能后备寄存器访问 

    /*根据BKP寄存器判断是否首次配置RTC*/
    if(RTC_ReadBackupRegister(RTC_BKP_DR0) != 0x5050)    
    {
        RCC_LSEConfig(RCC_LSE_ON);    //开启32.768K外部低速晶振     
        /*等待LSE晶振稳定就绪*/
        while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)    
        {
            retry++;
            delay_ms(10);
        }
        if(retry==0)return 1;//LSE启动失败，返回错误码1

        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE); //选择LSE为RTC时钟源
        RCC_RTCCLKCmd(ENABLE);     //使能RTC时钟  

        //配置预分频：128*256=32768分频，输出1Hz日历时钟
        RTC_InitStructure.RTC_AsynchPrediv = 0x7F;//异步分频128
        RTC_InitStructure.RTC_SynchPrediv  = 0xFF;//同步分频256
        RTC_InitStructure.RTC_HourFormat  = RTC_HourFormat_24;//24小时制
        RTC_Init(&RTC_InitStructure);

        RTC_Set_Time(13,00,00,RTC_H12_AM);     //初始时间13:00:00
        RTC_Set_Date(21,12,15,3);    //初始日期21年12月15日，周三
        RTC_WriteBackupRegister(RTC_BKP_DR0,0x5050); //写入标志，代表已配置
    } 
    return 0;
}

//设置时间函数
ErrorStatus RTC_Set_Time(u8 hour,u8 min,u8 sec,u8 ampm)
{
    RTC_TimeTypeDef RTC_TimeTypeInitStructure;
    RTC_TimeTypeInitStructure.RTC_Hours = hour;
    RTC_TimeTypeInitStructure.RTC_Minutes = min;
    RTC_TimeTypeInitStructure.RTC_Seconds = sec;
    RTC_TimeTypeInitStructure.RTC_H12 = ampm;
    return RTC_SetTime(RTC_Format_BIN, &RTC_TimeTypeInitStructure);
}

//设置日期函数
ErrorStatus RTC_Set_Date(u8 year,u8 month,u8 date,u8 week)
{
    RTC_DateTypeDef RTC_DateTypeInitStructure;
    RTC_DateTypeInitStructure.RTC_Date = date;
    RTC_DateTypeInitStructure.RTC_Month = month;
    RTC_DateTypeInitStructure.RTC_WeekDay = week;
    RTC_DateTypeInitStructure.RTC_Year = year;
    return RTC_SetDate(RTC_Format_BIN, &RTC_DateTypeInitStructure);
}

/**
 * @brief  获取当前时间
 * @param  time：RTC_TimeTypeDef结构体指针
 * @retval 无
 */
void RTC_Get_Time(RTC_TimeTypeDef *time)
{
    RTC_GetTime(RTC_Format_BIN, time);
}

/**
 * @brief  获取当前日期
 * @param  date：RTC_DateTypeDef结构体指针
 * @retval 无
 */
void RTC_Get_Date(RTC_DateTypeDef *date)
{
    RTC_GetDate(RTC_Format_BIN, date);
}
#include "monitor.h"

#include "adc.h"
#include "beep.h"
#include "led.h"
#include "oled.h"
#include "usart.h"
#include "rtc.h"

#include <stdio.h>



/*
 * ADC采样值
 */
static uint16_t adc_value = 0;


/*
 * 当前状态
 */
static Monitor_Status system_status = SAFE;



/*
 * ADC阈值
 *
 * ADC范围：
 * 0~4095
 *
 */
#define WARNING_VALUE 2000
#define DANGER_VALUE  3000



/*
 * 更新状态
 */
static void Monitor_Judge(void)
{

    if(adc_value < WARNING_VALUE)
    {
        system_status = SAFE;
    }

    else if(adc_value < DANGER_VALUE)
    {
        system_status = WARNING;
    }

    else
    {
        system_status = DANGER;
    }

}




/*
 * OLED显示
 */
static void Monitor_Display(void)
{

    OLED_Clear();


    /*
     * 第一行显示系统名称
     */
    OLED_ShowString(0,0,
(uint8_t *)"Warehouse",16);


if(system_status == SAFE)
{
    OLED_ShowString(0,2,
    (uint8_t *)"SAFE",16);
}

else if(system_status == WARNING)
{
    OLED_ShowString(0,2,
    (uint8_t *)"WARNING",16);
}

else
{
    OLED_ShowString(0,2,
    (uint8_t *)"DANGER",16);
}


OLED_ShowNum(72,2,
adc_value,
4,
16);

}



/*
 * LED和蜂鸣器控制
 */
static void Monitor_Alarm(void)
{

    /*
     * 先关闭所有设备
     */
    LED_All_Off();

    BEEP_Off();



    /*
     * 正常状态
     */
    if(system_status == SAFE)
    {

        LED1_On();

    }



    /*
     * 警告状态
     */
    else if(system_status == WARNING)
    {

        LED2_On();

    }



    /*
     * 危险状态
     */
    else
    {

        LED3_On();

        BEEP_On();

    }

}



/*
 * 初始化
 */
void Monitor_Init(void)
{

    Adc_Init();

    LED_Init();

    BEEP_Init();

    OLED_Init();

    OLED_Clear();


    OLED_ShowString(0,0,
    (uint8_t *)"System Start",16);


}



/*
 * 主监测任务
 */
void Monitor_Task(void)
{
    printf("Task Running\r\n");

    /*
     * ADC采集
     */
    adc_value =
    Get_Adc_Average(ADC_Channel_11,10);



    /*
     * 判断状态
     */
    Monitor_Judge();



    /*
     * 更新显示
     */
    Monitor_Display();



    /*
     * 更新报警
     */
    Monitor_Alarm();



    /*
     * 串口输出
     */

    printf("\r\n");
    printf("Warehouse Monitor\r\n");

    printf("ADC Value:%d\r\n",
    adc_value);


    if(system_status == SAFE)
    {
        printf("Status: SAFE\r\n");
    }

    else if(system_status == WARNING)
    {
        printf("Status: WARNING\r\n");
    }

    else
    {
        printf("Status: DANGER\r\n");
    }

}
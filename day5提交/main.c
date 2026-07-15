#include "stm32f4xx.h"

#include "delay.h"

#include "usart.h"

#include "oled.h"

#include "adc.h"

#include "beep.h"

#include "led.h"

#include "rtc.h"

#include "monitor.h"



int main(void)
{


    /*
     * 系统滴答定时器初始化
     */
    delay_init();



    /*
     * 串口初始化
     *
     * 用于输出监测信息
     */
    UART2_Init(115200);



    printf("\r\n");
    printf("====================\r\n");
    printf("Warehouse System Start\r\n");
    printf("====================\r\n");



    /*
     * RTC初始化
     */
    BSP_RTC_Init();



    /*
     * 综合监测系统初始化
     *
     * 包含：
     * OLED
     * ADC
     * LED
     * BEEP
     */
    Monitor_Init();



    while(1)
    {

        /*
         * 执行一次环境监测任务
         */
        Monitor_Task();



        /*
         * 延时
         *
         * 避免刷新过快
         */
        delay_ms(1000);

    }

}
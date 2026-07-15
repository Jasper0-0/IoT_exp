#include "led.h"

/**
 * @brief  LED初始化
 * @param  无
 * @retval 无
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 开启GPIOB时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    /* 配置PB5、PB0、PB1为推挽输出 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    /* 默认高电平，LED熄灭（低电平点亮） */
    GPIO_SetBits(GPIOB, GPIO_Pin_5 | GPIO_Pin_0 | GPIO_Pin_1);

    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/**
 * @brief 点亮LED1(PB5)
 */
void LED1_On(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_5);
}

/**
 * @brief 熄灭LED1
 */
void LED1_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_5);
}

/**
 * @brief 点亮LED2(PB0)
 */
void LED2_On(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_0);
}

/**
 * @brief 熄灭LED2
 */
void LED2_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_0);
}

/**
 * @brief 点亮LED3(PB1)
 */
void LED3_On(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_1);
}

/**
 * @brief 熄灭LED3
 */
void LED3_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_1);
}

/**
 * @brief 全部LED熄灭
 */
void LED_All_Off(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_5 | GPIO_Pin_0 | GPIO_Pin_1);
}
#include "beep.h"

/**
 * @brief  蜂鸣器初始化
 * @param  无
 * @retval 无
 */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 开启GPIOA时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

    /* PA8配置为推挽输出 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    /* 默认输出高电平，蜂鸣器关闭 */
    GPIO_SetBits(GPIOA, GPIO_Pin_8);

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/**
 * @brief  打开蜂鸣器
 * @param  无
 * @retval 无
 */
void BEEP_On(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_8);
}

/**
 * @brief  关闭蜂鸣器
 * @param  无
 * @retval 无
 */
void BEEP_Off(void)
{
    GPIO_SetBits(GPIOA, GPIO_Pin_8);
}
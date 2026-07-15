#include "adc.h"
#include "delay.h"

/**
 * @brief  ADC初始化
 * @param  无
 * @retval 无
 */
void Adc_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_CommonInitTypeDef ADC_CommonInitStructure;
    ADC_InitTypeDef ADC_InitStructure;

    /* 开启GPIOC和ADC1时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

    /* PC1 配置为模拟输入（ADC1 通道11） */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* ADC复位 */
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_APB2PeriphResetCmd(RCC_APB2Periph_ADC1, DISABLE);

    /* ADC公共配置 */
    ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
    ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div6;
    ADC_CommonInit(&ADC_CommonInitStructure);

    /* ADC配置 */
    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfConversion = 1;
    ADC_Init(ADC1, &ADC_InitStructure);

    /* 使能ADC */
    ADC_Cmd(ADC1, ENABLE);
}

/**
 * @brief  ADC单次采样
 * @param  ch：ADC通道号
 * @retval ADC转换结果
 */
uint16_t Get_Adc(uint8_t ch)
{
    /* 配置规则通道 */
    ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_480Cycles);

    /* 软件启动转换 */
    ADC_SoftwareStartConv(ADC1);

    /* 等待转换完成 */
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);

    /* 返回转换值 */
    return ADC_GetConversionValue(ADC1);
}

/**
 * @brief  ADC多次采样求平均值
 * @param  ch：ADC通道号
 * @param  times：采样次数
 * @retval 平均值
 */
uint16_t Get_Adc_Average(uint8_t ch, uint8_t times)
{
    uint32_t temp_val = 0;
    uint8_t i;

    for(i = 0; i < times; i++)
    {
        temp_val += Get_Adc(ch);
        delay_ms(2);
    }

    return temp_val / times;
}
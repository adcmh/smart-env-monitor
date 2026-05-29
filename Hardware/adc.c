#include "adc.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_adc.h"
#include "delay.h"

/**
  * @brief  ADC初始化配置
  * @param  无
  * @retval 无
  */
void ADC_Init_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;

    // 使能GPIOA和ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);

    // 配置PA0为模拟输入
    GPIO_InitStructure.GPIO_Pin = ADC_THERMISTOR_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;     //模拟输入
    GPIO_Init(ADC_THERMISTOR_PORT, &GPIO_InitStructure);

    // ADC时钟配置：PCLK2/6 = 72MHz/6 = 12MHz
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);

    // ADC配置
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;             //独立模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;                  //单通道模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;            //单次转换
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; //软件触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;         //右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1;                        //1个通道
    ADC_Init(ADC1, &ADC_InitStructure);

    // 校准ADC
    ADC_Cmd(ADC1, ENABLE);

    ADC_ResetCalibration(ADC1);
    while(ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while(ADC_GetCalibrationStatus(ADC1));
}

/**
  * @brief  获取ADC转换值
  * @param  channel: ADC通道号
  * @retval ADC转换值（12位）
  */
uint16_t ADC_GetValue(uint8_t channel)
{
    // 配置转换通道
    ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_239Cycles5);

    // 启动转换
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    // 等待转换完成
    while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));

    // 返回转换值
    return ADC_GetConversionValue(ADC1);
}

/**
  * @brief  获取ADC多次采样平均值
  * @param  channel: ADC通道号
  * @param  times: 采样次数
  * @retval ADC平均值
  */
uint16_t ADC_GetAverage(uint8_t channel, uint8_t times)
{
    uint32_t sum = 0;
    uint8_t i;

    for(i = 0; i < times; i++)
    {
        sum += ADC_GetValue(channel);
        Delay_ms(5);
    }

    return sum / times;
}

/**
  * @brief  获取热敏电阻温度值
  * @param  无
  * @retval 温度值（℃）
  */
float ADC_GetTemperature(void)
{
    uint16_t adc_value;
    float temperature;

    // 获取ADC平均值
    adc_value = ADC_GetAverage(ADC_THERMISTOR_CHANNEL, 10);

    // 计算温度（简化计算，实际需要根据热敏电阻参数调整）
    // 假设使用10K热敏电阻，分压电路
    // 温度 = (ADC值 / 4096) * 3.3V * 100 (简化公式)
    temperature = (float)adc_value / 4096.0f * 3.3f * 100.0f;

    return temperature;
}

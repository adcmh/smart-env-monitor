#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"

// 热敏电阻引脚
#define ADC_THERMISTOR_PORT     GPIOA
#define ADC_THERMISTOR_PIN      GPIO_Pin_3
#define ADC_THERMISTOR_CHANNEL  ADC_Channel_3

// 函数声明
void ADC_Init_Config(void);
uint16_t ADC_GetValue(uint8_t channel);
uint16_t ADC_GetAverage(uint8_t channel, uint8_t times);
float ADC_GetTemperature(void);

#endif

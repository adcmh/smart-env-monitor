#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"

// DHT11引脚定义
#define DHT11_PORT          GPIOA
#define DHT11_PIN           GPIO_Pin_1

// 设置引脚方向
#define DHT11_IO_OUT()      {GPIOA->CRL &= 0xFFFFFF0F; GPIOA->CRL |= 0x00000030;}   //PA1推挽输出
#define DHT11_IO_IN()       {GPIOA->CRL &= 0xFFFFFF0F; GPIOA->CRL |= 0x00000080;}   //PA1浮空输入

// 读写引脚
#define DHT11_IO_HIGH()     GPIO_SetBits(DHT11_PORT, DHT11_PIN)
#define DHT11_IO_LOW()      GPIO_ResetBits(DHT11_PORT, DHT11_PIN)
#define DHT11_IO_READ()     GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN)

// 数据结构
typedef struct
{
    uint8_t humidity;       //湿度整数部分
    uint8_t humidity_dec;   //湿度小数部分
    uint8_t temperature;    //温度整数部分
    uint8_t temperature_dec;//温度小数部分
    uint8_t check_sum;      //校验和
} DHT11_Data;

// 函数声明
void DHT11_Init(void);
uint8_t DHT11_ReadData(DHT11_Data *data);

#endif

#ifndef __SENSOR_H
#define __SENSOR_H

#include "stm32f10x.h"

// 传感器数据结构
typedef struct
{
    float temperature;      //DHT11温度
    float humidity;         //DHT11湿度
    float light;            //BH1750光照
    float ntc_temperature;  //NTC热敏电阻温度
} Sensor_Data;

// 函数声明
void Sensor_Init(void);
void Sensor_UpdateData(Sensor_Data *data);

#endif

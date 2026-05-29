#include "sensor.h"
#include "dht11.h"
#include "adc.h"
#include "bh1750.h"

/**
  * @brief  传感器初始化
  * @param  无
  * @retval 无
  */
void Sensor_Init(void)
{
    // DHT11初始化
    DHT11_Init();

    // ADC初始化（热敏电阻）
    ADC_Init_Config();

    // BH1750初始化
    BH1750_Init();
}

/**
  * @brief  更新传感器数据
  * @param  data: 传感器数据结构体指针
  * @retval 无
  */
void Sensor_UpdateData(Sensor_Data *data)
{
    DHT11_Data dht11_data;

    // 读取DHT11温湿度
    if(DHT11_ReadData(&dht11_data))
    {
        data->temperature = (float)dht11_data.temperature + (float)dht11_data.temperature_dec / 10.0f;
        data->humidity = (float)dht11_data.humidity + (float)dht11_data.humidity_dec / 10.0f;
    }

    // 读取热敏电阻温度
    data->ntc_temperature = ADC_GetTemperature();

    // 读取光照强度（lux）
    data->light = BH1750_ReadLightLux();
}

#ifndef __CONTROL_H
#define __CONTROL_H

#include "stm32f10x.h"
#include "sensor.h"

// 控制模式
#define MODE_AUTO       0
#define MODE_MANUAL     1

// 执行器状态
#define ACTUATOR_OFF    0
#define ACTUATOR_ON     1

// 控制阈值
typedef struct
{
    float temp_high;        //温度上限（开风扇）
    float humidity_high;    //湿度上限（报警）
    float light_low;        //光照下限（补光）
} Control_Threshold;

// 控制状态
typedef struct
{
    uint8_t mode;           //当前模式
    uint8_t fan;            //风扇状态
    uint8_t led;            //LED状态（补光）
    uint8_t buzzer;         //蜂鸣器状态
} Control_Status;

// 函数声明
void Control_Init(void);
void Control_SetThreshold(Control_Threshold *threshold);
void Control_AutoExecute(Sensor_Data *sensor, Control_Status *status);
void Control_SetFan(uint8_t state);
void Control_SetLED(uint8_t state);
void Control_SetBuzzer(uint8_t state);

#endif

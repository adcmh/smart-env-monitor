#ifndef __MENU_H
#define __MENU_H

#include "stm32f10x.h"
#include "sensor.h"
#include "control.h"

// 菜单状态
#define MENU_MAIN       0   //主菜单
#define MENU_THRESHOLD  1   //阈值设置
#define MENU_ADJUST     2   //调整数值

// 函数声明
void Menu_Init(void);
void Menu_Process(void);
void Menu_SetSensorData(Sensor_Data *data);
void Menu_SetControlStatus(Control_Status *status);
void Menu_SetThreshold(Control_Threshold *threshold);

#endif

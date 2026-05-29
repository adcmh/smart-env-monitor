#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "stm32f10x.h"
#include "sensor.h"
#include "control.h"

// 显示页面定义
#define PAGE_MAIN       0   //主页
#define PAGE_THRESHOLD  1   //阈值设置
#define PAGE_STATUS     2   //控制状态
#define PAGE_CONNECT    3   //连接状态

// 函数声明
void Display_Init(void);
void Display_ShowMain(Sensor_Data *sensor);
void Display_ShowThreshold(Control_Threshold *threshold);
void Display_ShowStatus(Control_Status *status);
void Display_ShowConnect(void);
void Display_ShowPage(uint8_t page, void *data);

#endif

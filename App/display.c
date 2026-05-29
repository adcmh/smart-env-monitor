#include "display.h"
#include "oled.h"
#include <stdio.h>

/**
  * @brief  显示初始化
  * @param  无
  * @retval 无
  */
void Display_Init(void)
{
    OLED_Init();
    OLED_Clear();
}

/**
  * @brief  显示主页（温湿度、光照）
  * @param  sensor: 传感器数据
  * @retval 无
  */
void Display_ShowMain(Sensor_Data *sensor)
{
    char buf[22];

    OLED_Clear();

    // 标题
    OLED_ShowString(0, 0, "Smart Monitor", 16);

    // 温度
    sprintf(buf, "Temp: %.1f C", sensor->temperature);
    OLED_ShowString(0, 2, buf, 16);

    // 湿度
    sprintf(buf, "Humi: %.1f %%", sensor->humidity);
    OLED_ShowString(0, 4, buf, 16);

    // 光照
    sprintf(buf, "Lux: %.0f lx", sensor->light);
    OLED_ShowString(0, 6, buf, 16);

    OLED_Refresh();
}

/**
  * @brief  显示阈值设置页面
  * @param  threshold: 阈值结构体
  * @retval 无
  */
void Display_ShowThreshold(Control_Threshold *threshold)
{
    char buf[22];

    OLED_Clear();

    // 标题
    OLED_ShowString(0, 0, "Threshold", 16);

    // 温度上限
    sprintf(buf, "TH:%.0f", threshold->temp_high);
    OLED_ShowString(0, 2, buf, 16);

    // 湿度上限
    sprintf(buf, "HH:%.0f", threshold->humidity_high);
    OLED_ShowString(64, 2, buf, 16);

    // 光照下限
    sprintf(buf, "LL:%.0f", threshold->light_low);
    OLED_ShowString(0, 4, buf, 16);

    OLED_Refresh();
}

/**
  * @brief  显示控制状态页面
  * @param  status: 控制状态结构体
  * @retval 无
  */
void Display_ShowStatus(Control_Status *status)
{
    char buf[22];

    OLED_Clear();

    // 标题
    OLED_ShowString(0, 0, "Status", 16);

    // 模式
    sprintf(buf, "Mode: %s", status->mode ? "MANUAL" : "AUTO");
    OLED_ShowString(0, 2, buf, 16);

    // 风扇
    sprintf(buf, "Fan: %s", status->fan ? "ON" : "OFF");
    OLED_ShowString(0, 4, buf, 16);

    // LED
    sprintf(buf, "LED: %s", status->led ? "ON" : "OFF");
    OLED_ShowString(64, 4, buf, 16);

    // 蜂鸣器
    sprintf(buf, "Buz: %s", status->buzzer ? "ON" : "OFF");
    OLED_ShowString(0, 6, buf, 16);

    OLED_Refresh();
}

/**
  * @brief  显示连接状态页面
  * @param  无
  * @retval 无
  */
void Display_ShowConnect(void)
{
    OLED_Clear();

    // 标题
    OLED_ShowString(0, 0, "Connection", 16);

    // WiFi状态（简化显示）
    OLED_ShowString(0, 2, "WiFi: ---", 16);

    // 蓝牙状态
    OLED_ShowString(0, 4, "BT: ---", 16);

    // IP地址（等模块到货后更新）
    OLED_ShowString(0, 6, "IP: 0.0.0.0", 16);

    OLED_Refresh();
}

/**
  * @brief  显示指定页面
  * @param  page: 页面编号
  * @param  data: 页面数据指针
  * @retval 无
  */
void Display_ShowPage(uint8_t page, void *data)
{
    switch(page)
    {
        case PAGE_MAIN:
            Display_ShowMain((Sensor_Data *)data);
            break;
        case PAGE_THRESHOLD:
            Display_ShowThreshold((Control_Threshold *)data);
            break;
        case PAGE_STATUS:
            Display_ShowStatus((Control_Status *)data);
            break;
        case PAGE_CONNECT:
            Display_ShowConnect();
            break;
    }
}

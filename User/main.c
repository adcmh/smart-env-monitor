#include "stm32f10x.h"
#include <stdio.h>
#include "delay.h"
#include "i2c.h"
#include "dht11.h"
#include "adc.h"
#include "pwm.h"
#include "key.h"
#include "oled.h"
#include "bh1750.h"
#include "sensor.h"
#include "control.h"
#include "display.h"
#include "menu.h"

// 全局数据
Sensor_Data       g_sensor;
Control_Status    g_status;
Control_Threshold g_threshold = {
    .temp_high     = 30.0f,
    .humidity_high = 80.0f,
    .light_low     = 200.0f
};

int main(void)
{
    // 系统时钟已由system_stm32f10x配置为72MHz
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    // 基础外设初始化
    Delay_Init();
    I2C1_Init();        // BH1750
    I2C2_Init();        // OLED

    // 硬件模块初始化
    OLED_Init();
    OLED_Clear();

    // 正常初始化
    OLED_ShowString(0, 0, "System Init...", 16);
    OLED_Refresh();

    DHT11_Init();
    ADC_Init_Config();
    BH1750_Init();
    Key_Init();

    // 应用层初始化（包含PWM和GPIO初始化）
    Control_Init();
    Control_SetThreshold(&g_threshold);
    Menu_Init();
    Menu_SetSensorData(&g_sensor);
    Menu_SetControlStatus(&g_status);
    Menu_SetThreshold(&g_threshold);

    OLED_Clear();
    OLED_ShowString(0, 0, "Init Done!", 16);
    OLED_Refresh();
    Delay_ms(500);
    OLED_Clear();

    while(1)
    {
        // 采集传感器
        Sensor_UpdateData(&g_sensor);

        // 自动控制逻辑
        if(g_status.mode == MODE_AUTO)
        {
            Control_AutoExecute(&g_sensor, &g_status);
        }

        // 按键扫描和页面更新
        Menu_Process();

        Delay_ms(50);
    }
}

#include "stm32f10x.h"
#include "delay.h"
#include "i2c.h"
#include "oled.h"

int main(void)
{
    // 初始化延时
    Delay_Init();

    // 初始化OLED（内部会调用I2C2_Init）
    OLED_Init();

    // 清屏
    OLED_Clear();

    // 显示字符
    OLED_ShowString(0, 0, "Hello STM32!", 16);
    OLED_ShowString(0, 2, "OLED Test", 16);
    OLED_ShowString(0, 4, "PB8=SCL", 16);
    OLED_ShowString(0, 6, "PB9=SDA", 16);

    while(1)
    {
        // 测试完成
    }
}

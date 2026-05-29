#include "key.h"
#include "delay.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

/**
  * @brief  按键初始化
  * @param  无
  * @retval 无
  */
void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 配置PA0, PA2为上拉输入（KEY1, KEY2）
    GPIO_InitStructure.GPIO_Pin = KEY1_PIN | KEY2_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;     //上拉输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置PA12, PA13为上拉输入（KEY3, KEY4）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/**
  * @brief  按键扫描（带消抖）
  * @param  无
  * @retval 按键值：KEY_NONE/KEY1_PRESS/KEY2_PRESS/KEY3_PRESS/KEY4_PRESS
  */
uint8_t Key_Scan(void)
{
    uint16_t timeout;

    // 检测KEY1 (PA0)
    if(GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == KEY_DOWN)
    {
        Delay_ms(10);
        if(GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == KEY_DOWN)
        {
            timeout = 0;
            while(GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == KEY_DOWN && timeout < 500)
            { timeout++; Delay_ms(1); }
            return KEY1_PRESS;
        }
    }

    // 检测KEY2 (PA2)
    if(GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN) == KEY_DOWN)
    {
        Delay_ms(10);
        if(GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN) == KEY_DOWN)
        {
            timeout = 0;
            while(GPIO_ReadInputDataBit(KEY2_PORT, KEY2_PIN) == KEY_DOWN && timeout < 500)
            { timeout++; Delay_ms(1); }
            return KEY2_PRESS;
        }
    }

    // 检测KEY3 (PA12)
    if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12) == KEY_DOWN)
    {
        Delay_ms(10);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12) == KEY_DOWN)
        {
            timeout = 0;
            while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12) == KEY_DOWN && timeout < 500)
            { timeout++; Delay_ms(1); }
            return KEY3_PRESS;
        }
    }

    // 检测KEY4 (PA13)
    if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_13) == KEY_DOWN)
    {
        Delay_ms(10);
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_13) == KEY_DOWN)
        {
            timeout = 0;
            while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_13) == KEY_DOWN && timeout < 500)
            { timeout++; Delay_ms(1); }
            return KEY4_PRESS;
        }
    }

    return KEY_NONE;
}

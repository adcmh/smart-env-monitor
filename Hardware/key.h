#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

// 按键引脚定义
#define KEY1_PORT       GPIOA
#define KEY1_PIN        GPIO_Pin_0

#define KEY2_PORT       GPIOA
#define KEY2_PIN        GPIO_Pin_2

#define KEY3_PORT       GPIOA
#define KEY3_PIN        GPIO_Pin_4

#define KEY4_PORT       GPIOA
#define KEY4_PIN        GPIO_Pin_6

// 按键状态
#define KEY_UP          0
#define KEY_DOWN        1

// 按键值
#define KEY_NONE        0
#define KEY1_PRESS      1
#define KEY2_PRESS      2
#define KEY3_PRESS      3
#define KEY4_PRESS      4

// 函数声明
void Key_Init(void);
uint8_t Key_Scan(void);

#endif

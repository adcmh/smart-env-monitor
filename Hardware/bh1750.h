#ifndef __BH1750_H
#define __BH1750_H

#include "stm32f10x.h"

// BH1750 I2C地址（ADDR引脚接地）
#define BH1750_ADDR         0x23

// BH1750指令
#define BH1750_POWER_ON     0x01    //上电
#define BH1750_POWER_OFF    0x00    //断电
#define BH1750_RESET         0x07    //重置
#define BH1750_CONT_H_RES   0x10    //连续高分辨率模式
#define BH1750_CONT_H_RES2  0x11    //连续高分辨率模式2
#define BH1750_CONT_L_RES   0x13    //连续低分辨率模式

// 函数声明
void BH1750_Init(void);
uint16_t BH1750_ReadLight(void);
float BH1750_ReadLightLux(void);

#endif

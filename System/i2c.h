#ifndef __I2C_H
#define __I2C_H

#include "stm32f10x.h"

// I2C1: BH1750 (PB6-SCL, PB7-SDA)
#define I2C1_SCL_PORT       GPIOB
#define I2C1_SCL_PIN        GPIO_Pin_6
#define I2C1_SDA_PORT       GPIOB
#define I2C1_SDA_PIN        GPIO_Pin_7

// I2C2: OLED (PB8-SCL, PB9-SDA)
#define I2C2_SCL_PORT       GPIOB
#define I2C2_SCL_PIN        GPIO_Pin_8
#define I2C2_SDA_PORT       GPIOB
#define I2C2_SDA_PIN        GPIO_Pin_9

// I2C设备地址
#define BH1750_ADDR         0x23        // BH1750地址（ADDR引脚接地）
#define OLED_ADDR           0x78        // OLED地址（8位，SA0接低为0x78，7位地址0x3C）

// 函数声明
void I2C1_Init(void);
void I2C2_Init(void);
void I2C1_Start(void);
void I2C1_Stop(void);
void I2C1_SendByte(uint8_t byte);
uint8_t I2C1_ReceiveByte(void);
void I2C1_Ack(void);
void I2C1_NAck(void);
uint8_t I2C1_WaitAck(void);

void I2C2_Start(void);
void I2C2_Stop(void);
void I2C2_SendByte(uint8_t byte);
uint8_t I2C2_ReceiveByte(void);
void I2C2_Ack(void);
void I2C2_NAck(void);
uint8_t I2C2_WaitAck(void);

#endif

#include "bh1750.h"
#include "i2c.h"
#include "delay.h"

/**
  * @brief  向BH1750发送命令
  * @param  cmd: 命令字节
  * @retval 无
  */
static void BH1750_WriteCmd(uint8_t cmd)
{
    I2C1_Start();
    I2C1_SendByte(BH1750_ADDR << 1);    //发送地址+写
    I2C1_WaitAck();
    I2C1_SendByte(cmd);
    I2C1_WaitAck();
    I2C1_Stop();
}

/**
  * @brief  BH1750初始化
  * @param  无
  * @retval 无
  */
void BH1750_Init(void)
{
    // 初始化I2C1
    I2C1_Init();

    // 上电
    BH1750_WriteCmd(BH1750_POWER_ON);

    // 重置数据寄存器
    BH1750_WriteCmd(BH1750_RESET);

    // 设置连续高分辨率模式（1 lx精度，约120ms测量时间）
    BH1750_WriteCmd(BH1750_CONT_H_RES);

    // 等待第一次测量完成
    Delay_ms(180);
}

/**
  * @brief  从BH1750读取原始数据（2字节）
  * @param  无
  * @retval 原始光照值（0~65535）
  */
static uint16_t BH1750_ReadRaw(void)
{
    uint16_t data;
    uint8_t high, low;

    I2C1_Start();
    I2C1_SendByte((BH1750_ADDR << 1) | 0x01);   //发送地址+读
    I2C1_WaitAck();

    // 读取高字节
    high = I2C1_ReceiveByte();
    I2C1_Ack();

    // 读取低字节
    low = I2C1_ReceiveByte();
    I2C1_NAck();

    I2C1_Stop();

    data = (high << 8) | low;
    return data;
}

/**
  * @brief  读取光照强度（原始值）
  * @param  无
  * @retval 光照值（原始数据，需除以1.2得到lux）
  */
uint16_t BH1750_ReadLight(void)
{
    return BH1750_ReadRaw();
}

/**
  * @brief  读取光照强度（lux）
  * @param  无
  * @retval 光照强度（lux）
  */
float BH1750_ReadLightLux(void)
{
    uint16_t raw = BH1750_ReadRaw();
    // BH1750数据格式：lux = raw / 1.2
    return (float)raw / 1.2f;
}

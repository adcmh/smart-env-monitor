#include "i2c.h"
#include "delay.h"

// I2C1引脚操作宏
#define I2C1_SCL_HIGH()     GPIO_SetBits(I2C1_SCL_PORT, I2C1_SCL_PIN)
#define I2C1_SCL_LOW()      GPIO_ResetBits(I2C1_SCL_PORT, I2C1_SCL_PIN)
#define I2C1_SDA_HIGH()     GPIO_SetBits(I2C1_SDA_PORT, I2C1_SDA_PIN)
#define I2C1_SDA_LOW()      GPIO_ResetBits(I2C1_SDA_PORT, I2C1_SDA_PIN)
#define I2C1_SDA_READ()     GPIO_ReadInputDataBit(I2C1_SDA_PORT, I2C1_SDA_PIN)

// I2C2引脚操作宏
#define I2C2_SCL_HIGH()     GPIO_SetBits(I2C2_SCL_PORT, I2C2_SCL_PIN)
#define I2C2_SCL_LOW()      GPIO_ResetBits(I2C2_SCL_PORT, I2C2_SCL_PIN)
#define I2C2_SDA_HIGH()     GPIO_SetBits(I2C2_SDA_PORT, I2C2_SDA_PIN)
#define I2C2_SDA_LOW()      GPIO_ResetBits(I2C2_SDA_PORT, I2C2_SDA_PIN)
#define I2C2_SDA_READ()     GPIO_ReadInputDataBit(I2C2_SDA_PORT, I2C2_SDA_PIN)

/**
  * @brief  I2C1 GPIO初始化（PB6-SCL, PB7-SDA）
  * @param  无
  * @retval 无
  */
void I2C1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置PB6、PB7为开漏输出
    GPIO_InitStructure.GPIO_Pin = I2C1_SCL_PIN | I2C1_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;      //开漏输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 初始化时钟线和数据线为高电平
    I2C1_SCL_HIGH();
    I2C1_SDA_HIGH();
}

/**
  * @brief  I2C2 GPIO初始化（PB8-SCL, PB9-SDA）
  * @param  无
  * @retval 无
  */
void I2C2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // 配置PB8、PB9为开漏输出
    GPIO_InitStructure.GPIO_Pin = I2C2_SCL_PIN | I2C2_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;      //开漏输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C2_SCL_PORT, &GPIO_InitStructure);

    // 初始化时钟线和数据线为高电平
    I2C2_SCL_HIGH();
    I2C2_SDA_HIGH();
}

/**
  * @brief  I2C1起始信号
  * @param  无
  * @retval 无
  */
void I2C1_Start(void)
{
    I2C1_SDA_HIGH();
    I2C1_SCL_HIGH();
    Delay_us(4);
    I2C1_SDA_LOW();
    Delay_us(4);
    I2C1_SCL_LOW();
}

/**
  * @brief  I2C1停止信号
  * @param  无
  * @retval 无
  */
void I2C1_Stop(void)
{
    I2C1_SDA_LOW();
    I2C1_SCL_HIGH();
    Delay_us(4);
    I2C1_SDA_HIGH();
    Delay_us(4);
}

/**
  * @brief  I2C1发送一个字节
  * @param  byte: 要发送的字节
  * @retval 无
  */
void I2C1_SendByte(uint8_t byte)
{
    uint8_t i;
    for(i = 0; i < 8; i++)
    {
        if(byte & 0x80)
            I2C1_SDA_HIGH();
        else
            I2C1_SDA_LOW();
        byte <<= 1;
        Delay_us(2);
        I2C1_SCL_HIGH();
        Delay_us(2);
        I2C1_SCL_LOW();
        Delay_us(2);
    }
}

/**
  * @brief  I2C1接收一个字节
  * @param  无
  * @retval 接收到的字节
  */
uint8_t I2C1_ReceiveByte(void)
{
    uint8_t i, byte = 0;
    I2C1_SDA_HIGH();            //释放数据线
    for(i = 0; i < 8; i++)
    {
        byte <<= 1;
        I2C1_SCL_HIGH();
        Delay_us(2);
        if(I2C1_SDA_READ())
            byte |= 0x01;
        I2C1_SCL_LOW();
        Delay_us(2);
    }
    return byte;
}

/**
  * @brief  I2C1发送应答
  * @param  无
  * @retval 无
  */
void I2C1_Ack(void)
{
    I2C1_SDA_LOW();
    Delay_us(2);
    I2C1_SCL_HIGH();
    Delay_us(2);
    I2C1_SCL_LOW();
    Delay_us(2);
    I2C1_SDA_HIGH();
}

/**
  * @brief  I2C1发送非应答
  * @param  无
  * @retval 无
  */
void I2C1_NAck(void)
{
    I2C1_SDA_HIGH();
    Delay_us(2);
    I2C1_SCL_HIGH();
    Delay_us(2);
    I2C1_SCL_LOW();
    Delay_us(2);
}

/**
  * @brief  I2C1等待应答
  * @param  无
  * @retval 0:应答成功  1:应答失败
  */
uint8_t I2C1_WaitAck(void)
{
    uint8_t timeout = 0;
    I2C1_SDA_HIGH();
    Delay_us(1);
    I2C1_SCL_HIGH();
    Delay_us(1);
    while(I2C1_SDA_READ())
    {
        timeout++;
        if(timeout > 250)
        {
            I2C1_Stop();
            return 1;
        }
    }
    I2C1_SCL_LOW();
    return 0;
}

/**
  * @brief  I2C2起始信号
  * @param  无
  * @retval 无
  */
void I2C2_Start(void)
{
    I2C2_SDA_HIGH();
    I2C2_SCL_HIGH();
    Delay_us(5);
    I2C2_SDA_LOW();
    Delay_us(5);
    I2C2_SCL_LOW();
    Delay_us(2);
}

/**
  * @brief  I2C2停止信号
  * @param  无
  * @retval 无
  */
void I2C2_Stop(void)
{
    I2C2_SDA_LOW();
    I2C2_SCL_HIGH();
    Delay_us(4);
    I2C2_SDA_HIGH();
    Delay_us(4);
}

/**
  * @brief  I2C2发送一个字节
  * @param  byte: 要发送的字节
  * @retval 无
  */
void I2C2_SendByte(uint8_t byte)
{
    uint8_t i;
    for(i = 0; i < 8; i++)
    {
        if(byte & 0x80)
            I2C2_SDA_HIGH();
        else
            I2C2_SDA_LOW();
        byte <<= 1;
        Delay_us(3);
        I2C2_SCL_HIGH();
        Delay_us(5);
        I2C2_SCL_LOW();
        Delay_us(3);
    }
}

/**
  * @brief  I2C2接收一个字节
  * @param  无
  * @retval 接收到的字节
  */
uint8_t I2C2_ReceiveByte(void)
{
    uint8_t i, byte = 0;
    I2C2_SDA_HIGH();            //释放数据线
    for(i = 0; i < 8; i++)
    {
        byte <<= 1;
        I2C2_SCL_HIGH();
        Delay_us(2);
        if(I2C2_SDA_READ())
            byte |= 0x01;
        I2C2_SCL_LOW();
        Delay_us(2);
    }
    return byte;
}

/**
  * @brief  I2C2发送应答
  * @param  无
  * @retval 无
  */
void I2C2_Ack(void)
{
    I2C2_SDA_LOW();
    Delay_us(2);
    I2C2_SCL_HIGH();
    Delay_us(2);
    I2C2_SCL_LOW();
    Delay_us(2);
    I2C2_SDA_HIGH();
}

/**
  * @brief  I2C2发送非应答
  * @param  无
  * @retval 无
  */
void I2C2_NAck(void)
{
    I2C2_SDA_HIGH();
    Delay_us(2);
    I2C2_SCL_HIGH();
    Delay_us(2);
    I2C2_SCL_LOW();
    Delay_us(2);
}

/**
  * @brief  I2C2等待应答
  * @param  无
  * @retval 0:应答成功  1:应答失败
  */
uint8_t I2C2_WaitAck(void)
{
    uint8_t timeout = 0;
    I2C2_SDA_HIGH();
    Delay_us(1);
    I2C2_SCL_HIGH();
    Delay_us(1);
    while(I2C2_SDA_READ())
    {
        timeout++;
        if(timeout > 250)
        {
            I2C2_Stop();
            return 1;
        }
    }
    I2C2_SCL_LOW();
    return 0;
}

#include "dht11.h"
#include "delay.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

/**
  * @brief  DHT11初始化
  * @param  无
  * @retval 无
  */
void DHT11_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 先配置为输出，拉高
    GPIO_InitStructure.GPIO_Pin = DHT11_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   //推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_PORT, &GPIO_InitStructure);

    DHT11_IO_HIGH();
}

/**
  * @brief  DHT11起始信号
  * @param  无
  * @retval 1=成功, 0=失败
  */
static uint8_t DHT11_Start(void)
{
    uint8_t retry = 0;

    // 主机拉低≥18ms
    DHT11_IO_OUT();
    DHT11_IO_LOW();
    Delay_ms(20);

    // 主机拉高20~40us
    DHT11_IO_HIGH();
    Delay_us(30);

    // 切换为输入，等待DHT11拉低
    DHT11_IO_IN();

    // 等待DHT11拉低（80us）
    retry = 0;
    while(DHT11_IO_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    if(retry >= 100) return 0;

    // 等待DHT11拉高（80us）
    retry = 0;
    while(!DHT11_IO_READ() && retry < 100)
    {
        retry++;
        Delay_us(1);
    }
    if(retry >= 100) return 0;

    return 1;
}

/**
  * @brief  读取一个字节
  * @param  无
  * @retval 读取的数据
  */
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;
    uint8_t retry;

    for(i = 0; i < 8; i++)
    {
        // 等待低电平结束（50us）
        retry = 0;
        while(DHT11_IO_READ() && retry < 100)
        {
            retry++;
            Delay_us(1);
        }

        // 高电平持续时间决定0或1
        // 26-28us为0，70us为1
        retry = 0;
        while(!DHT11_IO_READ() && retry < 100)
        {
            retry++;
            Delay_us(1);
        }

        Delay_us(40);   //等待40us

        byte <<= 1;
        if(DHT11_IO_READ())
        {
            byte |= 0x01;
        }
    }

    return byte;
}

/**
  * @brief  读取DHT11数据
  * @param  data: 数据结构体指针
  * @retval 1=成功, 0=失败
  */
uint8_t DHT11_ReadData(DHT11_Data *data)
{
    uint8_t buf[5];
    uint8_t i;

    // 发送起始信号
    if(!DHT11_Start())
    {
        return 0;
    }

    // 读取5个字节
    for(i = 0; i < 5; i++)
    {
        buf[i] = DHT11_ReadByte();
    }

    // 校验
    if((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
    {
        data->humidity = buf[0];
        data->humidity_dec = buf[1];
        data->temperature = buf[2];
        data->temperature_dec = buf[3];
        data->check_sum = buf[4];
        return 1;
    }

    return 0;
}

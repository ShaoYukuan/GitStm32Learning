#include "stm32f4xx.h"
#include "i2c.h"
#include "delay.h" 

void Soft_I2C_Init(void)
{
  //使能GPIOB时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);

  //引脚初始化配置
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
  
  //初始化SCL和SDA为高电平
  I2C_SCL_H;
  I2C_SDA_H;
}

void I2C_Start(void)
{
  //SDA高电平->低电平,在SCL高电平时产生起始信号
  I2C_SCL_L;
  I2C_SDA_H;
  I2C_SCL_H;
  delay_us(5);
  I2C_SDA_L;
  delay_us(5);
  I2C_SCL_L;
}

void I2C_Stop(void)
{
  //SDA低电平->高电平,在SCL高电平时产生停止信号
  I2C_SCL_L;
  I2C_SDA_L;
  I2C_SCL_H;
  delay_us(5);
  I2C_SDA_H;
  delay_us(5);
  I2C_SCL_L;
}

void I2C_SendByte(uint8_t byte)
{
  for(int i = 0; i < 8; i++)
  {
    //发送数据位,从高位到低位
    if(byte & 0x80)
    {
      I2C_SDA_H;
      delay_us(5);
    }     
    else
    {
       I2C_SDA_L;
      delay_us(5);
    }   
    I2C_SCL_H;
    byte <<= 1; //左移一位,准备发送下一位
    delay_us(5);
    I2C_SCL_L;
    delay_us(5);
  }
}

uint8_t I2C_ReadByte(uint8_t ack)
{
  uint8_t byte = 0;
  for(int i = 0;i < 8; i++)
  {
    I2C_SCL_L;
    delay_us(5);
    I2C_SCL_H;
    delay_us(5);
    if(I2C_SDA_READ)
    byte |= (1 << (7 - i)); //读取数据位,从高位到低位
  }
  //接受完一字节数据后,发送应答信号，决定是否继续接收数据
  if(ack)
  {
    I2C_SCL_L;
    I2C_SDA_L; //发送ACK
    I2C_SCL_H;
    delay_us(5);
    I2C_SCL_L;
    delay_us(5);
    I2C_SDA_H; //释放SDA线
  }
  else
  {
    I2C_SCL_L;
    I2C_SDA_H; //发送NACK
    I2C_SCL_H;
    delay_us(5);
    I2C_SCL_L;
    delay_us(5);
  }
  return byte;
}

uint8_t I2C_Wait_Ack(uint16_t timeout)
{
  I2C_SDA_H; //释放SDA线
  delay_us(5);
  I2C_SCL_H;//产生时钟信号,等待从机应答
  delay_us(5);
  while(I2C_SDA_READ)
  {
    timeout--;
    delay_us(5);
    if(timeout == 0)
    {
      I2C_Stop();
      return 1; //未接收到应答
    }
  }
  I2C_SCL_L;
  delay_us(5);
  return 0; //接收到应答
}

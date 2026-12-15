#include "stm32f4xx.h"
#include "AT24C02.h"
#include "i2c.h"
#include "string.h"
#include "main.h"
#include "delay.h"

uint8_t AT24C02_WriteByte(uint8_t address,uint8_t Wdata)
{
  I2C_Start();
  I2C_SendByte(AT24C02_WADDRESS); //发送器件地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 1; //应答失败
  }
  I2C_SendByte(address); //发送存储地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 2; //应答失败
  }
  I2C_SendByte(Wdata); //发送数据
  if(I2C_Wait_Ack(100) != 0)
  {
    return 3; //应答失败
  }
  I2C_Stop();
  return 0; //成功
}

uint8_t AT24C02_WritePage(uint8_t address,uint8_t *Wdata)
{
  I2C_Start();
  I2C_SendByte(AT24C02_WADDRESS); //发送器件地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 1; //应答失败
  }
  I2C_SendByte(address); //发送存储地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 2; //应答失败
  }
  for(int i = 0;i < 8;i ++)
  {
    I2C_SendByte(*Wdata); //发送数据
    *Wdata ++;
    if(I2C_Wait_Ack(100) != 0)
  {
    return 3 + i; //应答失败
  }
  }
  I2C_Stop();
  return 0; //成功
}

uint8_t AT24C02_ReadData(uint8_t address,uint8_t *Rdata,uint16_t len)
{
  I2C_Start();
  I2C_SendByte(AT24C02_WADDRESS); //发送器件地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 1; //应答失败
  }
  I2C_SendByte(address); //发送存储地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 2; //应答失败
  }
   I2C_Start();
  I2C_SendByte(AT24C02_RADDRESS); //发送器件地址
  if(I2C_Wait_Ack(100) != 0)
  {
    return 3; //应答失败
  }
  for(int i = 0;i < len -1;i ++)
  {
    Rdata[i] = I2C_ReadByte(1); //读取数据,发送ACK
  }
  Rdata[len - 1] = I2C_ReadByte(0); //读取数据,发送NACK
  I2C_Stop();
  return 0; //成功
}

void AT24C02_ReadOTAInfo(void)
{
	//清零结构体成员
  memset(&OTA_Info,0,OTA_INFOCB_SIZE);
  //读取OTA更新标志位到AT24C02中
  AT24C02_ReadData(0,(uint8_t *)&OTA_Info.OTA_Flag,OTA_INFOCB_SIZE);
}

void AT24C02_WriteOTAInfo(void)
{
	 uint8_t *wptr;
    wptr = (uint8_t *)&OTA_Info;
    for(int i = 0;i < OTA_INFOCB_SIZE / 8;i ++)
    {
      AT24C02_WritePage(i*8,wptr + i*8);
      delay_ms(5);
    }
}




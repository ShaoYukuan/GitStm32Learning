/**
  ******************************************************************************
  * @file    main.c
  * @brief   STM32F407ZGT6 + ST 标准外设库(StdPeriph V1.4.0) 工程
  *
  ******************************************************************************
  */

#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"
#include "AT24C02.h"
#include "i2c.h"
#include "SPI.h"
#include "W25Q128.h"
#include "Flash.h"
#include "main.h"
#include "bootloder.h"

OTA_InfoCB OTA_Info;
//uint32_t wbuff[16*1024];

int main(void)
{
	Soft_I2C_Init();
  W25Q128_Init();
	Usart1_Init(921600);
	delay_init();
  
   //AT24C02写入读出测试
    uint8_t Buff[8] = {0,1,2,3,4,5,6,7};
	uint8_t buff[256] = 0;
  for(int j = 0;j < 32;j ++)
  {
     AT24C02_WritePage(8 * j,Buff);
     delay_ms(5);
  }
 

  AT24C02_ReadData(0,buff,256);
  for(int i = 0; i < 4; i++)
  {
    U1_printf("addr:0x%02X = 0x%02X\r\n", i, buff[i]);
  }
  AT24C02_ReadOTAInfo();
  Bootloder_Branch();
	 while(1)
	{
		
	}
}

/**
 * //接收数据测试:队列非空则取一帧
    if(U1_RxCB.URxDataOUT != U1_RxCB.URxDataIN)
    {
      //起始偏移和长度都来自中断记录
      uint16_t start = U1_RxCB.URxDataOUT->start;
      uint16_t len   = U1_RxCB.URxDataOUT->len;
      U1_printf("Rx_len:%d\r\n",len);
      //按偏移读,取模处理帧跨越缓冲区末尾的情况
      for(uint16_t i = 0; i < len; i++)
      {
         U1_printf("%c",U1_RxBuff[(start + i) % U1_RX_Size]);
      }
      U1_printf("\r\n");
      //out指针指向下一个缓存区间
      U1_RxCB.URxDataOUT++;
      //判断是否越界
      if(U1_RxCB.URxDataOUT >= U1_RxCB.URxDataEND)
      {
        U1_RxCB.URxDataOUT = &U1_RxCB.URxDataPtr[0];
      }
    }
 */

 //AT24C02写入读出测试
/*uint8_t Buff[8] = {0,1,2,3,4,5,6,7};
	uint8_t buff[256] = 0;
  for(int j = 0;j < 32;j ++)
  {
     AT24C02_WritePage(8 * j,Buff);
     delay_ms(5);
  }
 

  AT24C02_ReadData(0,buff,256);
  for(int i = 0; i < 256; i++)
  {
    U1_printf("addr:0x%02X = 0x%02X\r\n", i, buff[i]);
  }
  */

  /*W25Q128功能测试
  W25Q128_Erase64K(0);

  uint8_t wdata[256];
  uint8_t rdata[256];

  //写入数据
  for(int i = 0;i < 256;i ++)
  {
    for(int j = 0;j < 256;j ++)
    {
      wdata[j] = i;
    }
    W25Q128_PageWrite(wdata,i); 
  }
  delay_ms(50);
  //读取数据
  for(int i = 0;i < 256;i ++)
  {
    W25Q128_Read(rdata,i * 256,256);
    for(int j = 0;j < 256;j ++)
    {
     U1_printf("addr:%d = num:0x%x\r\n",i,rdata[j]);
    }

  }

*/
/*F407Flash擦，写，读测试
for(int i = 0;i < 16*1024;i ++)
  {
    wbuff[i] = 0x12345678;
  }
  F407_EraseFlash(FLASH_Sector_4);

//  F4087_WriteFlash(0x08010000,wbuff,64*1024);

  for(int j = 0;j < 16;j ++)
  {
    U1_printf("0x%x\r\n",*(uint32_t *)(0x08010000 + (j * 4)));
  }
  */




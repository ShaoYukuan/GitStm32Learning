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
#include "bootloader.h"

OTA_InfoCB OTA_Info;
UpDataA_CB UpDataA;
uint32_t BootLoderStatusFlag;
//uint32_t wbuff[16*1024];

int main(void)
{
	Soft_I2C_Init();
	Usart1_Init(921600);
	delay_init();
  W25Q128_Init();
 
  AT24C02_ReadOTAInfo();  //从24C02中读取OTA_Info结构体
  U1_printf("OTA_Flag:0x%08X\r\n", OTA_Info.OTA_Flag); //获取当前OTA_Flag标志位状态
  Bootloader_Branch();    //分支判断
	 while(1)
	{
    if(U1_RxCB.URxDataOUT != U1_RxCB.URxDataIN)
    {
      //起始偏移和长度都来自中断记录
      uint16_t start = U1_RxCB.URxDataOUT->start;
      uint16_t len   = U1_RxCB.URxDataOUT->len;
      
      uint8_t cmd[133];
      uint16_t i, n;

      if(BootLoderStatusFlag & IAP_XMODEM_DATA_FLAG)
      {
          n = (len > 133) ? 133 : len;     // XMODEM 整帧
      }
      else if(BootLoderStatusFlag & IAP_SETVERSION_FLAG)
      {
		  n = (len > 20) ? 20 : len;		// 版本号帧，上限 20
      }
      else 
      {
          n = (len < 8) ? len : 8;          // 命令行
      }
      for(i = 0; i < n; i++)
      {
          cmd[i] = U1_RxBuff[(start + i) % U1_RX_Size];
      }
      BootLoader_Event(cmd, n);

      //out指针指向下一个缓存区间
      U1_RxCB.URxDataOUT++;
      //判断是否越界
      if(U1_RxCB.URxDataOUT >= U1_RxCB.URxDataEND)
      {
        U1_RxCB.URxDataOUT = &U1_RxCB.URxDataPtr[0];
      }
    }

    if(BootLoderStatusFlag & IAP_XMODEM_C_FLAG)
    {
      delay_ms(10);
      if(UpDataA.XmodemTimeout >= 100)
      {
        U1_printf("C");
        UpDataA.XmodemTimeout = 0;
      }
      UpDataA.XmodemTimeout ++;
    }
    
  if(BootLoderStatusFlag & UPDATA_A_FLAG)
    {
      //更新A区
      U1_printf("len:%d\r\n",OTA_Info.Firelen[UpDataA.W25Q128_BlockNum]);
      if(OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] % 4 == 0)
      {
        for(uint32_t sector = FLASH_Sector_4; sector <= FLASH_Sector_11; sector += 0x8)
        {
            F407_EraseFlash(sector);
        }
        int i;
        for( i = 0;i < OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] / 1024;i ++)
        {
          W25Q128_Read(UpDataA.UpDataBuff,UpDataA.W25Q128_BlockNum *64 *1024 +i *1024,1024);
          F407_WriteFlash(F407_A_SADDR + i*1024,(uint32_t *)UpDataA.UpDataBuff,1024);
        }
        if(OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] % 1024 != 0)
        {
          W25Q128_Read(UpDataA.UpDataBuff,UpDataA.W25Q128_BlockNum *64 *1024 +i *1024,OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] % 1024);
          F407_WriteFlash(F407_A_SADDR + i*1024,(uint32_t *)UpDataA.UpDataBuff,OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] % 1024); 
        }
        if(UpDataA.W25Q128_BlockNum == 0)
        {
          OTA_Info.OTA_Flag = 0;
          AT24C02_WriteOTAInfo();
        }
        U1_printf("A区更新完毕！\r\n");
        NVIC_SystemReset();
      }
      else
      {
        U1_printf("len error!\r\n");
        //清空标志位
        BootLoderStatusFlag &= ~UPDATA_A_FLAG;
      }
    }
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


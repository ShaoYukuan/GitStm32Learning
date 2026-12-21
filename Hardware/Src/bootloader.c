#include "stm32f4xx.h"
#include "bootloader.h"
#include "main.h"
#include "usart.h"
#include "delay.h"
#include <string.h>
#include "Flash.h"
#include <stdio.h>
#include "AT24C02.h"
#include "W25Q128.h"

load_a load_A;

void Bootloader_Branch(void)
{
  if(Bootloader_Enter(20) == 0)
  {
    if(OTA_Info.OTA_Flag == OTA_SET_FLAG)
    {
      U1_printf("OTA_SET\r\n");
      BootLoderStatusFlag |= UPDATA_A_FLAG;
      UpDataA.W25Q128_BlockNum = 0;
    }
    else
    {
      U1_printf("Jump to partition A\r\n");
    LOAD_A(F407_A_SADDR);
    }
  }
    U1_printf("Enter command line\r\n");
    BootLoader_Info();
  
    
}
uint8_t Bootloader_Enter(uint8_t timeout)
{
U1_printf("Input 'y' within %dms to enter Boot Loader command line\r\n", timeout * 100);
  while(timeout --)
  {
    delay_ms(100);
    if(U1_RxBuff[0] == 'y')
    {
      return 1;           //  进入命令行
    }
  }
  return 0;               //  不进入命令行
}
void BootLoader_Info(void)
{
  U1_printf("\r\n");
  U1_printf("[1] Erase Area A\r\n");          // 擦除A区
  U1_printf("[2] IAP download program to Area A via UART\r\n"); // 串口IAP下载A区程序
  U1_printf("[3] Set OTA version\r\n");        // 设置OTA版本号
  U1_printf("[4] Query OTA version\r\n");      // 查询OTA版本号
  U1_printf("[5] Download program to external Flash\r\n"); // 向外部Flash下载程序
  U1_printf("[6] Run program from external Flash\r\n");    // 使用外部Flash中程序
  U1_printf("[7] Reset\r\n");                  // 重启

}
void BootLoader_Event(uint8_t *data,uint8_t datalen)
{
  if(BootLoderStatusFlag == 0)
  {
    if((datalen == 1)&&(data[0] == '1'))
    {
      for(uint32_t sector = FLASH_Sector_4; sector <= FLASH_Sector_11; sector += 0x8)
        {
            F407_EraseFlash(sector);
        }
        U1_printf("Erase Area A\r\n");          // 擦除A区
    }
    else if((datalen == 1)&&(data[0] == '2'))
    {
      U1_printf("Download firmware to Area A via XMODEM, please send a .bin file\r\n");
      for(uint32_t sector = FLASH_Sector_4; sector <= FLASH_Sector_11; sector += 0x8)
      {
          F407_EraseFlash(sector);
      }
      BootLoderStatusFlag |= IAP_XMODEM_C_FLAG | IAP_XMODEM_DATA_FLAG;
      UpDataA.XmodemTimeout = 0;                 
      UpDataA.XmodemNum = 0;
      delay_ms(100);
    }
    else if((datalen == 1)&&(data[0] == '3'))
    {
      U1_printf("Set OTA version\r\n");
      BootLoderStatusFlag |= IAP_SETVERSION_FLAG;
    }
    else if((datalen == 1)&&(data[0] == '4'))
    {
      U1_printf("Query the current version number\r\n");
      U1_printf("Current version:%s\r\n",OTA_Info.OTA_ver);
       BootLoader_Info();
    }
    else if((datalen == 1)&&(data[0] == '5'))
    {
      U1_printf("向外部FLASH中下载程序，请输入下载到的块编号(1-9)\r\n");
      BootLoderStatusFlag |= COM_5_FLAG;
    }
     else if((datalen == 1)&&(data[0] == '6'))
    {
      U1_printf("使用外部FLASH内程序，请输入程序的块编号(1-9)\r\n");
      BootLoderStatusFlag |= COM_6_FLAG;
    }
    else if((datalen == 1)&&(data[0] == '7'))
    {
      U1_printf("Reset\r\n");                  // 重启
      delay_ms(100);
      NVIC_SystemReset();
    }
  }
	else if(BootLoderStatusFlag & IAP_XMODEM_DATA_FLAG)
  {
    if((datalen == 133) && (data[0] == 0x01))
    {
      BootLoderStatusFlag &=~(IAP_XMODEM_C_FLAG);
      UpDataA.XmodemCRC = Xmodem_CRC16(&data[3],128);
      if(UpDataA.XmodemCRC == ((uint16_t)data[131] << 8) | data[132])
      {
        UpDataA.XmodemNum ++;
        memcpy(&UpDataA.UpDataBuff[ ((UpDataA.XmodemNum - 1) % (1024 / 128)) * 128 ], &data[3], 128);
        if(UpDataA.XmodemNum %(1024/128) == 0)
        {
          if(BootLoderStatusFlag & COM_5_XMODEM_FLAG)
          {
            for(int i = 0;i < 4;i ++)
            {
              W25Q128_PageWrite(&UpDataA.UpDataBuff[i * 256],(UpDataA.XmodemNum / 8 - 1) * 4 + i + UpDataA.W25Q128_BlockNum * 64 * 4);
            }
          }
          else
          {
            F407_WriteFlash(F407_A_SADDR +((UpDataA.XmodemNum / (1024 / 128))- 1)*1024 ,(uint32_t *)UpDataA.UpDataBuff,1024);
          }
        }
        U1_printf("\x06");  //发送ACK
      }
      else
      {
        U1_printf("\x15");  // 发送NACK
      }
    }
    else if((datalen == 1) && (data[0] == 0x04))
    {
      U1_printf("\x06");
      if(UpDataA.XmodemNum %(1024/128) != 0)
      {
        if(BootLoderStatusFlag & COM_5_XMODEM_FLAG)
        {
          for(int i = 0;i < 4;i ++)
          {
            W25Q128_PageWrite(&UpDataA.UpDataBuff[i * 256],(UpDataA.XmodemNum / 8) * 4 + i + UpDataA.W25Q128_BlockNum * 64 * 4);
          }
        }
        else
        {
          F407_WriteFlash(F407_A_SADDR +((UpDataA.XmodemNum / (1024 / 128)))*1024 ,(uint32_t *)UpDataA.UpDataBuff,UpDataA.XmodemNum %(1024/128) * 128);
        }
      }
      BootLoderStatusFlag &= ~IAP_XMODEM_DATA_FLAG;
      if(BootLoderStatusFlag & COM_5_XMODEM_FLAG)
      {
        BootLoderStatusFlag &= ~COM_5_XMODEM_FLAG;
        OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] = UpDataA.XmodemNum * 128;
        AT24C02_WriteOTAInfo();
        delay_ms(100);
        BootLoader_Info();
      }
      else
      {
        delay_ms(100);
        NVIC_SystemReset();
      }

    }
  }
  else if(BootLoderStatusFlag & IAP_SETVERSION_FLAG)
  {
    int temp;
     if(datalen == 20)
     {
      if((sscanf((char *)data,"VER-%d.%d.%d-%d-%d-%d",&temp,&temp,&temp,&temp,&temp,&temp) == 6))
      {
        memset(OTA_Info.OTA_ver,0,32);
        memcpy(OTA_Info.OTA_ver,data,20);
        AT24C02_WriteOTAInfo();
        U1_printf("Version set OK, current version:%s\r\n",OTA_Info.OTA_ver);
        BootLoader_Info();
        BootLoderStatusFlag &= ~ IAP_SETVERSION_FLAG;
      }
      else
      {
        U1_printf("Version format error, please set again!\r\n");
      }
     }
     else
     {
	    U1_printf("Version length error, got %d bytes\r\n", datalen);
      U1_printf("Version length error, please set again!\r\n");
     }
  }
  else if(BootLoderStatusFlag & COM_5_FLAG)
  {
    if(datalen == 1)
    {
      if(data[0] >= 0x31 && data[0] <= 0x39)
      {
        UpDataA.W25Q128_BlockNum = data[0] - 0x30;
        BootLoderStatusFlag |= IAP_XMODEM_C_FLAG | IAP_XMODEM_DATA_FLAG | COM_5_XMODEM_FLAG;
        UpDataA.XmodemTimeout = 0;                 
        UpDataA.XmodemNum = 0;
        OTA_Info.Firelen[UpDataA.W25Q128_BlockNum] = 0;
        W25Q128_Erase64K(UpDataA.W25Q128_BlockNum);
        U1_printf("通过Xmodem协议向外部FLASH中第%d块中下载程序，请使用bin格式文件\r\n",UpDataA.W25Q128_BlockNum);
        BootLoderStatusFlag &= ~COM_5_FLAG;
      }
      else
      {
        U1_printf("块编号输入不在规定范围内！请重新输入！\r\n");
      }
    }
    else
    {
      U1_printf("输入的块编号长度错误！请重新输入！\r\n");
    }
  }
  else if(BootLoderStatusFlag & COM_6_FLAG)
  {
    if(datalen == 1)
    {
      if(data[0] >= 0x31 && data[0] <= 0x39)
      {
        UpDataA.W25Q128_BlockNum = data[0] - 0x30;
        BootLoderStatusFlag |= UPDATA_A_FLAG;
        BootLoderStatusFlag &= ~COM_6_FLAG;
      }
      else
      {
        U1_printf("块编号输入不在规定范围内！请重新输入！\r\n");
      }
    }
    else
    {
      U1_printf("输入的块编号长度错误！请重新输入！\r\n");
    }
  }
}
//汇编指令设置sp，A区起始地址0x080100000，给到sp寄存器
__asm void MSR_SP(uint32_t addr)
{
  MSR MSP,r0
  BX r14
}

void LOAD_A(uint32_t addr)
{
  if((*(uint32_t *)addr >= 0x20000000)&&(*(uint32_t *)addr <= 0x20020000))
  {
    __disable_irq();//关闭中断
    BootLoader_Clear();

    SCB->VTOR = addr; //更改中断向量表位置
    MSR_SP(*(uint32_t *)addr);//换栈
    load_A = (load_a)*(uint32_t *)(addr + 4);
    
	load_A();
  }
  else
  {
    U1_printf("Jump to Area A failed\r\n");
  }
}

void BootLoader_Clear(void)
{
  USART_DeInit(USART1);
  GPIO_DeInit(GPIOA);
  GPIO_DeInit(GPIOB);

}

uint16_t Xmodem_CRC16(uint8_t *data,uint16_t datalen)
{
  uint8_t i;
  uint16_t Crcinit = 0x0000;
  uint16_t CrciPoly = 0x1021;

  while(datalen --)
  {
    Crcinit = (*data << 8) ^ Crcinit;
    for(i = 0;i < 8;i ++)
    {
      if(Crcinit&0x8000)
      {
        Crcinit = (Crcinit << 1) ^ CrciPoly;
      }
      else
      {
        Crcinit = (Crcinit << 1);
      }
    }
    data ++;
  }
  return Crcinit;
}


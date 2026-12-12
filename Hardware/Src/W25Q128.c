#include "stm32f4xx.h"
#include "W25Q128.h"
#include "SPI.h"
void W25Q128_Init(void)
{
  //使能GPIOB时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);

   /* 配置 PB14 为软件片选 CS，普通输出 */
  GPIO_InitTypeDef GPIO_InitStructure;
  GPIO_StructInit(&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
  GPIO_Init(GPIOB,&GPIO_InitStructure);

  /* CS 默认拉高，不选中从设备 */
  CS_DISABLE;
  SPI1_Init();
}

void W25Q128_WaitBusy(void)
{
  //定义变量接收寄存器忙状态
  uint8_t state;
  do
  {
    CS_ENABLE;
    SPI_ReadWriteByte(0x05);
    state = SPI_ReadWriteByte(0xff);
  } while ((state & 0x01) == 0x01);
  CS_DISABLE;
}

void W25Q128_Enable(void)
{
  W25Q128_WaitBusy();
  CS_ENABLE;
  SPI_ReadWriteByte(0x06);
  CS_DISABLE;
}

void W25Q128_Erase64K(uint8_t blockbum)
{
  uint8_t addr[4];
  addr[0] = 0xD8;
  addr[1] = (blockbum*64*1024) >> 16;
  addr[2] = (blockbum*64*1024) >> 8;
  addr[3] = (blockbum*64*1024) >> 0;

  W25Q128_WaitBusy();
  W25Q128_Enable();
  CS_ENABLE;
  SPI_WriteData(addr,4);
  CS_DISABLE;
  W25Q128_WaitBusy();
}

void W25Q128_PageWrite(uint8_t *wbuff,uint16_t pagenum)
{
  uint8_t wdata[4];
  wdata[0] = 0x02;
  wdata[1] = (pagenum*256) >> 16;
  wdata[2] = (pagenum*256) >> 8;
  wdata[3] = (pagenum*256) >> 0;

  W25Q128_WaitBusy();
  W25Q128_Enable();
  CS_ENABLE;
  SPI_WriteData(wdata,4);
  SPI_WriteData(wbuff,256);
  CS_DISABLE;
  W25Q128_WaitBusy();
}

void W25Q128_Read(uint8_t *rbuff,uint32_t addr,uint32_t datalen)
{
  uint8_t wdata[4];
  wdata[0] = 0x03;
  wdata[1] = (addr) >> 16;
  wdata[2] = (addr) >> 8;
  wdata[3] = (addr) >> 0;

  W25Q128_WaitBusy();
  CS_ENABLE;
  SPI_WriteData(wdata,4);
  SPI_ReadData(rbuff,datalen);
  CS_DISABLE;
  W25Q128_WaitBusy();
}

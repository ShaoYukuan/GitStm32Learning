/**
  ******************************************************************************
  * @file    main.c
  * @brief   STM32F407ZGT6 + ST 标准外设库(StdPeriph V1.4.0) 最小工程
  *
  ******************************************************************************
  */

#include "stm32f4xx.h"
#include "usart.h"
#include "delay.h"

int main(void)
{
	
	Usart1_Init(921600);
	delay_init();
    while(1)
	{
		delay_ms(1000);
		U1_printf("Hello World!\r\n");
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

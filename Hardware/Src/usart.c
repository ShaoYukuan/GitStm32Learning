#include "stm32f4xx.h"
#include "usart.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
//串口接收缓冲区(DMA以循环模式持续写入,地址固定在首地址)
uint8_t U1_RxBuff[U1_RX_Size];
//串口发送缓冲区
uint8_t U1_TxBuff[U1_TX_Size];
//上次空闲中断时DMA的写指针,作为本帧的起始偏移
static uint16_t s_lastPos = 0;
//接收数据缓冲区结构体变量
UCB_CB U1_RxCB;

void Usart1_Init(uint32_t bandrate)
{
	//使能GPIOA时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	//使能USART1时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	//配置PA9和PA10为复用功能
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);

	//引脚初始化配置
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	//串口初始化配置
	USART_InitTypeDef USART_InitStructure;
	USART_StructInit(&USART_InitStructure);
	USART_InitStructure.USART_BaudRate = bandrate;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Init(USART1,&USART_InitStructure);

	USART_DMACmd(USART1,USART_DMAReq_Rx,ENABLE);

	//串口空闲中断配置
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	USART_ITConfig(USART1,USART_IT_IDLE,ENABLE);

	U1Rx_Ptr_Init();
	DMA_Rx_Init();
	//使能串口
	USART_Cmd(USART1,ENABLE);
}

void DMA_Rx_Init(void)
{
	//使能DMA2时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);

	//复位后确认Stream处于禁止态再配置
	DMA_DeInit(DMA2_Stream2);
	while(DMA_GetCmdStatus(DMA2_Stream2) != DISABLE){}

	//DMA配置
	DMA_InitTypeDef DMA_InitStructure;
	DMA_StructInit(&DMA_InitStructure);
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(USART1->DR);
	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)U1_RxBuff;
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
	//整块缓冲区循环搬运,不再依赖Rx_MAX+1
	DMA_InitStructure.DMA_BufferSize = U1_RX_Size;
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	//循环模式:NMTR减到0自动重装,永不停止,不需要每帧重建
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
	DMA_Init(DMA2_Stream2,&DMA_InitStructure);

	DMA_Cmd(DMA2_Stream2,ENABLE);
}

//指针指向初始化
void U1Rx_Ptr_Init(void)
{
	//IN指针指向第一个缓存区间
	U1_RxCB.URxDataIN = &U1_RxCB.URxDataPtr[0];
	//OUT指针指向第一个缓存区间
	U1_RxCB.URxDataOUT = &U1_RxCB.URxDataPtr[0];
	//END指向数组末尾后一位,这样NUM个槽都能用满
	U1_RxCB.URxDataEND = &U1_RxCB.URxDataPtr[NUM];
	//写指针归零,与DMA上电后NDTR=BufferSize的状态对应
	s_lastPos = 0;
	U1_RxCB.URx_counter = 0;
}

void U1_printf(char *format,...)
{
	uint16_t i;
	va_list listdata;
	va_start(listdata, format);
	vsprintf((char *)U1_TxBuff, format, listdata);
	va_end(listdata);

	for(i = 0;i < strlen((char *)U1_TxBuff);i++)
	{
		//等待发送缓冲区空
		while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
		USART_SendData(USART1,U1_TxBuff[i]);
	}
		while(USART_GetFlagStatus(USART1,USART_FLAG_TC) == RESET);
}

//串口中断服务函数
void USART1_IRQHandler(void)
{
	uint32_t sr,dummy;
	uint16_t start,head,len;
	UCB_URxBuffptr *next;

	//判断空闲中断
	 if((USART1->SR & USART_FLAG_IDLE) == RESET)
        return;

	//先读SR再读DR,一次清掉IDLE、ORE、RXNE
	sr = USART1->SR;
	dummy = USART1->DR;
	(void)dummy;

	

	//本帧起点就是上次记录的写指针
	start = s_lastPos;
	//当前DMA写指针 = 总长度 - 还剩多少没搬
	head = U1_RX_Size - DMA_GetCurrDataCounter(DMA2_Stream2);
	//本帧长度,处理写指针回绕
	len = (head >= start) ? (head - start) : (U1_RX_Size - start + head);
	s_lastPos = head;

	//重复空闲中断,没有新字节,直接退出
	if(len == 0)
		return;

	//队列满判断:下一个写槽正好是读槽时丢弃本帧,不覆盖未消费的数据
	next = U1_RxCB.URxDataIN + 1;
	if(next >= U1_RxCB.URxDataEND)
		next = &U1_RxCB.URxDataPtr[0];
	if(next == U1_RxCB.URxDataOUT)
		return;

	//只记录位置和长度,全程不碰DMA寄存器
	U1_RxCB.URxDataIN->start = start;
	U1_RxCB.URxDataIN->len = len;
	U1_RxCB.URxDataIN = next;
	U1_RxCB.URx_counter = len;
}

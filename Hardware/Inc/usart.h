#ifndef USART_H
#define USART_H

//串口1接收缓冲区长度(DMA循环写入,整块缓冲区)
#define U1_RX_Size 2048
//串口1发送缓冲区长度
#define U1_TX_Size 2048
//单次接收最大值(仅作协议层参考,循环模式不再用它设DMA长度)
#define Rx_MAX 256
//软件帧队列深度
#define NUM 10
//帧记录:用缓冲区偏移量代替指针,天然支持帧跨越缓冲区末尾
typedef struct
{
	uint16_t start;// 本帧在 U1_RxBuff 中的起始偏移(0 ~ U1_RX_Size-1)
	uint16_t len;  // 本帧长度(字节)
}UCB_URxBuffptr;
//接收帧队列结构体
typedef struct
{
	//本帧长度,便于调试观察
	uint16_t URx_counter;
	UCB_URxBuffptr URxDataPtr[NUM];// 结构体数组：NUM 个帧记录槽
	// 三个结构体指针，指向上面数组里的某一个 UCB_URxBuffptr
	UCB_URxBuffptr *URxDataIN;
	UCB_URxBuffptr *URxDataOUT;
	UCB_URxBuffptr *URxDataEND;
}UCB_CB;

void U1Rx_Ptr_Init(void);
void DMA_Rx_Init(void);
void Usart1_Init(uint32_t bandrate);
void U1_printf(char *format,...);

extern UCB_CB U1_RxCB;
//接收缓冲区定义在usart.c,主循环按偏移读取帧数据时需要访问
extern uint8_t U1_RxBuff[U1_RX_Size];

#endif

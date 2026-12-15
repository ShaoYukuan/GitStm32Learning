#include "stm32f4xx.h"
#include "bootloder.h"
#include "main.h"
#include "usart.h"

load_a load_A;

void Bootloder_Branch(void)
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
    BootLoder_Clear();

    SCB->VTOR = addr; //更改中断向量表位置
    MSR_SP(*(uint32_t *)addr);//换栈
    load_A = (load_a)*(uint32_t *)(addr + 4);
    
	load_A();
  }
}

void BootLoder_Clear(void)
{
  USART_DeInit(USART1);
  GPIO_DeInit(GPIOA);
  GPIO_DeInit(GPIOB);

}

#include "stm32f4xx.h"
#include "delay.h"

void delay_init(void)
{
  SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK);
}

void delay_us(uint32_t us)
{
  uint32_t ticks = us * (SystemCoreClock / 1000000);
 
  SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
  SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk; // 关闭中断
  SysTick->LOAD = ticks - 1; // 设置计数器的重装值
  SysTick->VAL = 0; // 清空计数器
  SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; // 开启计数器
  while(!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)); // 等待计数器到达0
  SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭计数器
}

void delay_ms(uint32_t ms)
{
  while(ms--)
  {
    delay_us(1000);
  }
}




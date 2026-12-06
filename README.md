# STM32F407 嵌入式学习日志

记录 STM32F407ZGT6 的学习过程，按工程提交。重点不是做出完整产品，而是把每个外设的原理和踩过的坑弄清。

## 当前工程：串口 DMA 循环接收

- 芯片：STM32F407ZGT6，外部晶振 8 MHz
- 串口：USART1，TX=PA9 / RX=PA10，波特率 921600
- 接收方案：DMA2_Stream2 + Channel4，Circular 循环模式
- 帧结束判断：USART IDLE 空闲中断，读 SR 再读 DR 清标志
- 接收长度：通过 DMA_GetCurrDataCounter() 读 NDTR 计算，缓冲区 2048 字节
- 状态：编译通过，串口助手可正常回显

## 已解决的几个坑

1. 串口乱码：板载晶振 8 MHz，工程默认 25 MHz。改 HSE_VALUE=8000000、PLL_M=8 后波特率才准。
2. IDLE 标志清不掉：必须"读 SR → 读 DR"，不能用 USART_ClearFlag(USART_FLAG_IDLE)。
3. Normal 模式第二次 len=0：改用 Circular 模式 + NDTR 差值，不再在中断里反复开关 DMA。
4. 一次 printf 打印多行：CH340 的 DTR/RTS 会在打开串口助手时复位芯片，保持串口助手常开即可。

## 后续计划

- 串口接收帧解析与命令分发
- Ymodem / 自定义协议 OTA 升级
- Bootloader 与 App 跳转

## 工程目录

Keil 工程位于 `00_Template_F407ZGT6 - 副本/`。

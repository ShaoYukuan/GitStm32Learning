#ifndef BOOTLOADER_H
#define BOOTLOADER_H

typedef void (*load_a)(void);

void Bootloader_Branch(void);
__asm void MSR_SP(uint32_t addr);
void LOAD_A(uint32_t addr);
void BootLoader_Clear(void);
uint8_t Bootloader_Enter(uint8_t timeout);
void BootLoader_Info(void);
void BootLoader_Event(uint8_t *data,uint8_t datalen);
uint16_t Xmodem_CRC16(uint8_t *data,uint16_t datalen);
#endif

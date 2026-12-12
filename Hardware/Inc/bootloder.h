#ifndef BOOTLODER_H
#define BOOTLODER_H

typedef void (*load_a)(void);

void Bootloder_Branch(void);
__asm void MSR_SP(uint32_t addr);
void LOAD_A(uint32_t addr);
void BootLoder_Clear(void);
#endif

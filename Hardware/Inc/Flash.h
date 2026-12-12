#ifndef FLASH_H
#define FLASH_H

void F407_EraseFlash(uint32_t Sector);
void F4087_WriteFlash(uint32_t addr,uint32_t*wdata,uint32_t wnum);

#endif


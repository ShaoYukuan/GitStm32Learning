#include "stm32f4xx.h"
#include "Flash.h"

void F407_EraseFlash(uint32_t Sector)
{
  FLASH_Unlock();
  FLASH_EraseSector(Sector,VoltageRange_3);
  FLASH_Lock();
}

void F4087_WriteFlash(uint32_t addr,uint32_t*wdata,uint32_t wnum)
{
  FLASH_Unlock();
  while(wnum >= 4)
  {
    if (FLASH_ProgramWord(addr, *wdata) != FLASH_COMPLETE)
            break;
    wnum -=4;
    addr +=4;
    wdata ++;

  }
  FLASH_Lock();
}



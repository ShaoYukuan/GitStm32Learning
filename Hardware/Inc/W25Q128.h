#ifndef W25Q128_H
#define W25Q128_H

/* CS 默认拉高，不选中从设备 */
#define CS_DISABLE GPIO_SetBits(GPIOB,GPIO_Pin_14)
#define CS_ENABLE GPIO_ResetBits(GPIOB,GPIO_Pin_14)

void W25Q128_Init(void);
void W25Q128_WaitBusy(void);
void W25Q128_Enable(void);
void W25Q128_Erase64K(uint8_t blockbum);
void W25Q128_PageWrite(uint8_t *wbuff,uint16_t pagenum);
void W25Q128_Read(uint8_t *rbuff,uint32_t addr,uint32_t datalen);
#endif

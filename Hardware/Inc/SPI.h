#ifndef SPI_H
#define SPI_H

void SPI1_Init(void);
uint8_t SPI_ReadWriteByte(uint8_t byte);
void SPI_WriteData(uint8_t *wdata,uint16_t datalen);
void SPI_ReadData(uint8_t *rdata,uint16_t datalen);

#endif

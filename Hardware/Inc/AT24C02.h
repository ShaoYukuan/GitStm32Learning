#ifndef AT24C02_H
#define AT24C02_H

#define AT24C02_WADDRESS 0xA0 // AT24C02 I2C address
#define AT24C02_RADDRESS 0xA1 

uint8_t AT24C02_WriteByte(uint8_t address,uint8_t Wdata);
uint8_t AT24C02_WritePage(uint8_t address,uint8_t *Wdata);
uint8_t AT24C02_ReadData(uint8_t address,uint8_t *Rdata,uint16_t len);
void AT24C02_ReadOTAInfo(void);
void AT24C02_WriteOTAInfo(void);
#endif

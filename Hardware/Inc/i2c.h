#ifndef I2C_H
#define I2C_H

#define I2C_SCL_H GPIO_SetBits(GPIOB,GPIO_Pin_8)
#define I2C_SCL_L GPIO_ResetBits(GPIOB,GPIO_Pin_8)
#define I2C_SDA_H GPIO_SetBits(GPIOB,GPIO_Pin_9)
#define I2C_SDA_L GPIO_ResetBits(GPIOB,GPIO_Pin_9)
#define I2C_SDA_READ GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9)

void Soft_I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_SendByte(uint8_t byte);
uint8_t I2C_ReadByte(uint8_t ack);
uint8_t I2C_Wait_Ack(uint16_t timeout);

#endif


#ifndef MAIN_H
#define MAIN_H

/* Flash 分区：F407ZGT6，1MB，12 个扇区 */
#define F407_FLASH_SADDR   ((uint32_t)0x08000000)   // Flash 起始地址

/* B区(Bootloader)：扇区0~3，4×16KB = 64KB */
#define F407_B_SADDR       F407_FLASH_SADDR                 // 0x08000000
#define F407_B_SIZE        ((uint32_t)64 * 1024)            // 64 KB
#define F407_B_END         (F407_B_SADDR + F407_B_SIZE)     // 0x08010000

/* A区(App)：扇区4~11，起始正好是扇区4的边界 */
#define F407_A_SADDR       F407_B_END                       // 0x08010000
#define F407_A_END         ((uint32_t)0x08100000)           // Flash 结束
#define F407_A_SIZE        (F407_A_END - F407_A_SADDR)      // 960 KB

/* 擦除函数专用：传扇区号宏，不传地址 */
#define F407_B_SECTOR_START   FLASH_Sector_0
#define F407_B_SECTOR_END     FLASH_Sector_3
#define F407_A_SECTOR_START   FLASH_Sector_4
#define F407_A_SECTOR_END     FLASH_Sector_11

#define UPDATA_A_FLAG 0x00000001        //A区更新事件标志位
#define IAP_XMODEM_C_FLAG 0x00000002
#define IAP_XMODEM_DATA_FLAG 0x00000004
#define IAP_SETVERSION_FLAG 0x00000008
#define COM_5_FLAG  0x00000010
#define COM_5_XMODEM_FLAG  0x00000020
#define COM_6_FLAG  0x00000040



#define OTA_SET_FLAG 0x66666666

typedef struct 
{
  //OTA控制成员
  uint32_t OTA_Flag;
  uint32_t Firelen[11]; //文件长度，0号成员固定对应OTA大小
  uint8_t OTA_ver[32];  //版本号格式  VER-1.0.0-2026-12-17  长度为20  VER-2.0.0-2026-12-17
}OTA_InfoCB;

typedef struct 
{
  uint8_t UpDataBuff[1024]; //固件搬运缓冲大小
  uint32_t W25Q128_BlockNum;  //固件在W25Q128中块号
  uint16_t XmodemTimeout;
  uint16_t XmodemNum;
  uint16_t XmodemCRC;
}UpDataA_CB;


extern OTA_InfoCB OTA_Info;
extern UpDataA_CB UpDataA;
extern uint32_t BootLoderStatusFlag;
#define OTA_INFOCB_SIZE sizeof(OTA_InfoCB)
#endif

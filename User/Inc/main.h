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

#define OTA_SET_FLAG 0x66666666

typedef struct 
{
  //OTA控制成员
  uint32_t OTA_Flag;
}OTA_InfoCB;




extern OTA_InfoCB OTA_Info;
#define OTA_INFOCB_SIZE sizeof(OTA_InfoCB)
#endif

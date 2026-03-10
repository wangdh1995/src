#ifndef _H_N25Q256_H
#define _H_N25Q256_H

//#define SPI_FLASH_BASEADDR	0x50030000

#define K7_410T_IMAGE_SIZE 16*1024*1024
#define SECTOR_SIZE     (128*1024)
#define SUBSECTOR_SIZE		0x1000

typedef enum{
	COMMAND_4READ 			= 0x13,
	COMMAND_PROGRAM			= 0x02,
	COMMAND_4PROGRAM		= 0x12,
	COMMAND_SUBSECTOR_ERASE	= 0x20,
	COMMAND_4SUBSECTOR_ERASE= 0x21,
	COMMAND_WRITE_ENABLE	= 0x06,
	COMMAND_WRITE_DISABLE	= 0x04,
	COMMAND_READ_STATUS		= 0x05,
	COMMAND_WRITE_STATUS	= 0x01,
	COMMAND_READ_FLAG		= 0x70,
	COMMAND_CLEAR_FLAG		= 0x50,
	COMMAND_READID			= 0x9E,
	COMMAND_4BYTE_MODE		= 0xB7,
	COMMAND_32BIT_ADDRESSING_MODE		= 0x16,
}FLASH_COMMAND;

typedef enum{
	FLASH_SUCCESS 			= 0,		/*FLASH²Ù×÷³É¹¦*/
	FLASH_FAIL				= -1,		/*FLASH²Ù×÷Ê§°Ü*/
	FLASH_SPI_ERR			= -2,		/*SPI¶ÁÐ´Ê§°Ü*/
	FLASH_PARAMETER_ERR		= -3,		/*²ÎÊý´íÎóÊ§°Ü*/
	FLASH_MALLOC_ERR		= -4,		/*¿Õ¼ä·ÖÅäÊ§°Ü*/
	FLASH_ERASE_ERR			= -5,		/*²Á³ýÊ§°Ü*/
	FLASH_PROGRAM_ERR		= -6,		/*ÉÕÐ´Ê§°Ü*/
}FLASH_RESPONSE_STATUS;

/*------------------------------------------------*/
extern FLASH_RESPONSE_STATUS FlashRead(unsigned int Addr,unsigned char* pData,unsigned int Length);
extern FLASH_RESPONSE_STATUS FlashShow(unsigned int Addr,unsigned int Length);
extern FLASH_RESPONSE_STATUS FlashErase(unsigned int Addr,unsigned int Length);
extern FLASH_RESPONSE_STATUS FlashProgram(unsigned int Addr,unsigned char *pData,unsigned int Length);
STATUS flashImageProgram(int chip, int version, char* pbuf, int size);
STATUS spiFlashImageProgram(int chip, int version, char* pbuf, int size);

extern void FlashInit(int chip);
void UpFPGA(void);
#endif

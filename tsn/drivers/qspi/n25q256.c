/*
 * create by ldy
 *
 * */

#include <stdlib.h>
#include <string.h>
#include "stdio.h"

#include "n25q256.h"
#include "spi.h"


UINT32 flash_base = 0xFFFFFFFF;

/*
 * 函数功能：设置flash QSPI控制器基址
 * 输入：基址地址
 * 输出：五无
 * */

void FlashBarSet(unsigned int addr)
{
	flash_base = addr;
}

/*
 * 函数功能：初始化SPI配置
 * 输入：无
 * 输出：无
 * */
void FlashInit( int chip)
{
	printk("FlashInit enter\n");
    if(0xFFFFFFFF == flash_base)
    {
    	printk("FlashBarSet shall be called before\n");
    	return;
    }
	spi_init(flash_base,0,0,0);;
	printk("FlashInit ok\n");
	FlashReset();
	printk("FlashReset ok\n");
	//设置addressing 32bit  weiyuhang 20250430
	if(FLASH_SUCCESS != addressingMode32())
	{
		printk("addressingMode32 Err\n");
	}
	printk("addressingMode32 ok\n");

	if(FLASH_SUCCESS != CmdSet4ByteMode())
	{
		printk("CmdSet4ByteMode Err\n");
	}
	printk("CmdSet4ByteMode ok\n");


	return ;
}

void FlashReset()
{
	unsigned char sendData[SPI_FIFO_DEPTH] = {0};
	spi_cs_select(flash_base,0);
//	spi_disable_send(flash_base);
//	spi_clear_fifo(flash_base);
	sendData[0] = 0x66;
	if(SPI_FAIL ==spiWrite(flash_base,sendData,1))
	{
		printf("spi_op:spiWrite 0x66 failed.\r\n");
		return ;
	}

	spi_cs_select(flash_base,1);
	spi_delay(5);
	spi_cs_select(flash_base,0);
	sendData[0] = 0x99;
	if(SPI_FAIL ==spiWrite(flash_base,sendData,1))
	{
		printf("spi_op:spiWrite 0x99 failed.\r\n");
		return ;
	}
}

/*
 * 函数功能：读FLASH ID
 * 输入：无
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * 备注：切换成功后，需重新上电才能生效
 * */
FLASH_RESPONSE_STATUS FlashReadId(void)
{
	unsigned char sendData[18]={0};
	unsigned char recvData[18]={0};
	int i=0,sendLength=0;

	sendData[0] = COMMAND_READID;
	sendLength++;

	if(spi_op(flash_base,0,sendData,recvData,18) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}

	printf("FLASH ID is (0x)",recvData[i]);
	for(i=sendLength;i<18;i++)
	{
		printf("%x ",recvData[i]);
	}
	printf("\r\n");

	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH写使能指令
 * 输入：无
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
static FLASH_RESPONSE_STATUS CmdWriteEnable(void)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=1;

	sendData[0] = COMMAND_WRITE_ENABLE;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}

	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH写去使能指令
 * 输入：无
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
static FLASH_RESPONSE_STATUS CmdWriteDisable(void)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=1;

	sendData[0] = COMMAND_WRITE_DISABLE;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}

	return FLASH_SUCCESS;
}

FLASH_RESPONSE_STATUS CmdSet4ByteMode(void)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=1;

	sendData[0] = COMMAND_4BYTE_MODE;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}

	return FLASH_SUCCESS;
}

FLASH_RESPONSE_STATUS addressingMode32(void)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=2;

	sendData[0] = COMMAND_32BIT_ADDRESSING_MODE;
	sendData[1] =0x1<<7;
	if(spi_op_noack(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}
//	sendData[0] = COMMAND_32BIT_ADDRESSING_MODE+1; //ram
//	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
//	{
//		return FLASH_SPI_ERR;
//	}
	return FLASH_SUCCESS;
}


/*
 * 函数功能：FLASH读状态寄存器指令
 * 输入：
 * 	data:存放状态寄存器值的地址
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
static FLASH_RESPONSE_STATUS CmdReadStatus(unsigned char *data)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=2;

	sendData[0] = COMMAND_READ_STATUS;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}
	*data = recvData[1];

	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH读FLAG寄存器
 * 输入：
 * 	data:存放FLAG寄存器值的地址
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
static FLASH_RESPONSE_STATUS CmdReadFlag(unsigned char *data)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=2;

	sendData[0] = COMMAND_READ_FLAG;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}
	*data = recvData[1];

	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH清除FLAG寄存器
 * 输入：无
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
static FLASH_RESPONSE_STATUS CmdClearFlag(void)
{
	unsigned char sendData[2]={0};
	unsigned char recvData[2]={0};
	int sendLength=1;

	sendData[0] = COMMAND_CLEAR_FLAG;

	if(spi_op(flash_base,0,sendData,recvData,sendLength) != SPI_SUCCESS)
	{
		return FLASH_SPI_ERR;
	}

	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH读函数
 * 输入：
 * 	Addr:要读取的FLASH地址
 * 	pData：存放读取数据的地址
 * 	Length：要读取的长度
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
FLASH_RESPONSE_STATUS FlashRead(unsigned int Addr,unsigned char* pData,unsigned int Length)
{
	unsigned char sendData[SPI_FIFO_DEPTH] = {0};
	unsigned char recvData[SPI_FIFO_DEPTH] = {0};
	unsigned int readLength=0,lastLength=Length;
	unsigned int readAddr=0;

	if(pData==NULL)
	{
		return FLASH_PARAMETER_ERR;
	}

	while(lastLength)
	{
		memset(sendData,0,SPI_FIFO_DEPTH);
		memset(recvData,0,SPI_FIFO_DEPTH);
		/*SPI读写FIFO深度减去5个字节的指令段*/
		readLength = (lastLength>=(SPI_FIFO_DEPTH-5) ? (SPI_FIFO_DEPTH-5):lastLength);
		readAddr = Addr+Length-lastLength;
		/*填充命令及地址*/
#if 1
		sendData[0] = COMMAND_4READ;
		sendData[1] = (readAddr>>24)&0xff; // TODO ??
		sendData[2] = (readAddr>>16)&0xff;
		sendData[3] = (readAddr>>8)&0xff;
		sendData[4] = (readAddr)&0xff;
#endif

#if 0
		sendData[0] = 3;
//		sendData[1] = (readAddr>>24)&0xff; // TODO ??
		sendData[1] = (readAddr>>16)&0xff;
		sendData[2] = (readAddr>>8)&0xff;
		sendData[3] = (readAddr)&0xff;
#endif
#if 0
		sendData[0] = 0xc;
		sendData[1] = (readAddr>>24)&0xff; // TODO ??
		sendData[2] = (readAddr>>16)&0xff;
		sendData[3] = (readAddr>>8)&0xff;
		sendData[4] = (readAddr)&0xff;
#endif

		if(spi_op(flash_base,0,sendData,recvData,readLength+5) != SPI_SUCCESS)
		{
			return FLASH_SPI_ERR;
		}

		memcpy(&pData[Length-lastLength],&recvData[5],readLength);
		lastLength -= readLength;
	}

	return FLASH_SUCCESS;
}

/*
 * 函数功能：读取并串口打印FLASH的值
 * 输入：
 * 	Addr:要打印的FLASH地址
 * 	Length：要打印的长度
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
/*__attribute__((unused)) */FLASH_RESPONSE_STATUS FlashShow(unsigned int Addr,unsigned int Length)
{
	unsigned char *Data = malloc(Length);
	int i=0;

	if(Data == NULL)
	{
		return FLASH_MALLOC_ERR;
	}

	memset(Data,0,Length);
	if(FlashRead(Addr,Data,Length) != FLASH_SUCCESS)
	{
		free(Data);
		return FLASH_FAIL;
	}

	for(i=0;i<Length;i++)
	{
		if(i%16 == 0)
		{
			printf("0x%08x:",(Addr+i));
		}
		printf("%02x ",Data[i]);
		if(i%16 == 15)
		{
			printf("\r\n");
		}
	}
	printf("\r\n");

	free(Data);
	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH擦除函数
 * 输入：
 * 	Addr:要擦除的FLASH地址
 * 	Length：要擦除的长度
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
FLASH_RESPONSE_STATUS FlashErase(unsigned int Addr,unsigned int Length)
{
	unsigned char sendData[SPI_FIFO_DEPTH] = {0};
	unsigned char recvData[SPI_FIFO_DEPTH] = {0};
	unsigned char status=0,flag=0;
	unsigned int sectorNum = 0,eraseAddr=0;
	int i=0,outTime=100;

	sectorNum = ((Length%SUBSECTOR_SIZE)?(Length/SUBSECTOR_SIZE+1):(Length/SUBSECTOR_SIZE));

	for(i=0;i<sectorNum;i++)
	{
		printf("erase process %03d %% \r",(i+1)*100/sectorNum);
	    outTime=1000;
		/*写使能*/
		if(CmdWriteEnable()!=FLASH_SUCCESS)
		{
			return FLASH_FAIL;
		}
		/*填充命令及地址*/
		eraseAddr = Addr + i*SUBSECTOR_SIZE;
		sendData[0] = COMMAND_4SUBSECTOR_ERASE;
		sendData[1] = (eraseAddr>>24)&0xff;
		sendData[2] = (eraseAddr>>16)&0xff;
		sendData[3] = (eraseAddr>>8)&0xff;
		sendData[4] = (eraseAddr)&0xff;
		//printf("eraseAddr %x\n",eraseAddr);
		/*发送指令*/
		if(spi_op(flash_base,0,sendData,recvData,5) != SPI_SUCCESS)
		{
			return FLASH_SPI_ERR;
		}
		/*轮询擦除状态*/
		while(outTime--)
		{
			CmdReadStatus(&status);
			//CmdReadFlag(&flag);
			if(/*flag&0x20 || */outTime==0)
			{
				printf("FlashErase err,Addr = 0x%x,flag = 0x%x ,outtime= %d \r\n",eraseAddr,flag,outTime);
				return FLASH_ERASE_ERR;
			}
			if((status&0x1) == 0)
			{
				break;
			}
//			usleep(50);
		}

		//printf("FlashErase step %d success!\r\n",i);
	}

	//printf("FlashErase success!\r\n");
	return FLASH_SUCCESS;
}

/*
 * 函数功能：FLASH烧写函数
 * 输入：
 * 	Addr:要烧写的FLASH地址
 * 	pData：要烧写数据的首地址
 * 	Length：要烧写的长度
 * 输出：无
 * 返回值：详见枚举量定义FLASH_RESPONSE_STATUS
 * */
FLASH_RESPONSE_STATUS FlashProgram(unsigned int Addr,unsigned char *pData,unsigned int Length)
{
	unsigned char sendData[SPI_FIFO_DEPTH] = {0};
	unsigned char recvData[SPI_FIFO_DEPTH] = {0};
	unsigned char status=0,flag=0;
	FLASH_RESPONSE_STATUS response=0;
	unsigned int programAddr=0,programLength=0,lastLength=Length;
	int i=0,outTime=100;
#ifdef SPI_TIME_COUNTER
	clock_t start, end;
#endif

	if(pData==NULL)
	{
		return FLASH_PARAMETER_ERR;
	}

	while(lastLength)
	{
#ifdef SPI_TIME_COUNTER
	    start = clock();
#endif
		if((Length - lastLength) % (1024*64)  == 0 )
		{
		    printf("program process %d%%  lastLength %d \r",100 - (lastLength)*100/Length,lastLength);
		}

	    outTime =1000;
		/*写使能*/
		if(CmdWriteEnable()!=FLASH_SUCCESS)
		{
			return FLASH_FAIL;
		}
		//考虑256对齐，最大就按照128来烧写，避免对齐问题
		programLength = ((lastLength>=(SPI_FIFO_DEPTH/2)) ? (SPI_FIFO_DEPTH/2):lastLength);
		programAddr = Addr+Length-lastLength;
		/*填充命令及地址*/
		sendData[0] = COMMAND_4PROGRAM;
		sendData[1] = (programAddr>>24)&0xff;
		sendData[2] = (programAddr>>16)&0xff;
		sendData[3] = (programAddr>>8)&0xff;
		sendData[4] = (programAddr)&0xff;
		memcpy(&sendData[5],&pData[Length-lastLength],programLength);
		/*FLASH页大小为256字节，SPI的FIFO为256字节，所以采用128对齐*/
		if(spi_op(flash_base,0,sendData,recvData,programLength+5) != SPI_SUCCESS)
		{
			return FLASH_SPI_ERR;
		}
		/*轮询烧写状态*/
		while(outTime--)
		{
			CmdReadStatus(&status);
			//CmdReadFlag(&flag);
			if(/*flag&0x10 || */outTime==0)
			{
				printf("FlashProgram err,Addr = 0x%x!\r\n",programAddr);
				return FLASH_PROGRAM_ERR;
			}
			if((status&0x1) == 0)
			{
				break;
			}
//			usleep(50);
		}
		lastLength-=programLength;
#ifdef SPI_TIME_COUNTER
		end = clock();
		printf("per FlashProgram time= %f us\n", (float)(end - start) / CLOCKS_PER_SEC *1000*1000);
#endif
	}
	//printf("FlashProgram success!\r\n");
	return FLASH_SUCCESS;
}


#if 0
/*
 * 函数功能：测试用函数
 * 输入：无
 * 输出：无
 * 返回值：无
 * */
void FlashTest(void)
{

	int i;
	unsigned int Addr=0xf80000;
	unsigned int Length=0x7f000;
	unsigned char data[0x7f000]={0};
	memset(data,0x23,Length);

	/*for(i=0;i<Length;i++)
	{
		data[i] = 0x12;
	}*/

	FlashShow(Addr,256);
	if(FlashErase(Addr,Length)!=FLASH_SUCCESS)
	{
		printf("FlashErase err!\r\n");
		return ;
	}

	FlashShow(Addr,256);
	clock_t start, end;
	start = clock();
	FlashProgram(Addr,data,Length);
	end = clock();
	printf(" FlashProgram time= %f s\n", (float)(end - start) / CLOCKS_PER_SEC);
	FlashShow(Addr,256);
	FlashErase(Addr,Length);
}


STATUS flashImageProgram(int chip , char* fileName)
{
    FILE* imageFile = NULL;
    STATUS status=OK;
    unsigned char* buf = NULL;
    int totalEraseSectors = 0;
    int i;

    FlashInit(chip);

    imageFile = fopen(fileName,"rb");
    if (imageFile == NULL)
    {
        logMsg("image file open error!\n",1,2,3,4,5,6);
        return ERROR;
    }

    buf = (unsigned char*)API_CacheDmaMalloc(K7_410T_IMAGE_SIZE);
    if (buf == NULL)
    {
        logMsg("image buffer malloc error!\n",1,2,3,4,5,6);
        return ERROR;
    }
    memset(buf,0xff,K7_410T_IMAGE_SIZE);

    fread(buf, sizeof(unsigned char), K7_410T_IMAGE_SIZE, imageFile);
    // convert bits swaped BIN format(refer to Xilinx) to flash data
#ifndef LITTLE_ENDIAN_CPU
    for (i=0;i<K7_410T_IMAGE_SIZE;i++)
    {
        tempData = *((UINT8*)buf + (i*2));
        *((UINT8*)buf + (i*2)) = *((UINT8*)buf + (i*2) + 1);
        *((UINT8*)buf + (i*2) + 1) = tempData;
    }
#endif
    // erase image sectors
    if ((K7_410T_IMAGE_SIZE % SECTOR_SIZE) == 0)
    {
        totalEraseSectors = K7_410T_IMAGE_SIZE/SECTOR_SIZE;
    }
    else
    {
        totalEraseSectors = (K7_410T_IMAGE_SIZE/SECTOR_SIZE) + 1;
    }

    for(i=0;i<totalEraseSectors;i++)
    {
        status = FlashErase((i*SECTOR_SIZE),SECTOR_SIZE);
        if (status != FLASH_SUCCESS)
        {
            logMsg("flash sector %x erase error!\n",(i*SECTOR_SIZE),2,3,4,5,6);
            return status;
        }
        logMsg("flash sector %d/%d erase completed!\n",i+1,totalEraseSectors,3,4,5,6);

        status = FlashProgram((i*SECTOR_SIZE),(buf + (i*SECTOR_SIZE)),SECTOR_SIZE);
        if (status != FLASH_SUCCESS)
        {
            logMsg("flash sector %x program error!\n",(i*SECTOR_SIZE),2,3,4,5,6);
            return status;
        }
        logMsg("flash sector %d/%d program & verify completed!\n",i+1,totalEraseSectors,3,4,5,6);
    }


    fclose(imageFile);
    API_CacheDmaFree(buf);
    return status;
}


void UpFPGA(void)
{
    system("mount -t nfs 192.168.0.87:/ /mnt/nfs");
    sleep(1);
    vcmApiScanDevs();
    vcmDrvSetFlashDelay(1,128);
    flashImageProgram(1,"/mnt/nfs/fpga.bin");
    system("umount /mnt/nfs");
    sleep(1);
}
#endif


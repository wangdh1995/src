/*spi.h -AXI Quad SPI V3.2  logicCORE IP Product Guide.
 *       support routines for xilinx spi  operation routine, */

/*
 * Copyright (c) 2016 CARERI, Inc.
 *
 * The right to copy, distribute, modify, or otherwise make use
 * of this software may be licensed only pursuant to the terms
 * of an applicable CARERI license agreement.
 */

/*
modification history
--------------------
2020.05.19,qhq  Created,support logic ip ersion:AXI Quad SPI V3.2.

*/
#include "time.h"

#define DELAY_COUNTER     (500000)

#ifndef __INCspi
#define __INCspi

/*--------------------------micro function---------------------------------------*/
#define XSpi_In32(Addr)  (*(volatile unsigned int *)(Addr))
#define XSpi_Out32(Addr, Value) (*(volatile unsigned int *)((Addr)) = (Value))

/*--------------------------return value-----------------------------------------*/
#define SPI_SUCCESS 		(0)
#define SPI_FAIL    		(-1)
#define CHN_WRONG  			(-4)
#define FIFO_NOT_EMPTY 		(0)
#define FIFO_EMPTY 			(-100)

/*--------------------------register place-----------------------------------------*/
#define SPI_DGIER			0x1c /*spi device global interrupt enable register, R/W*/
#define SPI_IPISR			0x20 /*spi IP interrupt status register, R/TOW*/
#define SPI_IPIER			0x28 /*spi IP interrupt enable register, R/W*/
#define SPI_SRR				0x40 /*spi software reset register, write only*/
#define SPI_CR				0x60 /*spi control register, R/W*/
#define SPI_SR				0x64 /*spi status register, read only*/
#define SPI_DTR				0x68 /*spi data transmit register, write only*/
#define SPI_DRR				0x6c /*spi data receive register, read only*/
#define SPI_SSR				0x70 /*spi slave select register, R/W*/
#define SPI_TFOR			0x74 /*spi transmit FIFO occupancy register, read only*/
#define SPI_RFOR			0x78 /*spi receive FIFO occupancy register, read only*/

/*--------------------------struct definiton----------------------------------------*/
typedef struct{
	unsigned int loop:1;
	unsigned int spe:1;
	unsigned int master:1;
	unsigned int cpol:1;
	unsigned int cpha:1;
	unsigned int tx_fifo_rst:1;
	unsigned int rx_fifo_rst:1;
	unsigned int mssae:1;
	unsigned int mti:1;
	unsigned int lsb:1;
}SPICR_TYPE;

typedef union{
	SPICR_TYPE spicr;
	unsigned int data32;
}U_SPICR_TYPE;

/*--------------------------function definiton----------------------------------------*/
int spi_init(unsigned int spiAddr,unsigned char csauto,unsigned char clk_pola,unsigned char clk_pha);
void spi_enable_send(unsigned int spiAddr);
void spi_disable_send(unsigned int spiAddr);
int spiWrite(unsigned int spiAddr,unsigned char *wt_addr,unsigned short len);
void spi_clear_fifo(unsigned int spiAddr);
int spiRead(unsigned int spiAddr,unsigned char *rd_addr);
int spi_judge_send_finish(unsigned int spiAddr);
void spi_cs_select(unsigned int spiAddr,unsigned int cs_bit);
void spi_cs_cancel(unsigned int spiAddr);
void spi_delay(unsigned int t);

extern int spi_op(unsigned int spiAddr,unsigned int cs,unsigned char*sdaddr,unsigned char*rvaddr,unsigned int sd_len);
/*--------------------------usr modify place-----------------------------------------*/
#define SPI_FIFO_DEPTH		256      /*the depth of FIFO 256*/
#define SPI_CLK_FRQ			1000000 /*1M*/
#undef SPI_DEBUG  //undef
#undef SPI_TIME_COUNTER
//#include "xil_printf.h"

#endif










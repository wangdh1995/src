/*spi.c - support routines for xilinx spi operation routine */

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
#include "spi.h"
#include <rtl/time.h>
#include <rtl/timetypes.h>
#include"stdio.h"
#pragma GCC optimize("00")

/*********************************************************
 * this routine is to init spi ip.
 *
 * @param:    spiAddr: spi ctrl base addr.
 *            csauto:0:auto cs,1:manu cs
 * 			  clk_pola:0:SCK idles low,1:SCK idles high
 * 			  clk_pha: 0:data is valid on the first SCK edge,1:data is valid on the second SCK edge.
 *
 * @return:    -1:fail,0:success
 *
 * @Modify history:20201214,create by qhq
 *                 20201222,by qhq
 *                          if clk_pola=0,clk_pha=0,the auto cs is corret,but if clk_pola=1,clk_pha=1,auto cs is wrong in shiboqi.cs is later than data/clock.
 *                          but in fact ,not effct.
 *********************************************************/
int spi_init(unsigned int spiAddr,unsigned char csauto,unsigned char clk_pola,unsigned char clk_pha)
{	
	U_SPICR_TYPE u_spicr;

	/*------------reset spi ip---------------------*/
	XSpi_Out32((spiAddr + SPI_SRR),0x0000000A);
	printk("reset spi ip\n");
	spi_delay(5); // TODO
	printk("spi_delay(5)\n");
	/*------------set contrl register---------------*/
	u_spicr.data32=0x1e6;
	if(csauto==0)
	{
		u_spicr.spicr.mssae=0;
	}
	else if(csauto==1)
	{
		u_spicr.spicr.mssae=1;
	}
	else
	{
		printk("spi_init:para2 csauto error:should 0 or 1.\r\n");
		return SPI_FAIL;
	}

	if(clk_pola==0)
	{
		u_spicr.spicr.cpol=0;
	}
	else if(clk_pola==1)
	{
		u_spicr.spicr.cpol=1;
	}
	else
	{
		printk("spi_init:para3 clk_pola error:should 0 or 1.\r\n");
		return SPI_FAIL;
	}

	if(clk_pha==0)
	{
		u_spicr.spicr.cpha=0;
	}
	else if(clk_pha==1)
	{
		u_spicr.spicr.cpha=1;
	}
	else
	{
		printk("spi_init:para4 clk_pha error:should 0 or 1.\r\n");
		return SPI_FAIL;
	}
	printk("u_spicr.data32 0x%08x\n",u_spicr.data32);
	XSpi_Out32((spiAddr + SPI_CR),u_spicr.data32);

	/*------------set auto cs---------------
	 * note:
	 * 20201214,by qhq:
	 * if only 1 slave spi device,set 0.
	 * if 2 or more spi device,use spi_cs_select to select right device.*/
	XSpi_Out32((spiAddr + SPI_SSR),0xfffffffe);

	return SPI_SUCCESS;
}

/*********************************************************
 * this routine is cs select.
 *
 * @param:    spiAddr: spi ctrl base addr.
 * 			  cs_bit: which slave device to cs.
 *
 * @return:   none
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
void spi_cs_select(unsigned int spiAddr,unsigned int cs_bit)
{
	unsigned int cs_select=~(1<<cs_bit);
	XSpi_Out32((spiAddr + SPI_SSR),cs_select);
	spi_delay(5);

}
/*********************************************************
 * this routine is cancel cs select.
 *
 * @param:    spiAddr: spi ctrl base addr.
 *
 * @return:   none
 *
 * @Modify history:20201222,create by qhq
 *********************************************************/
void spi_cs_cancel(unsigned int spiAddr)
{
	unsigned int cs_select=0xffffffff;
	XSpi_Out32((spiAddr + SPI_SSR),cs_select);

}

/*********************************************************
 * this routine is enable spi send.
 *
 * @param:    spiAddr: spi ctrl base addr.
 *
 * @return:   none
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
void spi_enable_send(unsigned int spiAddr)
{
	unsigned int status = 0;
	status = XSpi_In32(spiAddr + SPI_CR);
	//printf("enable_send0 %x\n",status);
	XSpi_Out32((spiAddr + SPI_CR),( status & (~(0x1<<8))));
	//printf("enable_send1 %x\n",XSpi_In32(spiAddr + SPI_CR));
	spi_delay(5);
}

/*********************************************************
 * this routine is disable spi send.
 *
 * @param:    spiAddr: spi ctrl base addr.
 *
 * @return:   none
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
void spi_disable_send(unsigned int spiAddr)
{
	unsigned int status = 0;
	status = XSpi_In32(spiAddr + SPI_CR);
	XSpi_Out32((spiAddr + SPI_CR),( status | (0x1<<8)));
	spi_delay(5);
	//printf("%x spi_disable_send %x\n",spiAddr + SPI_CR,XSpi_In32(spiAddr + SPI_CR));
}

/*********************************************************
 * this routine is throw data to tx fifo.
 *
 * @param:    spiAddr: spi ctrl base addr
 * 			     addr: write data addr
 * 			      len: write length
 *
 * @return:   -1:fail,0:success
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
int spiWrite(unsigned int spiAddr,unsigned char *wt_addr,unsigned short len)
{
	unsigned short  i = 0;	
    if(len <= 0 ||(len > (SPI_FIFO_DEPTH)))
    {
    	printf("spiWrite: len error.len is 0x%x.\r\n",len);
    	return SPI_FAIL;
    }
	for(i = 0 ; i < len; i++)
	{
#ifdef SPI_DEBUG
		printf("spiWrite:len=%d,  *addr= 0x%x.\r\n",i,*wt_addr);
#endif
		XSpi_Out32((spiAddr + SPI_DTR),*(wt_addr+i)); // TODO ??? *(wt_addr++) why not *(wt_addr+i)??
	}
	return SPI_SUCCESS;
}

/*********************************************************
 * this routine is to reset tx/rx fifo,this will clear tx/rx fifo.
 *
 * @param:    spiAddr: spi ctrl base addr
 *
 * @return:   none
 *
 * @Modify history:20201214,create by qhq
 *                 20201212,by qhq:
 *                 need to judge whether tx/rx reset is ok.
 *                 the best way is to judge whether rst is ok, but now not find.now by delay.
 *                 if no delay,may result to lost rx data.
 *********************************************************/
void spi_clear_fifo(unsigned int spiAddr)
{
	unsigned int wrtdata = 0;
	wrtdata = XSpi_In32(spiAddr + SPI_CR);
	XSpi_Out32((spiAddr + SPI_CR),( wrtdata| 0x00000060));
	/*------------must need delay time---------------------*/
	spi_delay(5);
	//printf("%x spi_clear_fifo %x\n",spiAddr + SPI_CR,XSpi_In32(spiAddr + SPI_CR));
}

/*********************************************************
 * this routine is read data to rx fifo.
 *
 * @param:    spiAddr: spi ctrl base addr
 * 			  rd_addr: read data addr
 *
 * @return:   len:rx data number.
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
int spiRead(unsigned int spiAddr,unsigned char *rd_addr)
{
	unsigned int len = 0;
	unsigned int status = 0;
	unsigned int monitor = 0;
	do{
		/*------------read data---------------------*/
        status = XSpi_In32(spiAddr + SPI_SR);

		if((status & 0x1) == 0)/*rx fifo is data when bit0 =0*/
		{
			*rd_addr = XSpi_In32(spiAddr + SPI_DRR);
#if 0
			 printf("spiRead: receive SPI_DRR = 0x%x.\r\n",*rd_addr);
#endif
			 rd_addr++;
			 len++;
			 spi_delay(10);
		}
		/*------------over time,return---------------------*/
	    if(monitor > (SPI_FIFO_DEPTH))
	    {
	    	 printf("spiRead: no data.\r\n");
	    	 return SPI_FAIL;
	    }else{
			monitor++;
	    }
	}while((status & 0x1) == 0);

	return len;
}

/*********************************************************
 * this routine is to judge send have finished.
 *
 * @param:    spiAddr: spi ctrl base addr
 *
 * @return:   -1:fail,0:success.
 *
 * @Modify history:20201214,create by qhq
 *                 20201214,by qhq,
 *                 spi_delay:at least 1us*10 bytes.
 *********************************************************/
int spi_judge_send_finish(unsigned int spiAddr)
{
	unsigned int status = 0;
	unsigned int monitor = 0;
	//int i;
	do{
		spi_delay(2);//spi_delay((1000000/SPI_CLK_FRQ+1)*10)
		status = XSpi_In32(spiAddr + SPI_SR);
		/*------------over time,return--------------*/
	    if(monitor > (1000))
	    {
	    	 printf("spi_judge_send_finish  SPI_FAIL.\r\n");
	    	 return SPI_FAIL;
	    }else{
			monitor++;
	    }
	}while((status & 0x4) == 0);/*waiting for tx FIFO empty,then bit2 = 1*/
	return SPI_SUCCESS;
}

int spi_op_noack(unsigned int spiAddr,unsigned int cs,unsigned char*sdaddr,unsigned char*rvaddr,unsigned int sd_len)
{
#ifdef SPI_TIME_COUNTER
    clock_t start, end;
    start = clock();
#endif
	unsigned int len;
	spi_cs_select(spiAddr,cs);
	spi_disable_send(spiAddr);//
	spi_clear_fifo(spiAddr);
	if(SPI_FAIL ==spiWrite(spiAddr,sdaddr,sd_len))
	{
		printf("spi_op:spiWrite failed.\r\n");
		return SPI_FAIL;
	}
	spi_enable_send(spiAddr);
	spi_delay(1000);
//	ACoreOs_task_wake_after(1);
	if(SPI_FAIL ==spi_judge_send_finish(spiAddr))
	{
		printf("spi_op:spi_judge_send_finish failed.\r\n");
		return SPI_FAIL;
	}
	len = spiRead(spiAddr,rvaddr);
	spi_cs_cancel(spiAddr);
#ifdef SPI_TIME_COUNTER
	end = clock();
    printf("per spi_op time= %f us\n", (float)(end - start) / CLOCKS_PER_SEC *1000*1000);
#endif

	return SPI_SUCCESS;

}

int spi_op(unsigned int spiAddr,unsigned int cs,unsigned char*sdaddr,unsigned char*rvaddr,unsigned int sd_len)
{
#ifdef SPI_TIME_COUNTER
    clock_t start, end;
    start = clock();
#endif
	unsigned int len;
	spi_cs_select(spiAddr,cs);
	spi_disable_send(spiAddr);//
	spi_clear_fifo(spiAddr);
	if(SPI_FAIL ==spiWrite(spiAddr,sdaddr,sd_len))
	{
		printf("spi_op:spiWrite failed.\r\n");
		return SPI_FAIL;
	}
	spi_enable_send(spiAddr);
	spi_delay(1);
//	ACoreOs_task_wake_after(1);
	if(SPI_FAIL ==spi_judge_send_finish(spiAddr))
	{
		printf("spi_op:spi_judge_send_finish failed.\r\n");
		return SPI_FAIL;
	}
	len = spiRead(spiAddr,rvaddr);
	spi_cs_cancel(spiAddr);
#ifdef SPI_TIME_COUNTER
	end = clock();
    printf("per spi_op time= %f us\n", (float)(end - start) / CLOCKS_PER_SEC *1000*1000);
#endif

    if(len!=sd_len)
	{
		printf("spi_op:receive data fail,wt_len=0x%x,rd_len=0x%x.\r\n",sd_len,len);
		return SPI_FAIL;
	}else
	{
		return SPI_SUCCESS;
	}
}

/*--------------------------usr modify place-----------------------------------------*/
//#include "sleep.h"
/*********************************************************
 * this routine is tongyong delay.
 *
 * @param:    t: time t us.
 *
 * @return:   none.
 *
 * @Modify history:20201214,create by qhq
 *********************************************************/
void spi_delay(unsigned int t)
{
	//t = 5*t;
//    usleep(t);
//	struct timespec ts;
//	ts.tv_sec = 0;
//	ts.tv_nsec = t*1000;
//	nanosleep(&ts,NULL);
    //taskDelay(t);
	int i =0;
	for(i = 0 ;i < 400*(t+1);i++)   //almost 100ns delay
	{
//		__asm__("nop");
		;
	}
}


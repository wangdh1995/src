/*
 * tsn_i2c.c
 *
 *  Created on: 2025��5��9��
 *      Author: wei_yuhang
 */
#include "tsn_i2c.h"

#define XIic_ReadReg(Addr,reg)  (*(volatile unsigned int *)(Addr+reg))
#define XIic_WriteReg(Addr,reg, Value) (*(volatile unsigned int *)((Addr+reg)) = (Value))





#define XST_SUCCESS 0
#define XST_FAILURE 1
int XIic_DynInit(uint32_t BaseAddress)
{
	uint32_t Status;

	/*
	 * Reset IIC Core.
	 */
	XIic_WriteReg(BaseAddress, XIIC_RESETR_OFFSET, XIIC_RESET_MASK);

	/*
	 * Set receive Fifo depth to maximum (zero based).
	 */
	XIic_WriteReg(BaseAddress,  XIIC_RFD_REG_OFFSET,
			IIC_RX_FIFO_DEPTH - 1);

	/*
	 * Reset Tx Fifo.
	 */
	XIic_WriteReg(BaseAddress,  XIIC_CR_REG_OFFSET,
			XIIC_CR_TX_FIFO_RESET_MASK);

	/*
	 * Enable IIC Device, remove Tx Fifo reset & disable general call.
	 */
	XIic_WriteReg(BaseAddress, XIIC_CR_REG_OFFSET,
			XIIC_CR_ENABLE_DEVICE_MASK);

	/*
	 * Read status register and verify IIC Device is in initial state. Only
	 * the Tx Fifo and Rx Fifo empty bits should be set.
	 */
	Status = XIic_ReadReg(BaseAddress,  XIIC_SR_REG_OFFSET);
	if(Status == (XIIC_SR_RX_FIFO_EMPTY_MASK |
		XIIC_SR_TX_FIFO_EMPTY_MASK)) {
		return XST_SUCCESS;
	}

	return XST_FAILURE;
}

uint32_t IsI2CBusy(uint32_t base_addr)
{
	uint32_t StatusReg;

	StatusReg = XIic_ReadReg(base_addr, XIIC_SR_REG_OFFSET);
	if (StatusReg & XIIC_SR_BUS_BUSY_MASK) {
		return true;
	} else {
		return false;
	}
}
#define XIic_ClearIisr(BaseAddress, InterruptMask)   XIic_WriteReg((BaseAddress),XIIC_IISR_OFFSET,XIic_ReadReg(BaseAddress,XIIC_IISR_OFFSET) & (InterruptMask))
//i2c ��ݶ�ȡ
//���������������ټ��ж�
int8_t i2c_read(uint32_t BaseAddress,uint8_t slave_addr,uint32_t reg_addr,uint8_t*pbuf,uint8_t length)
{
	uint32_t cnt=0;
	uint32_t val=0;
	uint32_t ctrl_write=0x00;  /*��ʼ��־��*/
	uint8_t recv_len=0;
	uint8_t i;

	while(true==IsI2CBusy(BaseAddress))
	{
		cnt++;
		if(cnt > 1000){
			printf("i2c read failed due to bus busy.\n");
			return -1;
		}
	}

	ctrl_write= ((slave_addr<<1)&0xFE) |0x100;/*д����0,  0x100  master start*/
	XIic_WriteReg(BaseAddress,  XIIC_DTR_REG_OFFSET, ctrl_write);  //д��ַ
	//дҪ���ļĴ���
	ctrl_write= (reg_addr&0xff);
	XIic_WriteReg(BaseAddress,  XIIC_DTR_REG_OFFSET, ctrl_write);
	cnt = 0;
	while(true!=IsI2CBusy(BaseAddress))
	{
		cnt++;
		if(cnt > 1000){
			printf("i2c read failed due to bus not busy.\n\r");
			return -1;
		}
	}
	//д֮ǰҪȫ������
	val=XIic_ReadReg(BaseAddress,XIIC_SR_REG_OFFSET);
	while(XIIC_SR_RX_FIFO_EMPTY_MASK!=(val&XIIC_SR_RX_FIFO_EMPTY_MASK))
	{
		cnt++;
		if(cnt > 1000)
		{
			printf("fifo is not empty.\n\r");
			return -1;
		}
		/*read RX FIFO till empty*/
		XIic_ReadReg(BaseAddress,  XIIC_DRR_REG_OFFSET);
		/*read again*/
		val=XIic_ReadReg(BaseAddress,XIIC_SR_REG_OFFSET);

	}

	//����ݿ�ʼ
	ctrl_write=(((slave_addr<<1)+1)&0xff) | 0x100 ;   /*��ʼ�����*/
	XIic_WriteReg(BaseAddress,  XIIC_DTR_REG_OFFSET, ctrl_write);


	XIic_WriteReg(BaseAddress, XIIC_DTR_REG_OFFSET, 0x200|length);

	val=XIic_ReadReg(BaseAddress,XIIC_SR_REG_OFFSET);
	cnt = 0;
	while((XIic_ReadReg(BaseAddress,XIIC_SR_REG_OFFSET)&XIIC_SR_TX_FIFO_EMPTY_MASK)==XIIC_SR_TX_FIFO_EMPTY_MASK)
	{
		cnt++;
		if(cnt >= 10000)
		{
			printf("i2c_read:no data,over time.\r\n");
			return -1;
		}
	}

	cnt = 0;
	val = XIic_ReadReg(BaseAddress,  XIIC_SR_REG_OFFSET);

	while((val&XIIC_SR_RX_FIFO_EMPTY_MASK) == XIIC_SR_RX_FIFO_EMPTY_MASK)
	{
		cnt++;
		if(cnt > 1000){
			return -1;
		}
		val = (XIic_ReadReg(BaseAddress,XIIC_SR_REG_OFFSET));
	}

	cnt = 0;
	for(i = 0;i < length; )
	{
		ctrl_write = XIic_ReadReg(BaseAddress,  XIIC_CR_REG_OFFSET);
		val = XIic_ReadReg(BaseAddress,  XIIC_SR_REG_OFFSET);
		if(XIIC_SR_RX_FIFO_EMPTY_MASK != (val&XIIC_SR_RX_FIFO_EMPTY_MASK))
		{
			cnt = 0;
			pbuf[i]=XIic_ReadReg(BaseAddress,  XIIC_DRR_REG_OFFSET);
			recv_len++;
			i++;
		}
		else
		{
			cnt++;
			if(cnt > 1000)
			{
				printf("i2c_read:no data,over time.\r\n");
				return -1;
			}
		}

	}

	return recv_len;
}

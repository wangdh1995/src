/*
 * tsn_opInfo.c
 *
 *  Created on: 2025��5��9��
 *      Author: wei_yuhang
 */
#include "tsn_opInfo.h"



uint32_t i2c_base = 0xFFFFFFFF;

/*
 * �����ܣ�����flash QSPI��������ַ
 * ���룺��ַ��ַ
 * ���������
 * */

void I2cBarSet(unsigned int addr)
{
	i2c_base = addr;
}


int32_t htg8515Read(uint32_t i2c_ctl_base,uint32_t slaveAddr,uint8_t reg,uint8_t *buff,uint8_t bufferlen,uint8_t len)
{

	uint8_t  data[2*48]= {0};
	int32_t  ret = 0;

	ret = i2c_read(i2c_ctl_base, slaveAddr, reg, data, len);/*��λ-100uv*/

    if(ret <=0 )
	{
    	return -1;
	}
    memcpy(buff,data,ret);
    //����Ҫ���Ǵ�С��ת�����ýӿڷǱ���
    return ret;
}

//Ҫ����ת����short���Ҵ�С��
int32_t opInfoGet(int8_t * opinfo ,int32_t bufferLen ,BOOL isTX)
{

	int32_t  ret = 0;
	uint8_t  data[2*48]= {0};
	int32_t  retLen = 0;
	uint_t len = OP8515_CHNUM*2;
	uint32_t regAddr = 0;
	if(isTX == 1)
	{
		regAddr = OP8515_TXREG;
	}
	else
	{
		regAddr = OP8515_RXREG;
	}
	ret = i2c_read(i2c_base+OP0_PCIE_BAR_OFFSET, OP_SLAVE_ADDR, regAddr, data, len);/*��λ-100uv*/
	if(ret < 0)
	{
		return -1;
	}
	if(ret > bufferLen)
	{
		return -1;
	}
	memcpy(opinfo, data,ret);
	retLen = retLen+ret;


	ret = i2c_read(i2c_base+OP1_PCIE_BAR_OFFSET, OP_SLAVE_ADDR, regAddr, data, len);/*��λ-100uv*/
	if(ret < 0)
	{
		return -1;
	}
	if(ret+retLen > (bufferLen))
	{
		return -1;
	}

	memcpy(opinfo+retLen, data,ret);
	retLen = retLen+ret;
	if(retLen != bufferLen)
	{
		return -1;
	}
	return 0;
}

int32_t volInfoGet(int16_t * vol ,int32_t bufferLen )
{

	int32_t  ret = 0;
	uint8_t  data[2*48]= {0};
	int32_t  retLen = 0;
	uint_t len = 2;
	uint32_t regAddr = 0;
	regAddr =OP8515_VOLREG;
	ret = i2c_read(i2c_base+OP0_PCIE_BAR_OFFSET, OP_SLAVE_ADDR, regAddr, data, len);/*��λ-100uv*/
	if(ret < 0)
	{
		return -1;
	}
	if(ret > bufferLen)
	{
		return -1;
	}
	memcpy(vol, data,ret);
	retLen = retLen+ret;
	if(retLen != bufferLen)
	{
		return -1;
	}
	return 0;
}

int32_t temInfoGet(int16_t * tem ,int32_t bufferLen )
{

	int32_t  ret = 0;
	uint8_t  data[2*48]= {0};
	int32_t  retLen = 0;
	uint_t len = 2;
	uint32_t regAddr = 0;
	regAddr =OP8515_TEMREG;
	ret = i2c_read(i2c_base+OP0_PCIE_BAR_OFFSET, OP_SLAVE_ADDR, regAddr,data, len);/*��λ-100uv*/
	if(ret < 0)
	{
		return -1;
	}
	if(ret > bufferLen)
	{
		return -1;
	}
	memcpy(tem, data,ret);
	retLen = retLen+ret;
	if(retLen != bufferLen)
	{
		return -1;
	}
	return 0;
}

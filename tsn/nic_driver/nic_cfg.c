/*
 * nic_cfg.c
 *
 *  Created on: 2024��10��17��
 *      Author: 13723
 */
#include "nic_cfg.h"
ES_CFG_TSN  gTsnSwCfg =
{
#if 0
	{"TSN SW 00",0,0,0,0xFFFFFFFF,0xFFFFFFFF,0,0,0xFFFFFFFF,0xFFFFFFFF},
	2,
	{
		{ {"A615"}, 0, -3, 3, 0, 10, 10, 4,0,  {{9,1,1},{6,1,2},{6,1,3},{6,1,4}} }, //salve 0 master 1 bkmaster 2
		{ {"A615"}, 0, -3, 3, 0, 10, 10, 4,0, {{6,1,1},{9,1,2},{6,1,3},{6,1,4}} }
	},
	4,
	{{0xA615EDBB9900,0,0},{0xA615EDBB9901,0,1},{0xA615EDBB9902,0,2},{0xA615EDBB9903,0,3}},
	4,
	{{0xA615AAAAAA00,0xFFFFFFFFFFFFFFFFLL},{0xA615AAAAAA01,0xFFFFFFFFFFFFFFFFLL},{0xA615AAAAAA02,0xFFFFFFFFFFFFFFFFLL},{0xA615AAAAAA03,0xFFFFFFFFFFFFFFFFLL}},
	4,
	{
		{
			{0,1,2,60,0,10000000,0,{{0xFF,5000000,0},{0x3f,5000000,0},{0x4,300000,1},{0x8,300000,1},{0x10,100000,1},{0x20,200000,1},{0x40,300000,1},{0x80,300000,1}}},
			{{0,0,1,200000,1528,0,0,0,0,0},{1,0,1,200000,1528,0,0,0,0,0},{2,0,1,200000,1528,0,0,0,0,0},{3,0,1,200000,1528,0,0,0,0,0},{4,0,1,100000,1528,0,0,0,0,0},{5,0,1,200000,1528,0,0,0,0,0},{6,0,1,500000,1528,0,0,0,0,0},{7,0,1,8000000,1528,0,0,0,0,0}}
		},
		{
			{1,1,2,60,0,10000,0,{{0xFF,5000,0},{0x0,5000,0},{0x4,300000,1},{0x8,300000,1},{0x10,100000,1},{0x20,200000,1},{0x40,300000,1},{0x80,300000,1}}},
			{{0,0,1,200000,1528,0,0,0,0,0},{1,0,1,200000,1528,0,0,0,0,0},{2,0,1,200000,1528,0,0,0,0,0},{3,0,1,200000,1528,0,0,0,0,0},{4,0,1,100000,1528,0,0,0,0,0},{5,0,1,200000,1528,0,0,0,0,0},{6,0,1,500000,1528,0,0,0,0,0},{7,0,1,8000000,1528,0,0,0,0,0}}
		},
		{
			{2,0,8,0,0,8000000,0,{{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1} }},
			{{0,1,1,500000,1528,0,0,0,0,0},{1,0,1,2000,1528,0,0,0,0,0},{2,0,1,10000,1528,0,0,0,0,0},{3,0,1,20000,1528,0,0,0,0,0},{4,0,1,100000,1528,0,0,0,0,0},{5,0,1,200000,1528,0,0,0,0,0},{6,0,1,500000,1528,0,0,0,0,0},{7,0,1,8000000,1528,0,0,0,0,0}}
		},
		{
			{3,0,8,0,0,8000000,0,{{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1},{0xFF,500000,1},{0x00,500000,1} }},
			{{0,1,1,500000,1528,0,0,0,0,0},{1,0,1,2000,1528,0,0,0,0,0},{2,0,1,10000,1528,0,0,0,0,0},{3,0,1,20000,1528,0,0,0,0,0},{4,0,1,100000,1528,0,0,0,0,0},{5,0,1,200000,1528,0,0,0,0,0},{6,0,1,500000,1528,0,0,0,0,0},{7,0,1,8000000,1528,0,0,0,0,0}}
		},
	},
	32,
	{
			{0xC0A80010,0,1,1528,0,0},{0xC0A80010,1,1,1528,0,0},{0xC0A80010,2,1,1528,0,0},{0xC0A80010,3,1,1528,0,0},
			{0xC0A80010,4,1,1528,0,0},{0xC0A80010,5,1,1528,0,0},{0xC0A80010,6,1,1528,0,0},{0xC0A80010,7,1,1528,0,0},
			{0xC0A80011,0,1,1528,0,0},{0xC0A80011,1,1,1528,0,0},{0xC0A80011,2,1,1528,0,0},{0xC0A80011,3,1,1528,0,0},
			{0xC0A80011,4,1,1528,0,0},{0xC0A80011,5,1,1528,0,0},{0xC0A80011,6,1,1528,0,0},{0xC0A80011,7,1,1528,0,0},
			{0xC0A80012,0,1,1528,0,0},{0xC0A80012,1,1,1528,0,0},{0xC0A80012,2,1,1528,0,0},{0xC0A80012,3,1,1528,0,0},
			{0xC0A80012,4,1,1528,0,0},{0xC0A80012,5,1,1528,0,0},{0xC0A80012,6,1,1528,0,0},{0xC0A80012,7,1,1528,0,0},
			{0xC0A80013,0,1,1528,0,0},{0xC0A80013,1,1,1528,0,0},{0xC0A80013,2,1,1528,0,0},{0xC0A80013,3,1,1528,0,0},
			{0xC0A80013,4,1,1528,0,0},{0xC0A80013,5,1,1528,0,0},{0xC0A80013,6,1,1528,0,0},{0xC0A80013,7,1,1528,0,0},
	},
	1,/*gateID*/
	{{0,1,0,0,800000,0,4,{{1,0,200000,1},{1,0,200000,1},{1,0,200000,1},{1,0,200000,1} }}},/*IPV��ʱ����*/
	1,
	{{0,0,0,0,0,0}},
	{
	"TSN SW ES 00",
	0,
	0xA615EDBB9904,0xC0A80014,
	5,
	{
		{0xC0A80010,0xA615EDBB9900},
		{0xC0A80011,0xA615EDBB9901},
		{0xC0A80012,0xA615EDBB9902},
		{0xC0A80013,0xA615EDBB9903},
		{0xC0A80014,0xA615EDBB9904},
	},
	4,
	{
		{0xC0A8AA00,0xA615AAAAAA00},
		{0xC0A8AA01,0xA615AAAAAA01},
		{0xC0A8AA02,0xA615AAAAAA02},
		{0xC0A8AA03,0xA615AAAAAA03},
	},
	40,
	{
		{0xC0A80010,0,0},{0xC0A80010,1,0},{0xC0A80010,2,0},{0xC0A80010,3,0},
		{0xC0A80010,4,0},{0xC0A80010,5,0},{0xC0A80010,6,0},{0xC0A80010,7,0},
		{0xC0A80011,0,0},{0xC0A80011,1,0},{0xC0A80011,2,0},{0xC0A80011,3,0},
		{0xC0A80011,4,0},{0xC0A80011,5,0},{0xC0A80011,6,0},{0xC0A80011,7,0},
		{0xC0A80012,0,0},{0xC0A80012,1,0},{0xC0A80012,2,0},{0xC0A80012,3,0},
		{0xC0A80012,4,0},{0xC0A80012,5,0},{0xC0A80012,6,0},{0xC0A80012,7,0},
		{0xC0A80013,0,0},{0xC0A80013,1,0},{0xC0A80013,2,0},{0xC0A80013,3,0},
		{0xC0A80013,4,0},{0xC0A80013,5,0},{0xC0A80013,6,0},{0xC0A80013,7,0},
		{0xC0A80014,0,0},{0xC0A80014,1,0},{0xC0A80014,2,0},{0xC0A80014,3,0},
		{0xC0A80014,4,0},{0xC0A80014,5,0},{0xC0A80014,6,0},{0xC0A80014,7,0},
	}
	}
#endif
};

int32_t TSN_sw_cfg(ES_CFG_TSN  *pTsnSwCfgLocal)
{
	uint32_t sw_id = 0;
	uint32_t cfgAddrOffset = 0;
	uint32_t temp32 = 0;
	uint16_t temp16 = 0;
	uint32_t i=0,j=0;
	uint32_t flashReadAddr = 0;
	ES_CFG_HEADER cfgHeader;
	ES_CFG_INDEX_TABLE cfgIndex;
	int32_t retval = 0;
	sw_id = 1;
	flashReadAddr= FLASH_CFG_ADDR;
	if(pTsnSwCfgLocal == NULL)
	{
		printf("[TSN_SW_615]:pTsnSwCfgLocal NULL \n");
		return CFG_PVAR_NULL_ERROR;
	}
	bzero((char *)pTsnSwCfgLocal,sizeof(ES_CFG_TSN));
	
	retval = flash_read(&cfgHeader,flashReadAddr,sizeof(ES_CFG_HEADER));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr +=sizeof(ES_CFG_HEADER);
	temp16 =tsn_btol_16(cfgHeader.fileNum);
	if(temp16 > MAX_FILE_NUM)
	{
		printf("[TSN_SW_615]:file num %d \n",temp16);
		return CFG_CFG_VAR_ERR0R;
	}
	for(i = 0; i < temp16 ;i++)
	{

		retval = flash_read(&cfgIndex,flashReadAddr + i*sizeof(ES_CFG_INDEX_TABLE),sizeof(ES_CFG_INDEX_TABLE));
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		temp32 =tsn_btol_32( cfgIndex.swId);
		if(temp32 == sw_id)
		{
			cfgAddrOffset = tsn_btol_32( cfgIndex.swCfgOffset);
			break;
		}
	}
	if(i == temp16)
	{
		printf("[TSN_SW_615]:sw_id %d unkown\n",sw_id);
		cfgAddrOffset = 0;
		return CFG_FIND_INDEX_ERROR;

	}
	flashReadAddr = FLASH_CFG_ADDR + cfgAddrOffset;
	retval = flash_read(&pTsnSwCfgLocal->swIndexCfgHead,flashReadAddr,sizeof(SW_INDEX_CFG_HEAD));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	{
		memcpy(gTsnSwCfg.swIndexCfgHead.swName,pTsnSwCfgLocal->swIndexCfgHead.swName,sizeof(pTsnSwCfgLocal->swIndexCfgHead.swName));
		gTsnSwCfg.swIndexCfgHead.swId=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.swId);
		gTsnSwCfg.swIndexCfgHead.SNMP_role=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.SNMP_role);
		gTsnSwCfg.swIndexCfgHead.DL_role=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.DL_role);
		gTsnSwCfg.swIndexCfgHead.portTransmitRateH=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.portTransmitRateH);
		gTsnSwCfg.swIndexCfgHead.portTransmitRateL=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.portTransmitRateL);
		gTsnSwCfg.swIndexCfgHead.cascade_portH=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.cascade_portH);
		gTsnSwCfg.swIndexCfgHead.port_controlH=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.port_controlH);
		gTsnSwCfg.swIndexCfgHead.port_controlL=tsn_btol_32(pTsnSwCfgLocal->swIndexCfgHead.port_controlL);
	}
	flashReadAddr = flashReadAddr+sizeof(SW_INDEX_CFG_HEAD);
	retval = flash_read(&pTsnSwCfgLocal->maxDomainNumber,flashReadAddr,sizeof(uint32_t));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	{
		gTsnSwCfg.maxDomainNumber=tsn_btol_32(pTsnSwCfgLocal->maxDomainNumber);
		if(gTsnSwCfg.maxDomainNumber > CFG_MAX_DOMAIN_NUM)
		{
			printf("[TSN_SW_615]:gTsnSwCfg.maxDomainNumber %d error \n",gTsnSwCfg.maxDomainNumber );
			return CFG_CFG_VAR_ERR0R;
		}
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	for(i = 0 ; i < gTsnSwCfg.maxDomainNumber;i++)
	{
		retval = flash_read(&pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP,flashReadAddr,sizeof(GPTP_DO_VAR_P));
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		memcpy(gTsnSwCfg.gptpDoVar[i].gptpDoVarP.clockIdentidy,pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.clockIdentidy,sizeof(pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.clockIdentidy));
		flashReadAddr = flashReadAddr + sizeof(GPTP_DO_VAR_P);
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.gmrole=(pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.gmrole);
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.logSyncInterval=(pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.logSyncInterval);
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.syncReceiptTimeout=(pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.syncReceiptTimeout);
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.logPdelayReqInterval=pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.logPdelayReqInterval;
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.allowedLostResponse=pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.allowedLostResponse;
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.allowedFaults=pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.allowedFaults;
		gTsnSwCfg.gptpDoVar[i].gptpDoVarP.portNumber=tsn_btol_16(pTsnSwCfgLocal->gptpDoVar[i].gptpDoVarP.portNumber);

		retval = flash_read(pTsnSwCfgLocal->gptpDoVar[i].portState,flashReadAddr,gTsnSwCfg.gptpDoVar[i].gptpDoVarP.portNumber*sizeof(PORT_STATE));/*������?������*/
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		for(j = 0; j < gTsnSwCfg.gptpDoVar[i].gptpDoVarP.portNumber;j++)
		{
			gTsnSwCfg.gptpDoVar[i].portState[j].portRole=pTsnSwCfgLocal->gptpDoVar[i].portState[j].portRole;
			gTsnSwCfg.gptpDoVar[i].portState[j].ptpPortEnable=pTsnSwCfgLocal->gptpDoVar[i].portState[j].ptpPortEnable;
			gTsnSwCfg.gptpDoVar[i].portState[j].portNumber=tsn_btol_16 ( pTsnSwCfgLocal->gptpDoVar[i].portState[j].portNumber);
		}
		flashReadAddr = flashReadAddr + gTsnSwCfg.gptpDoVar[i].gptpDoVarP.portNumber*sizeof(PORT_STATE);
	}
	retval = flash_read(&pTsnSwCfgLocal->unicastNum,flashReadAddr,sizeof(uint32_t));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.unicastNum=tsn_btol_32 ( pTsnSwCfgLocal->unicastNum);
	if(gTsnSwCfg.unicastNum > CFG_MAX_UNICAST_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.unicastNum %d error \n",gTsnSwCfg.unicastNum );
		return CFG_CFG_VAR_ERR0R;
	}

	retval = flash_read(pTsnSwCfgLocal->unicastList,flashReadAddr,gTsnSwCfg.unicastNum*sizeof(PORT_MAC_LIST));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.unicastNum*sizeof(PORT_MAC_LIST);

	for(i = 0 ; i < gTsnSwCfg.unicastNum;i++)
	{
		gTsnSwCfg.unicastList[i].inputPortNum=tsn_btol_16 ( pTsnSwCfgLocal->unicastList[i].inputPortNum);
		gTsnSwCfg.unicastList[i].outputport=tsn_btol_16 ( pTsnSwCfgLocal->unicastList[i].outputport);
		gTsnSwCfg.unicastList[i].mac=tsn_btol_64 ( pTsnSwCfgLocal->unicastList[i].mac);
	}

	retval = flash_read(&pTsnSwCfgLocal->multicastNum,flashReadAddr,sizeof(uint32_t));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.multicastNum=tsn_btol_32(pTsnSwCfgLocal->multicastNum);
	if(gTsnSwCfg.multicastNum > CFG_MAX_MULTICAST_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.multicastNum %d error \n",gTsnSwCfg.multicastNum );
		return CFG_CFG_VAR_ERR0R;
	}
	retval = flash_read(pTsnSwCfgLocal->multicastList,flashReadAddr,gTsnSwCfg.multicastNum*sizeof(MULTI_MAC_LIST));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr + gTsnSwCfg.multicastNum*sizeof(MULTI_MAC_LIST);

	for(i = 0 ; i < gTsnSwCfg.multicastNum;i++)
	{
		gTsnSwCfg.multicastList[i].outputportVec_H=tsn_btol_16 ( pTsnSwCfgLocal->multicastList[i].outputportVec_H);
		gTsnSwCfg.multicastList[i].outputportVec_L=tsn_btol_32 ( pTsnSwCfgLocal->multicastList[i].outputportVec_L);
		gTsnSwCfg.multicastList[i].mac=tsn_btol_64(pTsnSwCfgLocal->multicastList[i].mac);
	}

	gTsnSwCfg.cfgPortNum = CFG_MAX_TSN_PORT_NUM;
	if(gTsnSwCfg.cfgPortNum > CFG_MAX_TSN_PORT_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.cfgPortNum %d error \n",gTsnSwCfg.cfgPortNum );
		return CFG_CFG_VAR_ERR0R;
	}
	for(i = 0 ; i < gTsnSwCfg.cfgPortNum ; i++)
	{
		retval = flash_read(&pTsnSwCfgLocal->portTSNCfg[i].gateList,flashReadAddr,6*sizeof(uint32_t));
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		flashReadAddr = flashReadAddr+6*sizeof(uint32_t);
		gTsnSwCfg.portTSNCfg[i].gateList.portIndex=tsn_btol_16 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.portIndex);
		gTsnSwCfg.portTSNCfg[i].gateList.gateEn=tsn_btol_16(pTsnSwCfgLocal->portTSNCfg[i].gateList.gateEn);
		gTsnSwCfg.portTSNCfg[i].gateList.listLen=tsn_btol_32(pTsnSwCfgLocal->portTSNCfg[i].gateList.listLen);
		if(gTsnSwCfg.portTSNCfg[i].gateList.listLen > CFG_MAX_GATE_LIST_NUM)
		{
			printf("[TSN_SW_615]:gTsnSwCfg.portTSNCfg[%d].gateList.listLen %d error \n",i,gTsnSwCfg.portTSNCfg[i].gateList.listLen );
			return CFG_CFG_VAR_ERR0R;
		}
		gTsnSwCfg.portTSNCfg[i].gateList.baseTime_s=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.baseTime_s);
		gTsnSwCfg.portTSNCfg[i].gateList.baseTime_ns=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.baseTime_ns);
		gTsnSwCfg.portTSNCfg[i].gateList.cycleTime=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.cycleTime);
		gTsnSwCfg.portTSNCfg[i].gateList.cycleTimeExtension=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.cycleTimeExtension);
		retval = flash_read(pTsnSwCfgLocal->portTSNCfg[i].gateList.gateListEle,flashReadAddr,gTsnSwCfg.portTSNCfg[i].gateList.listLen*sizeof(GATE_LIST_ELE));/*������?������*/
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		flashReadAddr = flashReadAddr +  gTsnSwCfg.portTSNCfg[i].gateList.listLen*sizeof(GATE_LIST_ELE);

		for(j = 0; j< gTsnSwCfg.portTSNCfg[i].gateList.listLen;j++)
		{
			gTsnSwCfg.portTSNCfg[i].gateList.gateListEle[j].gateState=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.gateListEle[j].gateState);
			gTsnSwCfg.portTSNCfg[i].gateList.gateListEle[j].timeInterval=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.gateListEle[j].timeInterval);
			gTsnSwCfg.portTSNCfg[i].gateList.gateListEle[j].guardBandEn=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].gateList.gateListEle[j].guardBandEn);
		}

		retval = flash_read(pTsnSwCfgLocal->portTSNCfg[i].cbsControl,flashReadAddr,8*sizeof(CBS_CONTROL));/*������?������*/
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		flashReadAddr = flashReadAddr +8*sizeof(CBS_CONTROL);
		for(j = 0 ; j <CFG_QUENE_MAX_NUM; j++)
		{
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].cbsEn=pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].cbsEn;
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].quenuIndex=tsn_btol_16 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].quenuIndex);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].portTransRate=pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].portTransRate;
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].idleSlop=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].idleSlop);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].queueMaxSDU=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].queueMaxSDU);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].sendSlope=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].sendSlope);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].maxFramSize=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].maxFramSize);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].hiCredit=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].hiCredit);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].loCredit=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].loCredit);
			gTsnSwCfg.portTSNCfg[i].cbsControl[j].minFrameSize=tsn_btol_32 ( pTsnSwCfgLocal->portTSNCfg[i].cbsControl[j].minFrameSize);
		}
	}

	retval = flash_read(&pTsnSwCfgLocal->qciStreamNum,flashReadAddr,sizeof(uint32_t));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.qciStreamNum=tsn_btol_32( pTsnSwCfgLocal->qciStreamNum);
	if(gTsnSwCfg.qciStreamNum > CFG_MAX_QCI_FILTER_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.qciStreamNum %d error \n",gTsnSwCfg.qciStreamNum );
		return CFG_CFG_VAR_ERR0R;
	}
	retval = flash_read(pTsnSwCfgLocal->qciStreamCfg,flashReadAddr,gTsnSwCfg.qciStreamNum*sizeof(QCI_TSN_STR));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.qciStreamNum*sizeof(QCI_TSN_STR);

	for(i = 0 ; i < gTsnSwCfg.qciStreamNum;i++)
	{
		gTsnSwCfg.qciStreamCfg[i].dscp=( pTsnSwCfgLocal->qciStreamCfg[i].dscp);
		gTsnSwCfg.qciStreamCfg[i].sIp=tsn_btol_32( pTsnSwCfgLocal->qciStreamCfg[i].sIp);
		gTsnSwCfg.qciStreamCfg[i].qciEn=( pTsnSwCfgLocal->qciStreamCfg[i].qciEn);
		gTsnSwCfg.qciStreamCfg[i].maxSDU=tsn_btol_16( pTsnSwCfgLocal->qciStreamCfg[i].maxSDU);
		gTsnSwCfg.qciStreamCfg[i].gateID=tsn_btol_32( pTsnSwCfgLocal->qciStreamCfg[i].gateID);
		gTsnSwCfg.qciStreamCfg[i].meterID=tsn_btol_32( pTsnSwCfgLocal->qciStreamCfg[i].meterID);
	}
	retval = flash_read(&pTsnSwCfgLocal->qciGateNum,flashReadAddr,sizeof(uint32_t));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.qciGateNum=tsn_btol_32( pTsnSwCfgLocal->qciGateNum);
	if(gTsnSwCfg.qciGateNum > CFG_MAX_QCI_GATE_ID_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.qciGateNum %d error \n",gTsnSwCfg.qciGateNum );
		return CFG_CFG_VAR_ERR0R;
	}
	for(i = 0 ; i < gTsnSwCfg.qciGateNum;i++)
	{
		retval = flash_read(&pTsnSwCfgLocal->qciGate[i],flashReadAddr,6*sizeof(uint32_t));/*������?������*/
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		flashReadAddr = flashReadAddr+ 6*sizeof(uint32_t);
		gTsnSwCfg.qciGate[i].gateID=tsn_btol_16( pTsnSwCfgLocal->qciGate[i].gateID);
		gTsnSwCfg.qciGate[i].gateEn=tsn_btol_16( pTsnSwCfgLocal->qciGate[i].gateEn);
		gTsnSwCfg.qciGate[i].QciBasetime_s=tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciBasetime_s);
		gTsnSwCfg.qciGate[i].QciBasetime_ns=tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciBasetime_ns);
		gTsnSwCfg.qciGate[i].QciCycleTime=tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciCycleTime);
		gTsnSwCfg.qciGate[i].QciControlListNum=tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciControlListNum);
		if(gTsnSwCfg.qciGate[i].QciControlListNum > CFG_MAX_GATE_LIST_NUM)
		{
			printf("[TSN_SW_615]:gTsnSwCfg.qciGate[%d].QciControlListNum %d error \n",i,gTsnSwCfg.qciGate[i].QciControlListNum);
			return CFG_CFG_VAR_ERR0R;
		}
		retval = flash_read(pTsnSwCfgLocal->qciGate[i].QciControlList,flashReadAddr,gTsnSwCfg.qciGate[i].QciControlListNum*sizeof(QCI_CONTROL_LIST));/*������?������*/
		if(retval != DRIVER_SUCCESS)
		{
			return CFG_READ_ERROR;
		}
		flashReadAddr = flashReadAddr+gTsnSwCfg.qciGate[i].QciControlListNum*sizeof(QCI_CONTROL_LIST);
		for(j = 0 ; j< gTsnSwCfg.qciGate[i].QciControlListNum;j++)
		{
			gTsnSwCfg.qciGate[i].QciControlList[j].QciTimeInterval =tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciControlList[j].QciTimeInterval );
			gTsnSwCfg.qciGate[i].QciControlList[j].QciIPV =tsn_btol_16( pTsnSwCfgLocal->qciGate[i].QciControlList[j].QciIPV );
			gTsnSwCfg.qciGate[i].QciControlList[j].QciGateState =tsn_btol_16( pTsnSwCfgLocal->qciGate[i].QciControlList[j].QciGateState );
			gTsnSwCfg.qciGate[i].QciControlList[j].QciGBand =tsn_btol_32( pTsnSwCfgLocal->qciGate[i].QciControlList[j].QciGBand );
		}

	}
	retval = flash_read(&pTsnSwCfgLocal->qciMeterNum,flashReadAddr,sizeof(uint32_t));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.qciMeterNum=tsn_btol_32( pTsnSwCfgLocal->qciMeterNum);
	if(gTsnSwCfg.qciMeterNum > CFG_MAX_QCI_METER_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.qciMeterNum %d error \n",gTsnSwCfg.qciMeterNum);
		return CFG_CFG_VAR_ERR0R;
	}
	retval = flash_read(pTsnSwCfgLocal->qciMeter,flashReadAddr,gTsnSwCfg.qciMeterNum*sizeof(QCI_METER));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.qciStreamNum*sizeof(QCI_METER);

	for(i = 0 ; i < gTsnSwCfg.qciMeterNum;i++)
	{
		gTsnSwCfg.qciMeter[i].meterID=tsn_btol_16( pTsnSwCfgLocal->qciMeter[i].meterID);
		gTsnSwCfg.qciMeter[i].CF=( pTsnSwCfgLocal->qciMeter[i].CF);
		gTsnSwCfg.qciMeter[i].CM=( pTsnSwCfgLocal->qciMeter[i].CM);
		gTsnSwCfg.qciMeter[i].CIR=( pTsnSwCfgLocal->qciMeter[i].CIR);
		gTsnSwCfg.qciMeter[i].CBS=( pTsnSwCfgLocal->qciMeter[i].CBS);
		gTsnSwCfg.qciMeter[i].EIR=( pTsnSwCfgLocal->qciMeter[i].EIR);
		gTsnSwCfg.qciMeter[i].CBS=tsn_btol_32( pTsnSwCfgLocal->qciMeter[i].CBS);
	}

	retval = flash_read(&pTsnSwCfgLocal->appCfgTsn,flashReadAddr,sizeof(APP_CFG_TSN));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+16;
	memcpy(gTsnSwCfg.appCfgTsn.esName, pTsnSwCfgLocal->appCfgTsn.esName,sizeof(gTsnSwCfg.appCfgTsn.esName));
	gTsnSwCfg.appCfgTsn.esId =tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.esId);
	flashReadAddr = flashReadAddr+4;
	gTsnSwCfg.appCfgTsn.srcMac =tsn_btol_64(pTsnSwCfgLocal->appCfgTsn.srcMac);
	flashReadAddr = flashReadAddr+8;
	gTsnSwCfg.appCfgTsn.srcIp =tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.srcIp);
	flashReadAddr = flashReadAddr+4;
	retval = flash_read(&pTsnSwCfgLocal->appCfgTsn.dstIpMacNum,flashReadAddr,sizeof(uint32_t));
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);

	gTsnSwCfg.appCfgTsn.dstIpMacNum =tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.dstIpMacNum);
	if(gTsnSwCfg.appCfgTsn.dstIpMacNum > CFG_MAX_DEST_IPMAC_NUM)
	{
		printf("[TSN_SW_615]:gTsnSwCfg.appCfgTsn.dstIpMacNum %d error \n",gTsnSwCfg.appCfgTsn.dstIpMacNum);
		return CFG_CFG_VAR_ERR0R;
	}
	retval = flash_read(pTsnSwCfgLocal->appCfgTsn.dstIpMac,flashReadAddr,gTsnSwCfg.appCfgTsn.dstIpMacNum*sizeof(IP_MAC));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.appCfgTsn.dstIpMacNum*sizeof(IP_MAC);
	for(i = 0; i < gTsnSwCfg.appCfgTsn.dstIpMacNum ; i++)
	{
		gTsnSwCfg.appCfgTsn.dstIpMac[i].ip = tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.dstIpMac[i].ip );
		gTsnSwCfg.appCfgTsn.dstIpMac[i].mac = tsn_btol_64(pTsnSwCfgLocal->appCfgTsn.dstIpMac[i].mac );
	}

	retval = flash_read(&pTsnSwCfgLocal->appCfgTsn.multiIpMacNum,flashReadAddr,sizeof(uint32_t));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	if(gTsnSwCfg.appCfgTsn.multiIpMacNum > CFG_MAX_MULTI_IPMAC_NUM)
	{
		printf("gTsnSwCfg.appCfgTsn.multiIpMacNum %d error \n",gTsnSwCfg.appCfgTsn.multiIpMacNum);
		return CFG_CFG_VAR_ERR0R;
	}
	gTsnSwCfg.appCfgTsn.multiIpMacNum =tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.multiIpMacNum);

	retval = flash_read(pTsnSwCfgLocal->appCfgTsn.multiIpMac,flashReadAddr,gTsnSwCfg.appCfgTsn.multiIpMacNum*sizeof(IP_MAC));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.appCfgTsn.multiIpMacNum*sizeof(IP_MAC);
	for(i = 0; i < gTsnSwCfg.appCfgTsn.multiIpMacNum ; i++)
	{
		gTsnSwCfg.appCfgTsn.multiIpMac[i].ip = tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.multiIpMac[i].ip );
		gTsnSwCfg.appCfgTsn.multiIpMac[i].mac = tsn_btol_64(pTsnSwCfgLocal->appCfgTsn.multiIpMac[i].mac );
	}

	retval = flash_read(&pTsnSwCfgLocal->appCfgTsn.sendFlowIdNum,flashReadAddr,sizeof(uint32_t));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	if(gTsnSwCfg.appCfgTsn.sendFlowIdNum > CFG_MAX_SEND_STREAM_NUM)
	{
		printf("gTsnSwCfg.appCfgTsn.sendFlowIdNum %d error \n",gTsnSwCfg.appCfgTsn.sendFlowIdNum);
		return CFG_CFG_VAR_ERR0R;
	}
	flashReadAddr = flashReadAddr+sizeof(uint32_t);
	gTsnSwCfg.appCfgTsn.sendFlowIdNum =tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.sendFlowIdNum);
	retval = flash_read(pTsnSwCfgLocal->appCfgTsn.sendFlowMap,flashReadAddr,gTsnSwCfg.appCfgTsn.sendFlowIdNum*sizeof(SEND_FLOW_MAP));/*������?������*/
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}
	flashReadAddr = flashReadAddr+gTsnSwCfg.appCfgTsn.sendFlowIdNum*sizeof(SEND_FLOW_MAP);

	for(i = 0; i < gTsnSwCfg.appCfgTsn.sendFlowIdNum ; i++)
	{
		gTsnSwCfg.appCfgTsn.sendFlowMap[i].dscp = tsn_btol_16(pTsnSwCfgLocal->appCfgTsn.sendFlowMap[i].dscp);
		gTsnSwCfg.appCfgTsn.sendFlowMap[i].vlanId = tsn_btol_16(pTsnSwCfgLocal->appCfgTsn.sendFlowMap[i].vlanId);
		gTsnSwCfg.appCfgTsn.sendFlowMap[i].srcIp = tsn_btol_32(pTsnSwCfgLocal->appCfgTsn.sendFlowMap[i].srcIp);
	}
	return DRIVER_SUCCESS;
}

int32_t TSN_sw_cfgparse()
{

	int32_t retval;
	ES_CFG_TSN  *pTsnSwCfgLocal =malloc(sizeof(ES_CFG_TSN));
	if(pTsnSwCfgLocal ==NULL)
	{
		return CFG_PVAR_NULL_ERROR;
	}
	retval = TSN_sw_cfg(pTsnSwCfgLocal);
	free(pTsnSwCfgLocal);
	return retval;
}

int32_t TSN_cfg_bit()
{

	int32_t retval = 0;;
	uint32_t fileLen = 0;
	uint32_t crcCheckValue = 0;
	uint32_t flashBaseAddr = FLASH_CFG_ADDR ;

	ES_CFG_HEADER  *pTsnSwCfgHead  = malloc(sizeof(ES_CFG_HEADER));  //��̬��ջ�ռ��ܷ���һЩ��mallcҪ�ռ��ͷűȽϷ�
	if(NULL == pTsnSwCfgHead)
	{
		return CFG_PVAR_NULL_ERROR;
	}
	retval = flash_read(pTsnSwCfgHead,flashBaseAddr,sizeof(ES_CFG_HEADER));
	if(retval != DRIVER_SUCCESS)
	{
		free(pTsnSwCfgHead);
		return CFG_READ_ERROR;
	}

	fileLen = tsn_btol_32(pTsnSwCfgHead->fileLen)-4;
	free(pTsnSwCfgHead);
	retval = flash_read(&crcCheckValue,flashBaseAddr+fileLen,4);
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}

	crcCheckValue = tsn_btol_32(crcCheckValue);
	return calculate_CRC32((uint8_t*)flashBaseAddr,fileLen,crcCheckValue);
}
uint32_t TSN_default_cfg_check()
{
	int32_t retval = 0;;
	uint32_t fileLen = 0;
	uint32_t crcCheckValue = 0;
	uint32_t flashBaseAddr = FLASH_DEFAULT_CFG_ADDR ;

	ES_CFG_HEADER  *pTsnSwCfgHead  = malloc(sizeof(ES_CFG_HEADER));  //��̬��ջ�ռ��ܷ���һЩ��mallcҪ�ռ��ͷűȽϷ�
	if(NULL == pTsnSwCfgHead)
	{
		return CFG_PVAR_NULL_ERROR;
	}
	retval = flash_read(pTsnSwCfgHead,flashBaseAddr,sizeof(ES_CFG_HEADER));
	if(retval != DRIVER_SUCCESS)
	{
		free(pTsnSwCfgHead);
		return CFG_READ_ERROR;
	}

	fileLen = tsn_btol_32(pTsnSwCfgHead->fileLen)-4;
	free(pTsnSwCfgHead);
	retval = flash_read(&crcCheckValue,flashBaseAddr+fileLen,4);
	if(retval != DRIVER_SUCCESS)
	{
		return CFG_READ_ERROR;
	}

	crcCheckValue = tsn_btol_32(crcCheckValue);
	return calculate_CRC32((uint8_t*)flashBaseAddr,fileLen,crcCheckValue);
}


uint32_t TSN_sw_mon_cfgparse()
{

	return DRIVER_SUCCESS;
}
void TSN_sw_id_get(uint32_t *swId)
{
	*swId = gTsnSwCfg.swIndexCfgHead.swId;
	return ;
}

void unitcast_show()
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	printf("---------unicast table----------\n");
	for(i = 0; i < pTsnCfg->unicastNum;i++ )
	{
		printf("index %d  mac 0x%llx   outport 0x%x \n",i,pTsnCfg->unicastList[i].mac,pTsnCfg->unicastList[i].outputport);
	}
	return;

}

void multicast_show()
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	printf("---------multicast table----------\n");

	for(i = 0; i<pTsnCfg->multicastNum;i++ )
	{
		printf("index %d  mac 0x%llx   outvecL 0x%x  outvecH 0x%x\n",i,pTsnCfg->multicastList[i].mac,pTsnCfg->multicastList[i].outputportVec_L,pTsnCfg->multicastList[i].outputportVec_H);

	}
	return;
}



void ipmac_table_show()
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	printf("---------unicast ipmac table----------\n");

	for(i = 0; i<pTsnCfg->appCfgTsn.dstIpMacNum;i++ )
	{
		printf("index %d  mac 0x%llx   ip 0x%x \n",i,pTsnCfg->appCfgTsn.dstIpMac[i].mac,pTsnCfg->appCfgTsn.dstIpMac[i].ip);

	}
	printf("---------multicast ipmac table----------\n");

	for(i = 0; i<pTsnCfg->appCfgTsn.multiIpMacNum;i++ )
	{
		printf("index %d  mac 0x%llx   ip 0x%x \n",i,pTsnCfg->appCfgTsn.multiIpMac[i].mac,pTsnCfg->appCfgTsn.multiIpMac[i].ip);

	}
	return;
}

void tsn_qav_show(int32_t portIndex)
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	PORT_TSN_CFG   *pQav = &pTsnCfg->portTSNCfg[portIndex];
	printf("---------tsn qav ----------\n");
	for(i = 0; i< 8; i++)
	{
		printf("---------------------------\n");
		printf("No %d \n",i);
		printf("quenuIndex 0x%x \n",pQav->cbsControl[i].quenuIndex);
		printf("portIndex %d  cbsEn 0x%x\n",portIndex,pQav->cbsControl[i].cbsEn);
		printf("portTransRate 0x%x \n",pQav->cbsControl[i].portTransRate);
		printf("idleSlop 0x%x \n",pQav->cbsControl[i].idleSlop);
		printf("queueMaxSDU 0x%x \n",pQav->cbsControl[i].queueMaxSDU);
		printf("sendSlope 0x%x \n",pQav->cbsControl[i].sendSlope);
		printf("maxFramSize 0x%x \n",pQav->cbsControl[i].maxFramSize);
		printf("hiCredit 0x%x \n",pQav->cbsControl[i].hiCredit);
		printf("loCredit 0x%x \n",pQav->cbsControl[i].loCredit);
		printf("minFrameSize 0x%x \n",pQav->cbsControl[i].minFrameSize);
	}
	return;
}

void tsn_qbv_show(int32_t portIndex)
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	PORT_TSN_CFG   *pQbv = &pTsnCfg->portTSNCfg[portIndex];
	printf("---------tsn qbv ----------\n");

	printf("====portIndex %d  gateEn %d==== \n",portIndex,pQbv->gateList.gateEn);
	printf("baseTime_s 0x%x \n",pQbv->gateList.baseTime_s);
	printf("baseTime_ns 0x%x \n",pQbv->gateList.baseTime_ns);
	printf("cycleTime 0x%x \n",pQbv->gateList.cycleTime);
	printf("listLen 0x%x \n",pQbv->gateList.listLen);
	printf("cycleTimeExtension 0x%x \n",pQbv->gateList.cycleTimeExtension);
	printf("--------tsn qav gatelist--------\n");
	for(i = 0; i< pQbv->gateList.listLen; i++)
	{
		printf("-------------------\n");
		printf("No %d \n",i);
		printf("gateState 0x%x \n",pQbv->gateList.gateListEle[i].gateState);
		printf("guardBandEn 0x%x \n",pQbv->gateList.gateListEle[i].guardBandEn);
		printf("timeInterval 0x%x \n",pQbv->gateList.gateListEle[i].timeInterval);
	}
	return;
}

void tsn_appcfg_show()
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	APP_CFG_TSN   *pApp = &pTsnCfg->appCfgTsn;
	printf("---------tsn appcfg ----------\n");

	printf("esName %s  esId 0x%x\n",pApp->esName,pApp->esId);
	printf("srcMac 0x%llx \n",pApp->srcMac);
	printf("srcIp 0x%x \n",pApp->srcIp);
	return;
}

void tsn_flow_show()
{
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	int32_t i = 0;
	SEND_FLOW_MAP   *pflow = pTsnCfg->appCfgTsn.sendFlowMap;
	printf("---------tsn flow ----------\n");
	for( i = 0;i <pTsnCfg->appCfgTsn.sendFlowIdNum ;i++)
	{
		printf("-------------------\n");
		printf("No:%d\n",i);
		printf("srcIp 0x%x \n",pflow[i].srcIp);
		printf("vlanId 0x%x \n",pflow[i].vlanId);
		printf("dscp 0x%x \n",pflow[i].dscp);
	}
	return;
}

void TSN_Cfg_Ver_Get(T_DEV_CFG_VER* ver)
{
	ES_CFG_HEADER cfgHeader;
	char* pos = NULL,*pchar =NULL;
	uint32_t flashBaseAddr = FLASH_CFG_ADDR ;
	if(ver== NULL)
	{
		return;
	}
	
	int32_t retval = flash_read(&cfgHeader,flashBaseAddr,sizeof(ES_CFG_HEADER));
	if(retval != DRIVER_SUCCESS)
	{
		return;
	}
	pos = (char*)cfgHeader.fileVersion;
	pchar = strtok(pos,"v");
	if(pchar != NULL) 
	{
		ver->versionA = atoi(pchar);
	}
	pchar = strstr(pchar, ".");
	if(pchar != NULL) 
	{
		ver->versionB = atoi(pchar+1);
	}
	return;
}

void cfg_ver_show()
{
	T_DEV_CFG_VER ver = {0};
	TSN_Cfg_Ver_Get(&ver);
	printf("A %d B %d C %d \n",ver.versionA,ver.versionB,ver.versionC);
}

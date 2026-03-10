/*
 * nic_cfg.c
 *
 *  Created on: 2024��9��29��
 *      Author: 13723
 */

#ifndef NIC_CFG_H_
#define NIC_CFG_H_
#include "../tsn_eth.h"
#include "nic_platform.h"
#include "tsn/drivers/tsn_crc/tsn_crc.h"
#include "nic_ret.h"
extern INT32 bspFlashRead(UINT32 dev,UINT32 offset,UINT8 * pData,UINT32 length);

#define CFG_MAX_TSN_PORT_NUM    	36
#define MAX_FILE_NUM    			4
#define CFG_MAX_DOMAIN_NUM    		2
#define CFG_MAX_UNICAST_NUM    		1024
#define CFG_MAX_MULTICAST_NUM   	512

#define CFG_MAX_DEST_IPMAC_NUM    	256
#define CFG_MAX_MULTI_IPMAC_NUM    	64
#define CFG_MAX_SEND_STREAM_NUM  	64

#define CFG_MAX_GATE_LIST_NUM    	64
#define CFG_QUENE_MAX_NUM	 		8

#define CFG_MAX_QCI_FILTER_NUM  	4096
#define CFG_MAX_QCI_GATE_ID_NUM    	64
#define CFG_MAX_QCI_METER_NUM    	4096


#define FLASH_CFG_ADDR       		0x03000000
#define FLASH_DEFAULT_CFG_ADDR 		0xFFFFFFFF
#define FLASH_MON_CFG_ADDR   		0xFFFFFFFF


#define flash_read(buffer,address,length)        bspFlashRead(0,address,(uint8_t*)buffer, (uint32_t)length)
#define flash_write(buffer,address,length)        bspFlashProgram(0,address,(uint8_t*)buffer, (uint32_t)length)


typedef struct
{
	uint8_t   portRole;   		
	uint8_t   ptpPortEnable;   
	uint16_t  portNumber;  	
}__attribute__((packed))PORT_STATE;

typedef struct
{
	uint32_t  ip;
	uint64_t  mac;
}__attribute__((packed))IP_MAC;

typedef struct
{
	uint8_t   clockIdentidy[8];
	uint8_t   gmrole;
	int8_t    logSyncInterval;
	uint8_t   syncReceiptTimeout;
	int8_t    logPdelayReqInterval;
	uint8_t   allowedLostResponse;
	uint8_t   allowedFaults;
	uint16_t  portNumber;  
}__attribute__((packed))GPTP_DO_VAR_P;

typedef struct
{
	GPTP_DO_VAR_P gptpDoVarP;
	PORT_STATE    portState[36];
}__attribute__((packed))GPTP_DO_VAR;

typedef struct
{
	uint32_t   srcIp;
	uint16_t   dscp;  
	uint16_t   vlanId;
}__attribute__((packed))SEND_FLOW_MAP;


typedef struct
{
	uint16_t  quenuIndex;
	uint8_t   cbsEn;
	uint8_t   portTransRate;
	uint32_t  idleSlop;
	uint32_t  queueMaxSDU;
	int32_t   sendSlope;
	uint32_t  maxFramSize;
	uint32_t  hiCredit;
	int32_t   loCredit;
	uint32_t  minFrameSize;
}__attribute__((packed))CBS_CONTROL;

typedef struct
{
	uint32_t gateState;
	uint32_t timeInterval;
	uint32_t guardBandEn;  
}__attribute__((packed))GATE_LIST_ELE;


typedef struct
{
	uint16_t  portIndex;
	uint16_t  gateEn;
	uint32_t  baseTime_s;
	uint32_t  baseTime_ns;
	uint32_t  cycleTime;
	uint32_t  listLen;
	uint32_t  cycleTimeExtension;
	GATE_LIST_ELE  gateListEle[CFG_MAX_GATE_LIST_NUM];
}__attribute__((packed))GATE_LIST;

typedef struct
{
	GATE_LIST	  gateList;
	CBS_CONTROL   cbsControl[CFG_QUENE_MAX_NUM];
}__attribute__((packed))PORT_TSN_CFG;

typedef struct
{
	uint32_t 	  sIp;
	uint8_t 	  dscp;
	uint8_t 	  qciEn;
	uint16_t      maxSDU;
	uint16_t	  gateID;
	uint16_t	  meterID;
}__attribute__((packed))QCI_TSN_STR;

typedef struct
{
	uint16_t 	  QciGateState;
	uint16_t      QciIPV;
	uint32_t 	  QciTimeInterval;
	uint32_t 	  QciGBand;

}__attribute__((packed))QCI_CONTROL_LIST;
typedef struct
{
	uint16_t 	  gateID;
	uint16_t 	  gateEn;
	uint32_t 	  QciBasetime_s;
	uint32_t 	  QciBasetime_ns;
	uint32_t 	  QciCycleTime;
//	uint32_t 	  QciCycleTimeExtention;
	uint32_t	  QciControlListNum;
	uint32_t 	  QciCycleTimeExtention;
	QCI_CONTROL_LIST   QciControlList[CFG_MAX_QCI_GATE_ID_NUM];
}__attribute__((packed))QCI_GATE;
typedef struct
{
	uint16_t 	  meterID;
	uint8_t	  	  CF; 
	uint8_t       CM;
	uint32_t 	  CIR;
	uint32_t 	  CBS;
	uint32_t 	  EIR;
	uint32_t 	  EBS;
}__attribute__((packed))QCI_METER;
typedef struct
{
	uint64_t   mac;
	uint16_t   inputPortNum;  
	uint16_t   outputport;
}__attribute__((packed))PORT_MAC_LIST;

typedef struct
{
	uint64_t   mac;
	uint16_t   inputPortNum;
	uint16_t   outputportVec_H;
	uint32_t   outputportVec_L;
}__attribute__((packed))MULTI_MAC_LIST;

typedef struct _APP_CFG_TSN_
{
	uint8_t			esName[16];
	uint32_t		esId;
	uint64_t 		srcMac;
	uint32_t 		srcIp;
	uint32_t  		dstIpMacNum; 
	IP_MAC    		dstIpMac[CFG_MAX_DEST_IPMAC_NUM];
	uint32_t  		multiIpMacNum;   
	IP_MAC   		multiIpMac[CFG_MAX_MULTI_IPMAC_NUM];
	uint32_t   		sendFlowIdNum;
	SEND_FLOW_MAP  	sendFlowMap[CFG_MAX_SEND_STREAM_NUM]; 
}__attribute__((packed))APP_CFG_TSN;

typedef struct _SW_INDEX_CFG_HEAD_
{
	uint8_t 	swName[16];
	uint32_t 	swId;
	uint32_t 	SNMP_role; 
	uint32_t 	DL_role;	
	uint32_t 	portTransmitRateH; 
	uint32_t 	portTransmitRateL;
	uint32_t 	cascade_portH;
	uint32_t 	cascade_portL;
	uint32_t 	port_controlH;
	uint32_t 	port_controlL;
}__attribute__((packed))SW_INDEX_CFG_HEAD;

typedef struct __ES_CFG_TEST__
{

	SW_INDEX_CFG_HEAD   swIndexCfgHead;
	uint32_t  			maxDomainNumber;
	GPTP_DO_VAR   		gptpDoVar[CFG_MAX_DOMAIN_NUM];
	uint32_t			unicastNum; 
	PORT_MAC_LIST   	unicastList[CFG_MAX_UNICAST_NUM];
	uint32_t			multicastNum; 
	MULTI_MAC_LIST   	multicastList[CFG_MAX_MULTICAST_NUM];
	uint32_t			cfgPortNum;
	PORT_TSN_CFG		portTSNCfg[CFG_MAX_TSN_PORT_NUM];
	uint32_t 			qciStreamNum;
	QCI_TSN_STR 		qciStreamCfg[CFG_MAX_QCI_FILTER_NUM];
	uint32_t 			qciGateNum;
	QCI_GATE 			qciGate[CFG_MAX_QCI_GATE_ID_NUM];
	uint32_t 			qciMeterNum;
	QCI_METER			qciMeter[CFG_MAX_QCI_METER_NUM];
	APP_CFG_TSN  		appCfgTsn;

}__attribute__((packed))ES_CFG_TSN;

typedef struct __ES_CFG_HEADER__
{
	uint8_t 	fileVersion[16];
	uint8_t 	fileDate[16];
	uint32_t 	fileLen;
	uint16_t 	fileSn;
	uint16_t 	fileNum;

}__attribute__((packed))ES_CFG_HEADER;

typedef struct __ES_CFG_INDEX_TABLE__
{
	uint32_t swId;
	uint32_t swCfgOffset;

}__attribute__((packed))ES_CFG_INDEX_TABLE;

typedef struct {
	uint32_t versionA;
	uint32_t versionB;
	uint32_t versionC;
}T_DEV_CFG_VER;


extern void TSN_sw_id_get(uint32_t *swId);
extern int32_t TSN_sw_cfgparse();
extern int32_t TSN_cfg_bit();
extern void TSN_Cfg_Ver_Get(T_DEV_CFG_VER* ver);
extern ES_CFG_TSN  gTsnSwCfg;

#endif 

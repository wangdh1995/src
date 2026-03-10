/*
 * nic_dev.h
 *
 *  Created on: 2024��10��17��
 *      Author: 13723
 */

#ifndef NIC_DEV_H_
#define NIC_DEV_H_
#include "nic_cfg.h"
#include "nic_comm.h"
#include "eap_man.h"
#include "gptp_main.h"
#include "nic_platform.h"
#include "nic_ret.h"
#include "nic_tsn.h"
typedef uint32_t* TSN_HANDLE;


typedef struct {
	uint32_t uiDevInitState;
	uint32_t uiDevCfgState;
	uint32_t uiCfgScheduleId;
	uint32_t uiDevDataState;
	uint32_t uiDevPortId;
	uint32_t devManageRole;
	uint32_t devSyncRole;
	uint32_t uiDevLinkState;
	uint32_t uiDevSYncState;
}T_TSN_DevState;



typedef struct {
	uint32_t uiDevInitState;
	uint32_t uiDevCfgState;
	uint32_t uiRTCState;
	uint32_t uiPcieState;
	uint32_t uiLogicClock;
	uint32_t uiDevLinkState;
	uint32_t uiCfgFlashState;
	uint32_t uiBootFlashState;
	uint32_t uiTemperState;
	uint32_t uiVoltageState;
}T_BIT_RESULT;


typedef struct {
	uint32_t uiCfgDlMode;
	uint32_t uiDevCfgLocation;
	uint32_t uiCfgScheduledId;
}T_DEV_CFG_INFO;

typedef struct _ST_TSN_SW_DEV_INFO_
{
	NIC_DRV_HANDLE *nicDrvHd;
	
	int32_t vendorId;
	int32_t devId;
	int32_t indexNo;
	int32_t busNo;
	int32_t devNo;
	int32_t funcNo;
	uint32_t pcieBar0;
	int32_t hwPortNum;
	
	T_TSN_DevState   swDevState;
	T_DEV_LOGIC_VER  swLogicVer;
	T_DEV_SOFT_VER   swSoftVer;
	T_BIT_RESULT     swBitInfo;
	T_DEV_CFG_INFO   swCfgInfo;
	ST_TSN_SW_STA_INFO swStaInfo;
}ST_TSN_SW_DEV_INFO;

typedef struct 
{
	ES_CFG_TSN   		*tsnSwCfg;
	ST_TSN_SW_DEV_INFO  tsnDevInfo;
}TSN_DEV_MIB;
extern TSN_DEV_MIB*  tsn_handle;

extern int32_t TSN_Create_Device(uint32_t uiDeviceId,TSN_HANDLE  *hDev);
extern int32_t TSN_Device_initialize(TSN_HANDLE hDev);


#endif /* NIC_DEV_H_ */

/*
 * nic_tsn.h
 *
 *  Created on: 2026年1月5日
 *      Author: wei_yuhang
 */

#ifndef TSN_NIC_DRIVER_NIC_TSN_H_
#define TSN_NIC_DRIVER_NIC_TSN_H_
#include "nic_cfg.h"
#include "nic_comm.h"
#include "nic_platform.h"
#include "nic_ret.h"
#include "nic_drv.h"

#define  QUENE_MAX_NUM         	8

typedef struct {
	uint32_t versionA;
	uint32_t versionB;
	uint32_t versionC;
}T_DEV_LOGIC_VER;

typedef struct {
	uint32_t versionA;
	uint32_t versionB;
	uint32_t versionC;
}T_DEV_SOFT_VER;


extern void qbv_basetime_updatefun(uint64_t curTime64);
extern void eap_portstate_up(uint32_t portIndex);
extern void eap_portstate_down(uint32_t portIndex);
extern void  ipmac_table_show();
extern void  broadcast_show();
extern void  multicast_show();
extern void  unitcast_show();
extern void tsn_qav_show(int32_t portIndex);
extern void tsn_qbv_show(int32_t portIndex);
extern void tsn_appcfg_show();
extern void tsn_flow_show();
extern void qbv_basetime_updatefun(uint64_t curTime64);

extern void TSN_Soft_Ver_Get(T_DEV_SOFT_VER* ver);
extern void TSN_Logic_Ver_Get(T_DEV_LOGIC_VER* ver);


#endif /* TSN_NIC_DRIVER_NIC_TSN_H_ */

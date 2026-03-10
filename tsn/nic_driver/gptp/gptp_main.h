#ifndef GPTP_MAIN_H_
#define GPTP_MAIN_H_
#include "nic_platform.h"
#include "nic_cfg.h"
#include "gptp_struct.h"
#include"gptp_basetypes.h"
#include "gptp_msg_compose.h"
#include "nic_drv.h"
#include "nic_comm.h"
#include "nic_ret.h"
#include "nic_tsn.h"
// per-port data
typedef struct _GPTP_PORT_DATA_{
	GPTP_SYNC_DATA *pGptpSyncData;		//�˿�ȫ�ֱ���   //ͬ�����
	GPTP_PDELAY_DATA *pGptpPdelayData;     //mdentityȫ�ֱ���  //��·�ӳ����
} GPTP_PORT_DATA;

// per-time-aware-system data
typedef struct gptpsm_tasd{
	GPTP_PORT_DATA *pGptpPortData;     //�˿ڼ���ı��� port_data
	PTAS_DATA *pPtasData; //ͬ��ϵͳȫ��
} GPTP_SYNC_DOMAIN;


struct _GPTP_MAIN_DATA_ {
	GPTP_SYNC_DOMAIN *pGptpSyncDomain;   /*һ����һ������*/
	uint32_t max_domains;
	double  GMRateCurmulate;  //�洢��ǰ�������ʱ��tick
	uint64_t slaveOffset;
	int32_t slaveOffset32;
	GPTP_DO_VAR *pGptpVar;
};
typedef struct _GPTP_MAIN_DATA_ GPTP_MAIN_DATA;


typedef struct event_data_recv {
	uint16_t msgtype;
	uint8_t domain;
	uint16_t seqid;
	uint64_t ts64;
	uint64_t ts64_sysclk;/*ϵͳʱ��*/
	uint8_t msgDir ;
	uint8_t portid ;
	uint8_t *recbptr;
} event_data_recv_t;
extern int TSN_gptp_init(ES_CFG_TSN *tsnCfg);

#define GPTP_SUCCESS  0
#define GPTP_P_NULL   -10001
#define GPTP_VAR_ERROR   -10002
#define GPTP_TASK_INIT_ERROR   -10003
#define GPTP_SYNC_ERROR  -10004

#define UB_SEC_NS			1000000000
#endif

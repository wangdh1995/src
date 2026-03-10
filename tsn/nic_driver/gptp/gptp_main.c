/*
 * gptp_main.c
 *
 *  Created on: 2024��9��3��
 *      Author: 13723
 */

#include "gptp_main.h"
extern void gptp_main_thread(void);

GPTP_MAIN_DATA  * gptpMainData = NULL;  //ȫ�־�����

#define GPTPMAIN  					gptpMainData

#define GPTPMAIN_TIMAWARE_SYSTEM(di) 	(gptpMainData->pGptpSyncDomain[di].pPtasData)

#define GPTPMAIN_PER_PORT_MD(di,pi) 	(gptpMainData->pGptpSyncDomain[di].pGptpPortData[pi].pGptpPdelayData)

#define GPTPMAIN_PER_PORT_GLOBAL(di,pi)  (gptpMainData->pGptpSyncDomain[di].pGptpPortData[pi].pGptpSyncData)

#define  MAX_PTP_DOMAIN  (2)
#define  MASTER_PTP_DO   (0)
#define  BKMASTER_PTP_DO (1)


void ptas_glb_init(PTAS_DATA **pPtasData,GPTP_DO_VAR *gptpVar, uint8_t domain_index)
{
	int i = 0;
	if(!*pPtasData){
		*pPtasData=malloc(sizeof(PTAS_DATA));
	}
	memset(*pPtasData, 0, sizeof(PTAS_DATA));
	(*pPtasData)->gPtpDevRole=gptpVar[domain_index].gptpDoVarP.gmrole;
	(*pPtasData)->syncSendTimeoutTime = 0x0; //���ڿ��ƣ�ʵʱ ��λms
	(*pPtasData)->clockMasterLogSyncInterval=gptpVar[domain_index].gptpDoVarP.logSyncInterval;  //���ڼ���log��ֵ;
	(*pPtasData)->clockMasterSyncInterval.nsec=1000000000*LOG_TO_SEC((*pPtasData)->clockMasterLogSyncInterval);//���ڼ��㳬ʱ��ֵns
	(*pPtasData)->domainNumber=domain_index;   /*for us domain_index == domainNumber*/
	(*pPtasData)->gmRateRatio = 1.0;
	(*pPtasData)->selectedState[0] = 0;/*reserv for source ,  make no sense*/
	(*pPtasData)->sendSyncSeqID = 0xFFFF;
	(*pPtasData)->MasterDetermined =false;
	(*pPtasData)->MOrBkMAliveState =false;
	(*pPtasData)->syncStableStates = false;
	for(i = 0; i < gptpVar[domain_index].gptpDoVarP.portNumber;i++)
	{
		(*pPtasData)->selectedState[i+1] = gptpVar[domain_index].portState[i].portRole;
	}
	char   clockIdentify[CLOCK_IDENTITY_LENGTH] = {0}; //����
	memcpy(&(*pPtasData)->thisClock,clockIdentify,(sizeof(clockIdentify)));/*ʱ��Դ�̶�����*/
	(*pPtasData)->syncReceiptTimeout = gptpVar->gptpDoVarP.syncReceiptTimeout;/*N�γ�ʱΪ��ȫ��ʱ*/
	(*pPtasData)->syncReceiptTimeoutTimeInterval =gptpVar->gptpDoVarP.syncReceiptTimeout * (*pPtasData)->clockMasterSyncInterval.nsec/1000000;/*��ʪ��ʱ��*/
	return;
}
void md_entity_glb_init(GPTP_PDELAY_DATA **pGptpPdelayData,GPTP_DO_VAR *gptpVar)
{
	if(!*pGptpPdelayData){
		*pGptpPdelayData=malloc(sizeof(GPTP_PDELAY_DATA));
	}
	memset(*pGptpPdelayData, 0, sizeof(GPTP_PDELAY_DATA));
	{
		(*pGptpPdelayData)->currentLogPdelayReqInterval =gptpVar->gptpDoVarP.logPdelayReqInterval;
		(*pGptpPdelayData)->pdelayReqInterval.nsec =1*LOG_TO_SEC(gptpVar->gptpDoVarP.logPdelayReqInterval)*1000000000;

		(*pGptpPdelayData)->allowedLostResponses = gptpVar->gptpDoVarP.allowedLostResponse;
		(*pGptpPdelayData)->allowedFaults =  gptpVar->gptpDoVarP.allowedFaults;
		(*pGptpPdelayData)->neighborPropDelayThresh.nsec =10000;/*Ĭ��*/
		(*pGptpPdelayData)->neighborPropDelayMinLimit.nsec =0;
		(*pGptpPdelayData)->neiborRateRatio =1.0;
		(*pGptpPdelayData)->neighborPropDelay =0;
	}
	(*pGptpPdelayData)->pdelayReqTimeoutTime = 0;		//�˿ڼ���ģ�
	(*pGptpPdelayData)->reqSeqIdInit = (uint16_t)(0xFFFF);
	(*pGptpPdelayData)->reqSeqIdResp = (uint16_t)(0xFFFF);
	(*pGptpPdelayData)->reqSeqIdInitPre = 0xFFFF;
	(*pGptpPdelayData)->respSeqIdValid = false;
	return;
}

void pp_glb_init(GPTP_SYNC_DATA **pGptpSyncData,GPTP_DO_VAR *gptpVar,uint8_t portIndex)
{

	if(!(*pGptpSyncData)){
		*pGptpSyncData=(GPTP_SYNC_DATA *)malloc(sizeof(GPTP_SYNC_DATA));//
	}
	memset(*pGptpSyncData, 0, sizeof(GPTP_SYNC_DATA));
	(*pGptpSyncData)->asCapable = false;
	(*pGptpSyncData)->currentLogSyncInterval = gptpVar->gptpDoVarP.logSyncInterval;
	(*pGptpSyncData)->syncSeqId  =0xFFFF;  
	(*pGptpSyncData)->lastSyncSeqId =0xFFFF;
	(*pGptpSyncData)->syncSequenceValid=false;
	(*pGptpSyncData)->thisPort = portIndex+1;
	(*pGptpSyncData)->thisPortIndex = portIndex;
	return;
}

void gptpman_port_init(GPTP_MAIN_DATA *gpmand,GPTP_DO_VAR *gptpVar, uint8_t domain_index, uint8_t port_index)
{

	GPTP_SYNC_DOMAIN *tasd=&gpmand->pGptpSyncDomain[domain_index];/*��ȡ��id��Ӧ��ȫ�ֵ�ַ*/
	if(domain_index == 0)
	{
		md_entity_glb_init(&tasd->pGptpPortData[port_index].pGptpPdelayData,gptpVar);  /*������·�ӳٲ�����*/
	}
	pp_glb_init(&tasd->pGptpPortData[port_index].pGptpSyncData,&gptpVar[domain_index], port_index);

	return ;
}

void gptp_domain_init(GPTP_MAIN_DATA* gptpMainData,GPTP_DO_VAR *gptpVar,uint8_t domain_index )
{
	uint32_t i = 0;

	ptas_glb_init(&gptpMainData->pGptpSyncDomain[domain_index].pPtasData,gptpVar,domain_index);
	for(i = 0;i< gptpVar[domain_index].gptpDoVarP.portNumber ;i++)
	{
		gptpman_port_init(gptpMainData,gptpVar,domain_index,i);  /*port index ��0��ʼ��*/
	}
	return;
}


int TSN_gptp_init(ES_CFG_TSN *tsnCfg)
{

	uint8_t maxdomainNum = (uint8_t)tsnCfg->maxDomainNumber;
	uint8_t maxPortNumDo = 0;
	uint32_t i = 0;
	if(tsnCfg == NULL)
	{
		printf("TSN_gptp_init tsnCfg:%p NULL\n", tsnCfg);
		return GPTP_P_NULL;
	}
	else
	{
		/*无需处理*/
	}

	GPTP_DO_VAR *gptpVar = (GPTP_DO_VAR *) tsnCfg->gptpDoVar;
	printf("TSN_gptp_init max_domains:%d  \n", maxdomainNum);
	if(maxdomainNum == 0 || maxdomainNum > MAX_PTP_DOMAIN)
	{
		return GPTP_SUCCESS;
	}
	else
	{
		/*无需处理*/
	}
	gptpMainData = ( GPTP_MAIN_DATA*) malloc(sizeof(GPTP_MAIN_DATA));
	memset(gptpMainData,0x0,sizeof(GPTP_MAIN_DATA));
	GPTPMAIN->GMRateCurmulate = 1.0;
	gptpMainData->pGptpVar =(GPTP_DO_VAR*) malloc(maxdomainNum*sizeof(GPTP_DO_VAR));
	memcpy(gptpMainData->pGptpVar, gptpVar,maxdomainNum*sizeof(GPTP_DO_VAR));
	gptpMainData->pGptpSyncDomain  = (GPTP_SYNC_DOMAIN*)malloc(maxdomainNum*sizeof(GPTP_SYNC_DOMAIN));  
	memset(gptpMainData->pGptpSyncDomain,0x0,maxdomainNum*sizeof(GPTP_SYNC_DOMAIN));
	gptpMainData->max_domains = maxdomainNum;

	for(i = 0;i < maxdomainNum;i++ )
	{
		maxPortNumDo = gptpVar[i].gptpDoVarP.portNumber; //
		gptpMainData->pGptpSyncDomain[i].pGptpPortData  = (GPTP_PORT_DATA  *)malloc(maxPortNumDo*sizeof(GPTP_PORT_DATA));
		memset(gptpMainData->pGptpSyncDomain[i].pGptpPortData, 0, maxPortNumDo * sizeof(GPTP_PORT_DATA));
		//
		gptpMainData->pGptpSyncDomain[i].pPtasData=  malloc(sizeof(PTAS_DATA));
		memset(gptpMainData->pGptpSyncDomain[i].pPtasData, 0, sizeof(PTAS_DATA));
		gptp_domain_init(gptpMainData,gptpVar,i);
		//wait master to start up
		if(GPTPMAIN_TIMAWARE_SYSTEM(i)->gPtpDevRole == BKMaster) 
		{
			OS_DELAY(GPTPMAIN_TIMAWARE_SYSTEM(i)->syncReceiptTimeoutTimeInterval);
		}
		else
		{
			/*无需处理*/
		}
	}


	
	int32_t ret = os_task_spawn((int8_t *)"TSNGPTP_615",(osfunction)gptp_main_thread,2*1024*1024,48);

	if(ret != OS_SUCCESS)
	{
		printf("gptp_main_thread ret%d\n",ret);
		return GPTP_TASK_INIT_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	printf("success to start  gptp_main_thread task\n");

	return GPTP_SUCCESS;
}



void md_followup_information_tlv_compose(MDFollowUpInformationTLV *tlv,
					 double rateRatio, uint16_t gmTimeBaseIndicator,
					 ScaledNs lastGmPhaseChange, double lastGmFreqChange)
{
	// 11.4.4.3 Follow_Up information TLV
	tlv->tlvType_ns = tsn_btol_16(0x3);
	tlv->lengthField_ns = tsn_btol_16(28);  /*0x1c*/
	tlv->organizationId[0] = 0x00;
	tlv->organizationId[1] = 0x80;
	tlv->organizationId[2] = 0xC2;
	tlv->organizationSubType[0] = 0;
	tlv->organizationSubType[1] = 0;
	tlv->organizationSubType[2] = 1;
#if 1
	tlv->cumulativeScaledRateOffset = tsn_btol_32((int32_t)ldexp((rateRatio - 1.0), 41));
	tlv->gmTimeBaseIndicator = tsn_btol_16(gmTimeBaseIndicator);
	tlv->lastGmPhaseChange.nsecMsb = tsn_btol_16(lastGmPhaseChange.nsecMsb);
	tlv->lastGmPhaseChange.nsecLsb = tsn_btol_64((uint64_t)lastGmPhaseChange.nsec);
	tlv->lastGmPhaseChange.subns =tsn_btol_16 (lastGmPhaseChange.subns);
	tlv->scaledLastGmFreqChange = tsn_btol_32((int32_t)ldexp(lastGmFreqChange, 41));
#endif
}
#define RCVD_MDSYNC_PTR(x)  ((MDPTPMsgFollowUp *)(&GPTPMAIN_TIMAWARE_SYSTEM(x)->bufferFollowUp))

static int set_FollowUp_tx_FollowUp(MDPTPMsgFollowUp *pFollowUp,uint16_t syncSeqId,uint8_t doIndex ,uint8_t portIndex)
{
//	PTPMsgHeader head;
	int32_t res;
	PortIdentity  portId;
	uint64_t syncTsLocal = GPTPMAIN_PER_PORT_GLOBAL(doIndex,portIndex)->syncTimeStamp64;
	double neiborDomainRate = GPTPMAIN->GMRateCurmulate;  //
	memset(pFollowUp, 0, sizeof(MDPTPMsgFollowUp));
	memcpy(portId.clockIdentity, GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->thisClock, sizeof(ClockIdentity));
	portId.portNumber = (portIndex+1);
	md_header_compose((uint8_t *)pFollowUp,doIndex, FOLLOW_UP, sizeof(MDPTPMsgFollowUp),
			portId.clockIdentity, portIndex+1,syncSeqId,  GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->clockMasterLogSyncInterval);

	if(GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->gPtpDevRole == Master || GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->gPtpDevRole == BKMaster )
	{

		pFollowUp->head.correctionField = 0;
		pFollowUp->preciseOriginTimestamp.secondMsb = tsn_btol_16((uint16_t)(((syncTsLocal/1000000000)>>32)&0xFFFF));
		pFollowUp->preciseOriginTimestamp.secondLsb =tsn_btol_32((uint32_t)((syncTsLocal/1000000000)&0xFFFFFFFF));
		pFollowUp->preciseOriginTimestamp.nanoseconds =tsn_btol_32((uint32_t)((syncTsLocal%1000000000)&0xFFFFFFFF));
	}
	else if(GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->selectedState[portIndex+1] == MasterPort)
	{
		pFollowUp->head.correctionField = (RCVD_MDSYNC_PTR (doIndex)->head.correctionField)>>16;
		pFollowUp->head.correctionField += (uint64_t)(GPTPMAIN_PER_PORT_GLOBAL(doIndex,portIndex)->localTimeStamp64_out - GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->upstreamTxTime);
		pFollowUp->preciseOriginTimestamp.secondMsb =(RCVD_MDSYNC_PTR (doIndex)->preciseOriginTimestamp.secondMsb);
		pFollowUp->preciseOriginTimestamp.secondLsb =(RCVD_MDSYNC_PTR (doIndex)->preciseOriginTimestamp.secondLsb);
		pFollowUp->preciseOriginTimestamp.nanoseconds =( RCVD_MDSYNC_PTR (doIndex)->preciseOriginTimestamp.nanoseconds);

	}
	else
	{
		/*无需处理*/
	}
	pFollowUp->head.correctionField = pFollowUp->head.correctionField<<16;
	pFollowUp->head.correctionField =tsn_btol_64(pFollowUp->head.correctionField);
	ScaledNs lastGmPhaseChange ;
	bzero((void*)&lastGmPhaseChange,sizeof(ScaledNs));
	md_followup_information_tlv_compose(&pFollowUp->FUpInfoTLV,
			neiborDomainRate,
					    0,
					    lastGmPhaseChange,
					    0.0);
	res = send_gptp_frame(FOLLOW_UP,(uint8_t*)pFollowUp,sizeof(MDPTPMsgFollowUp),portIndex);
	return res;
}


void set_Pdelay_Resp_FollowUp(MDPTPMsgPdelayRespFollowUp *pPdelayRespFL,uint16_t seqId,MDPortIdentity *requestingPortIdentity,uint8_t doIndex,uint8_t portIndex)
{
	md_header_compose((uint8_t *)pPdelayRespFL,0, PDELAY_RESP_FOLLOW_UP, sizeof(MDPTPMsgPdelayRespFollowUp),
			GPTPMAIN_TIMAWARE_SYSTEM(0)->thisClock, portIndex+1,seqId, gptpMainData->pGptpSyncDomain[0].pGptpPortData[portIndex].pGptpPdelayData->currentLogPdelayReqInterval);
	pPdelayRespFL->requestOriginTimestamp.secondLsb=tsn_btol_32((uint32_t)(GPTPMAIN_PER_PORT_MD(0,portIndex)->t3TsResp/1000000000));
	pPdelayRespFL->requestOriginTimestamp.nanoseconds=tsn_btol_32((uint32_t)(GPTPMAIN_PER_PORT_MD(0,portIndex)->t3TsResp%1000000000));
	memcpy(&pPdelayRespFL->requestingPortIdentity,requestingPortIdentity,sizeof(MDPortIdentity));
	return;
}

void sync_txts_process(MDPTPMsgFollowUp *pFollowUp ,event_data_recv_t *ed)
{
	if(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->selectedState[(ed->portid+1)]!=MasterPort)
	{
		return; 
	}
	else
	{
		/*无需处理*/
	}
	if(GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncSeqId != ed->seqid)//�ǲ����Ҹոշ��ͳ�ȥ�ı��ġ����ǵĻ�����
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncTimeStamp64 = ed->ts64_sysclk;
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->localTimeStamp64_out = ed->ts64;

	set_FollowUp_tx_FollowUp(pFollowUp,ed->seqid,ed->domain,ed->portid);
	return;
}
void req_txts_process(event_data_recv_t *ed)
{
	if(GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInit != ed->seqid)
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->t1TsInit = ed->ts64;
	return;
}
void resp_txts_process(MDPTPMsgPdelayRespFollowUp* pPdelayRespFL,MDPTPMsgPdelayResp*pPdelayResp,event_data_recv_t *ed)
{
	if(GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdResp != ed->seqid)
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->t3TsResp = ed->ts64;
	set_Pdelay_Resp_FollowUp(pPdelayRespFL,ed->seqid,(MDPortIdentity*)&pPdelayResp->requestingPortIdentity.clockIdentity,ed->domain,ed->portid);
	send_gptp_frame(PDELAY_RESP_FOLLOW_UP,(uint8_t*)pPdelayRespFL,sizeof(MDPTPMsgFollowUp),ed->portid);
	return;
}

void gptpnet_cb_txts(GPTP_MAIN_DATA *gpmand,
		event_data_recv_t *ed)
{
	uint8_t buffer[MAX_PTP_FRAME_SIZE];
	if(ed->domain >= gpmand->max_domains)
	{
		printf("gptpnet_cb_txts domain error \n");
	}
	switch(ed->msgtype)
	{
		case SYNC:
			sync_txts_process((MDPTPMsgFollowUp*) buffer,ed);
			break;
		case PDELAY_REQ:
			req_txts_process(ed);
			break;
		case PDELAY_RESP:
			resp_txts_process((MDPTPMsgPdelayRespFollowUp*)buffer,(MDPTPMsgPdelayResp*)ed->recbptr,ed);
			break;
		case FOLLOW_UP://FOLLOW_UP PDELAY_RESP_FOLLOW_UP ANNOUNCE default 分支共用无需处理
		case PDELAY_RESP_FOLLOW_UP://FOLLOW_UP PDELAY_RESP_FOLLOW_UP ANNOUNCE default 分支共用无需处理
		case ANNOUNCE://FOLLOW_UP PDELAY_RESP_FOLLOW_UP ANNOUNCE default 分支共用无需处理
		default://FOLLOW_UP PDELAY_RESP_FOLLOW_UP ANNOUNCE default 分支共用无需处理
			break;
	}
	return;
}


void set_pdelay_resp(MDPTPMsgPdelayResp *pPdelayResp,uint16_t seqId,MDPortIdentity *requestingPortIdentity,uint8_t doIndex,uint8_t portIndex)
{


	md_header_compose((uint8_t*)pPdelayResp,doIndex, PDELAY_RESP, sizeof(MDPTPMsgPdelayResp),
			GPTPMAIN_TIMAWARE_SYSTEM(0)->thisClock,  portIndex+1,seqId,GPTPMAIN_PER_PORT_MD(0,portIndex)->currentLogPdelayReqInterval);
	pPdelayResp->requestReceiptTimestamp.secondLsb=tsn_btol_32((uint32_t)(GPTPMAIN_PER_PORT_MD(0,portIndex)->t2TsResp/1000000000));
	pPdelayResp->requestReceiptTimestamp.nanoseconds=tsn_btol_32((uint32_t)(GPTPMAIN_PER_PORT_MD(0,portIndex)->t2TsResp%1000000000));
	memcpy(&pPdelayResp->requestingPortIdentity,requestingPortIdentity,sizeof(MDPortIdentity));
	return ;
}

double compute_pdelay_rateratio(uint64_t t3,uint64_t t3_pre,uint64_t t4,uint64_t t4_pre,double oldRateRatio,uint8_t portIndex)
{
	uint64_t dt1, dt2;
	uint64_t maxd, mind;
	double pDelayRateRatio = 1.0;

	if((t3 > t3_pre)  && (t4 >t4_pre) )
	{
		dt1=t3 - t3_pre;  //
		dt2=t4 - t4_pre;  //

		mind=GPTPMAIN_PER_PORT_MD(0,portIndex)->pdelayReqInterval.nsec / 2;
		maxd=GPTPMAIN_PER_PORT_MD(0,portIndex)->pdelayReqInterval.nsec + mind;
		if(dt1 > mind && dt1 < maxd && dt2 > mind && dt2 < maxd)
		{
			pDelayRateRatio = ((double)(t3-t3_pre))/(t4-t4_pre);
			return (double)(oldRateRatio+pDelayRateRatio)/2;
		}
		else
		{
			printf("### gptp peer delay response sm->t3ts64 %lld portindex %d 超周期限� \n",t3,portIndex);
		}


	}
	else
	{
			printf("### gptp peer delay %d 时间回滚出现\n",portIndex);
	}
	return (double)(oldRateRatio);
}

uint32_t compute_prop_time(	uint64_t t1,uint64_t t2,uint64_t t3,uint64_t t4,double neiborRate)
{
	int64_t rts;
	rts = ( neiborRate*(int64_t)(t4 - t1) - (int64_t)(t3 - t2) )/2;
	if( rts < 0 )
	{
		rts = 0;
	}
	else if(rts >  GPTPMAIN_PER_PORT_MD(0,0)->neighborPropDelayThresh.nsec )
	{
		rts = 0;
	}
	else
	{
		/*无需处理*/
	}
	return (uint32_t)rts;
}

void sync_recv_process(event_data_recv_t* ed)
{
	if(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->selectedState[(ed->portid+1)]!=SlavePort)
	{
		return; 
	}
	GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncSequenceValid =false;
	if((GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->lastSyncSeqId+1) != ed->seqid )
	{
		GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->lastSyncSeqId = ed->seqid;
		return; 
	}
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->lastSyncSeqId = ed->seqid;
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncSeqId = ed->seqid;
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncTimeStamp64 = ed->ts64_sysclk;
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->localTimeStamp64_in = ed->ts64;
	return;
}
void req_recv_process(MDPTPMsgPdelayResp *pPdelayResp,MDPTPMsgPdelayReq*pPdelayReq ,event_data_recv_t* ed)
{
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdResp =ed->seqid;
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->t2TsResp = ed->ts64;
	set_pdelay_resp(pPdelayResp,ed->seqid,&pPdelayReq->head.sourcePortIdentity,0,ed->portid);
	send_gptp_frame(PDELAY_RESP,(uint8_t*)pPdelayResp,sizeof(MDPTPMsgPdelayResp),ed->portid);
	return;
}
void resp_recv_process(MDPTPMsgPdelayResp *pPdelayResp, event_data_recv_t* ed)
{
	if(GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInit != ed->seqid)
	{
		return ;
	}
	else
	{
		/*无需处理*/
	}
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->t2TsInit =(uint64_t)tsn_btol_32(pPdelayResp->requestReceiptTimestamp.secondLsb)*1000000000 + (uint64_t)tsn_btol_32(pPdelayResp->requestReceiptTimestamp.nanoseconds);
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->t4TsInit = ed->ts64;
	GPTPMAIN_PER_PORT_MD(0,ed->portid)->respSeqIdValid = true;
	return;
}

void flup_recv_process(MDPTPMsgSync*pSync,MDPTPMsgFollowUp *pFollowUp, event_data_recv_t* ed)
{
	uint64_t originTimeStamp_s =0;
	uint64_t originTimeStamp_ns = 0;
	uint64_t correctionField =  0;
	uint32_t neighborPropDelay = 0;
	uint8_t i = 0;
	double  rateCulmulate =0;
	double  naborRateRatio = 0;
	if(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->selectedState[(ed->portid+1)]!=SlavePort)
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	if(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncSequenceValid) //
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	originTimeStamp_s =(uint64_t)tsn_btol_32( pFollowUp->preciseOriginTimestamp.secondLsb);
	originTimeStamp_ns = (uint64_t)tsn_btol_32( pFollowUp->preciseOriginTimestamp.nanoseconds);
	correctionField =  tsn_btol_64( pFollowUp->head.correctionField)>>16;
	neighborPropDelay = GPTPMAIN_PER_PORT_MD(0,ed->portid)->neighborPropDelay;//
	rateCulmulate = 1.0 +ldexp((int32_t)tsn_btol_32(pFollowUp->FUpInfoTLV.cumulativeScaledRateOffset),-41);
	naborRateRatio =GPTPMAIN_PER_PORT_MD(0,ed->portid)->neiborRateRatio;
	rateCulmulate = GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->rateCurmulate = rateCulmulate + naborRateRatio - 1;
	if(GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncSeqId != ed->seqid)
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	uint64_t nsec=(((uint64_t)originTimeStamp_s) * UB_SEC_NS) + (uint64_t)originTimeStamp_ns + correctionField;
	nsec += (uint64_t)(neighborPropDelay * (rateCulmulate / naborRateRatio)) ;
	GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncTimeStamp64_master = nsec;
#if 1
	GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncTimeStamp64 = GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncTimeStamp64;
	GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncTimeStamp64_master =GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncTimeStamp64_master;
	if(!GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncSequenceValid )
	{
		GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->syncSequenceValid = true;
	}
	else
	{
		/*无需处理*/
	}
	GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->upstreamTxTime = (GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->localTimeStamp64_in -((double)neighborPropDelay/naborRateRatio) );
	memcpy(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->bufferFollowUp,pFollowUp,sizeof(MDPTPMsgFollowUp));
#if 1
	for(i = 0 ; i <GPTPMAIN->pGptpVar[ed->domain].gptpDoVarP.portNumber ;i++)
	{
		if(GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->selectedState[i+1]==MasterPort)
		{
			GPTPMAIN_PER_PORT_GLOBAL(ed->domain,i)->syncSeqId = GPTPMAIN_PER_PORT_GLOBAL(ed->domain,ed->portid)->syncSeqId;
			md_header_compose((uint8_t*)pSync, ed->domain, SYNC, sizeof(MDPTPMsgSync),GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->thisClock,
					i+1,GPTPMAIN_PER_PORT_GLOBAL(ed->domain,i)->syncSeqId,GPTPMAIN_TIMAWARE_SYSTEM(ed->domain)->clockMasterLogSyncInterval);
			send_gptp_frame(SYNC,(uint8_t*)pSync,sizeof(MDPTPMsgSync),i);
		}
		else
		{
			/*无需处理*/
		}
	}
#endif
#endif
	return;
}
void resp_flup_recv_process(MDPTPMsgPdelayRespFollowUp *pPdelayRespFL,event_data_recv_t* ed)
{
	uint64_t t1;
	uint64_t t2;
	uint64_t t3;
	uint64_t t4;
	uint64_t t3_pre;
	uint64_t t4_pre;
	if(GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInit != ed->seqid)
	{
		return ;
	}

	t3_pre =GPTPMAIN_PER_PORT_MD(0,ed->portid)->t3TsInitPre;
	t4_pre =GPTPMAIN_PER_PORT_MD(0,ed->portid)->t4TsInitPre;
	if(GPTPMAIN_PER_PORT_MD(0,ed->portid)->respSeqIdValid == true)
	{
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->t3TsInit = (uint64_t)tsn_btol_32(pPdelayRespFL->requestOriginTimestamp.secondLsb)*1000000000 + (uint64_t)tsn_btol_32(pPdelayRespFL->requestOriginTimestamp.nanoseconds);
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->respSeqIdValid =false;
		t1 =GPTPMAIN_PER_PORT_MD(0,ed->portid)->t1TsInit;
		t2 =GPTPMAIN_PER_PORT_MD(0,ed->portid)->t2TsInit;
		t3 = GPTPMAIN_PER_PORT_MD(0,ed->portid)->t3TsInit;
		t4 =GPTPMAIN_PER_PORT_MD(0,ed->portid)->t4TsInit;
		if((GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInitPre+1)
				== GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInit)
		{
			GPTPMAIN_PER_PORT_MD(0,ed->portid)->neiborRateRatio= compute_pdelay_rateratio(t3,t3_pre,t4,t4_pre,GPTPMAIN_PER_PORT_MD(0,ed->portid)->neiborRateRatio,ed->portid);
		}
		else
		{
			/*无需处理*/
		}
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->neighborPropDelay = compute_prop_time(t1,t2,t3,t4,GPTPMAIN_PER_PORT_MD(0,ed->portid)->neiborRateRatio);
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->t1TsInitPre = t1;
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->t2TsInitPre =t2;
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->t3TsInitPre =t3;
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->t4TsInitPre = t4;
		GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInitPre  = GPTPMAIN_PER_PORT_MD(0,ed->portid)->reqSeqIdInit;
	}
	else
	{
		/*无需处理*/
	}
	return;
}

void gptpnet_cb_recv(GPTP_MAIN_DATA *gpmand,
			  event_data_recv_t *ed)
{
	uint8_t buffer[MAX_PTP_FRAME_SIZE];
	if(ed->domain >= gpmand->max_domains)
	{
		return;
	}
	else
	{
		/*无需处理*/
	}
	switch(ed->msgtype)
	{
		case SYNC:
			sync_recv_process(ed);
			break;
		case PDELAY_REQ:
			req_recv_process((MDPTPMsgPdelayResp*) buffer,(MDPTPMsgPdelayReq*)ed->recbptr,ed);
			break;
		case PDELAY_RESP:
			resp_recv_process((MDPTPMsgPdelayResp*) ed->recbptr,ed);
			break;
		case FOLLOW_UP:
			flup_recv_process((MDPTPMsgSync *)buffer,(MDPTPMsgFollowUp*)ed->recbptr,ed); //�����SC���ǿ�����Ҫת����
			break;
		case PDELAY_RESP_FOLLOW_UP:
			resp_flup_recv_process((MDPTPMsgPdelayRespFollowUp*)ed->recbptr,ed);
			break;
		case ANNOUNCE:
		case SIGNALING:
		default:
			return ;
	}
	return ;
}

BOOL get_sync_stable_do(uint8_t domainId)   
{
	if(GPTPMAIN_TIMAWARE_SYSTEM(domainId)->gPtpDevRole == Master ||GPTPMAIN_TIMAWARE_SYSTEM(domainId)->gPtpDevRole == BKMaster )
	{
		return true;
	}
	else
	{
		/*无需处理*/
	}
	return GPTPMAIN_TIMAWARE_SYSTEM(domainId)->syncStableStates;
}

int32_t get_sync_stable_ok() 
{
	int32_t doIndex = 0;
	if(GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->gPtpDevRole == Master)
	{
		if(true ==GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->syncStableStates)
		{
			return GPTP_SUCCESS;
		}
		else
		{
			/*无需处理*/
		}
	}
	else if(GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->gPtpDevRole == BKMaster)
	{
		if(true ==GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->syncStableStates)
		{
			return GPTP_SUCCESS;
		}
		else
		{
			/*无需处理*/
		}
	}
	else
	{
		for(doIndex = 0 ; doIndex < gptpMainData->max_domains; doIndex++)
		{
			if(true ==GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncStableStates)
			{
				return GPTP_SUCCESS;
			}
			else
			{
				/*无需处理*/
			}
		}
	}
	return GPTP_SYNC_ERROR;
}


BOOL get_gm_alive(uint8_t domainId)   /*���ó�ʱ�򲻳�ʱ�ж�*/
{
	return GPTPMAIN_TIMAWARE_SYSTEM(domainId)->MOrBkMAliveState;
}

#define INTERVAL_2S   2000000000
#define SYNC_THRESH   100
#define SYNC_STABLE_CNT_THRESH   10
void system_sync_sync(uint64_t cts64)
{
	uint32_t doIndex = 0;
	static uint32_t curSyncDoIndex = 0;
	BOOL syncFlag = 0;//
	static uint32_t cts32Ms[MAX_PTP_DOMAIN] = {0,0};
	static uint32_t cts32MsPre[MAX_PTP_DOMAIN] = {0,0};
	static uint32_t stableCnt[MAX_PTP_DOMAIN] = {0,0};
	uint64_t syncTsLocal = 0;
	uint64_t syncTsMaster = 0;
	double rateCurmulate = 1.0;
	uint64_t slaveOffset = 0;  //
	int32_t slaveOffset32 = 0; //
	static uint32_t MaterAliveTImer = 0;  //

	cts32Ms[0] = cts64;
	cts32Ms[1] = cts64;
	if(gptpMainData->max_domains == 1)   //
	{
		if(GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->gPtpDevRole == Master )  //
		{
			GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined = true;
		}
		else
		{
			GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined = false;
		}
	}
	else if(gptpMainData->max_domains == MAX_PTP_DOMAIN && (GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->gPtpDevRole == Master))  //
	{
		if(GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined ==false)  //
		{
			if(MaterAliveTImer == 0)
			{
				MaterAliveTImer = cts64 +GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->syncReceiptTimeoutTimeInterval;  //
			}
			else if(cts64 > MaterAliveTImer)  //
			{
				if(get_gm_alive(BKMASTER_PTP_DO) )   //
				{
					if(get_sync_stable_do(BKMASTER_PTP_DO))  //
					{
						GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined =true;
					}
					else
					{
						GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined =false;
					}
				}
				else  //
				{
					GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined =true;
				}

			}
		}
		else
		{
//				//todo 
//				if(fabs(GPTPMAIN->GMRateCurmulate - 1.0)  >  0.00001 )  //
//				{
//
//					if(GPTPMAIN->GMRateCurmulate >1.0)
//					{
//						GPTPMAIN->GMRateCurmulate = GPTPMAIN->GMRateCurmulate - 0.000001;
//					}
//					else
//					{
//						GPTPMAIN->GMRateCurmulate = GPTPMAIN->GMRateCurmulate + 0.000001;
//					}
//					syncClockTickCor(GPTPMAIN->GMRateCurmulate);
//				}
		}
	}
	else if(gptpMainData->max_domains == MAX_PTP_DOMAIN && (GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->gPtpDevRole == BKMaster))
	{
		if(MaterAliveTImer == 0)
		{
			MaterAliveTImer = cts64 +GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->syncReceiptTimeoutTimeInterval;  //
		}
		else if(cts64 > MaterAliveTImer)// wait time to judge if gm is alive
		{
			if(get_gm_alive(MASTER_PTP_DO))
			{
				if(get_sync_stable_do(MASTER_PTP_DO))
				{
					GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->MasterDetermined =true;
				}
				else
				{
					GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->MasterDetermined =false;
				}
			}
			else
			{
				GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->MasterDetermined =true;
			}
		}
	}
	else
	{
		/*无需处理*/
	}

	for(doIndex = 0 ; doIndex < gptpMainData->max_domains; doIndex++)
	{
		if(cts32Ms[doIndex] - cts32MsPre[doIndex] > (GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncReceiptTimeoutTimeInterval) )
		{
			GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->MOrBkMAliveState =false;//
			GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncStableStates = false;
			stableCnt[doIndex] = 0;
		}
		if(!GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncSequenceValid)  //seq valid  sync followup recv match OK
		{
			continue;
		}
		cts32MsPre[doIndex] =cts32Ms[doIndex];
		GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->MOrBkMAliveState =true;
		//
		if (gptpMainData->max_domains == MAX_PTP_DOMAIN)
		{
			if( (GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->gPtpDevRole == Master) && (GPTPMAIN_TIMAWARE_SYSTEM(MASTER_PTP_DO)->MasterDetermined==false)) //master
			{
				if(doIndex == BKMASTER_PTP_DO)//
				{
					GPTPMAIN->GMRateCurmulate =GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->rateCurmulate;
					syncFlag = 1;//
				}
				else
				{
					/*无需处理*/
				}
			}
			else if((GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->gPtpDevRole == BKMaster) && (GPTPMAIN_TIMAWARE_SYSTEM(BKMASTER_PTP_DO)->MasterDetermined==false)) //BKmaster
			{
				if(doIndex ==MASTER_PTP_DO ) //
				{
					syncFlag =1;
					GPTPMAIN->GMRateCurmulate =GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->rateCurmulate;
				}
				else
				{
					/*无需处理*/
				}
			}
			else//֧
			{
				if((doIndex == curSyncDoIndex) &&  get_gm_alive(curSyncDoIndex)==true)
				{
					syncFlag = 1;
					curSyncDoIndex =  doIndex;
				}
				else if( (doIndex !=curSyncDoIndex)&& (get_gm_alive(curSyncDoIndex)==false) )
				{
					syncFlag = 1;
					curSyncDoIndex =  doIndex;
				}
				else
				{
					syncFlag = 0;
				}
				GPTPMAIN->GMRateCurmulate =GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->rateCurmulate;
			}
		}
		else //
		{
			if(get_gm_alive(MASTER_PTP_DO) == true  && (  MASTER_PTP_DO ==doIndex))
			{
				syncFlag =1;//ֻ
				GPTPMAIN->GMRateCurmulate =GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->rateCurmulate;
			}
			else
			{
				/*无需处理*/
			}
		}
		//
		syncTsLocal = GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncTimeStamp64;
		syncTsMaster =GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncTimeStamp64_master;
		rateCurmulate =GPTPMAIN->GMRateCurmulate;
		if(syncTsLocal > syncTsMaster)
		{
			slaveOffset =syncTsLocal -syncTsMaster;
		}
		else
		{
			slaveOffset =syncTsMaster -syncTsLocal;
		}
		if(syncFlag == 1)
		{
			syncFlag = 0;
			slaveOffset32 =  (int32_t)(syncTsMaster - syncTsLocal);
			GPTPMAIN->slaveOffset32 = slaveOffset32;
			GPTPMAIN->slaveOffset = slaveOffset;
			if(slaveOffset > INTERVAL_2S)  //
			{
				uint32_t syn_clk_s = ((uint32_t)(syncTsMaster / 1000000000));
				uint32_t syn_clk_ns =  ((uint32_t)(syncTsMaster  % 1000000000));  /**/
				sync_time_set(syn_clk_s,syn_clk_ns);
				qbv_basetime_updatefun(syncTsMaster);  
			}
			else
			{
				sync_offset_set(slaveOffset32);
				sync_tick_set(rateCurmulate);
			}
		}
		else
		{
			/*无需处理*/
		}
		if(slaveOffset < SYNC_THRESH)
		{
			stableCnt[doIndex]++;
		}
		else
		{
			stableCnt[doIndex] = 0;
		}
		if (stableCnt[doIndex] > SYNC_STABLE_CNT_THRESH)
		{
			GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncStableStates = true;
			if(GPTPMAIN->max_domains == MAX_PTP_DOMAIN)
			{
				GPTPMAIN_TIMAWARE_SYSTEM((doIndex+1)%MAX_PTP_DOMAIN)->syncStableStates = false;
			}
			else
			{
				/*无需处理*/
			}
		}
		else
		{
			GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncStableStates = false;
		}
		GPTPMAIN_TIMAWARE_SYSTEM(doIndex)->syncSequenceValid = false;  
	}
	return;
}

void sync_main(uint64_t cts64)
{
	int32_t i = 0,j=0;
	uint8_t ptpSendBuff[MAX_PTP_FRAME_SIZE];
	MDPTPMsgSync * pSyncMsg= (MDPTPMsgSync*)ptpSendBuff;
	int32_t retval;
	for(i = 0; i< gptpMainData->max_domains ;i++ )
	{
		if( cts64 < GPTPMAIN_TIMAWARE_SYSTEM(i)->syncSendTimeoutTime ) //ms
		{
			continue;
		}
		else
		{
			/*无需处理*/
		}
		GPTPMAIN_TIMAWARE_SYSTEM(i)->syncSendTimeoutTime = (uint32_t)cts64 + (uint32_t)(GPTPMAIN_TIMAWARE_SYSTEM(i)->clockMasterSyncInterval.nsec/1000000)-1; //���ڿ���
		if(!GPTPMAIN_TIMAWARE_SYSTEM(i)->MasterDetermined)  //
		{
			continue ;
		}
		else
		{
			/*无需处理*/
		}
		if(GPTPMAIN_TIMAWARE_SYSTEM(i)->gPtpDevRole == Master ||(GPTPMAIN_TIMAWARE_SYSTEM(i)->gPtpDevRole == BKMaster) )
		{
			GPTPMAIN_TIMAWARE_SYSTEM(i)->sendSyncSeqID++;//
			for(j=0;j < gptpMainData->pGptpVar[i].gptpDoVarP.portNumber ;j++)  //
			{

				if(GPTPMAIN_TIMAWARE_SYSTEM(i)->selectedState[j+1] == MasterPort)
				{
					GPTPMAIN_PER_PORT_GLOBAL(i,j)->syncSeqId=GPTPMAIN_TIMAWARE_SYSTEM(i)->sendSyncSeqID;
					md_header_compose((uint8_t*)pSyncMsg, i, SYNC, sizeof(MDPTPMsgSync),GPTPMAIN_TIMAWARE_SYSTEM(i)->thisClock,
							j+1,GPTPMAIN_PER_PORT_GLOBAL(i,j)->syncSeqId,GPTPMAIN_TIMAWARE_SYSTEM(i)->clockMasterLogSyncInterval);
					retval = send_gptp_frame(SYNC,(uint8_t*)pSyncMsg,sizeof(MDPTPMsgSync),j);
					if(retval != 0)
					{
						printf("send sync ptp error \n");
					}
					else
					{
						/*无需处理*/
					}
				}
				else
				{
					/*无需处理*/
				}
			}
		}
		else
		{
			/*无需处理*/
		}
	}
	return;
}
void pDelay_main(uint64_t cts64)
{
	int32_t i = 0;
	int32_t retval;
	uint8_t ptpSendBuff[MAX_PTP_FRAME_SIZE];
	MDPTPMsgPdelayReq *pDelayReq = (MDPTPMsgPdelayReq*)ptpSendBuff;
	for(i = 0; i < gptpMainData->pGptpVar->gptpDoVarP.portNumber ;i++)  
	{
		if( cts64 < GPTPMAIN_PER_PORT_MD(0,i)->pdelayReqTimeoutTime )
		{
			continue;
		}
		else
		{
			/*无需处理*/
		}
		GPTPMAIN_PER_PORT_MD(0,i)->pdelayReqTimeoutTime = cts64 + GPTPMAIN_PER_PORT_MD(0,i)->pdelayReqInterval.nsec/1000000; //ms

		GPTPMAIN_PER_PORT_MD(0,i)->reqSeqIdInit++;
		md_header_compose((uint8_t *)pDelayReq,0, PDELAY_REQ, sizeof(MDPTPMsgPdelayReq),gptpMainData->pGptpSyncDomain->pPtasData->thisClock,i+1,
				GPTPMAIN_PER_PORT_MD(0,i)->reqSeqIdInit,GPTPMAIN_PER_PORT_MD(0,i)->currentLogPdelayReqInterval);
		GPTPMAIN_PER_PORT_MD(0,i)->respSeqIdValid = false; 
		retval = send_gptp_frame(PDELAY_REQ,(uint8_t*)pDelayReq,sizeof(MDPTPMsgPdelayReq),i);
	}
	return;
}

void gptp_main_thread(void)
{
	int32_t retval =0;
	event_data_recv_t ed;
	uint64_t cts64 = 0;
	uint8_t ptpMsgBuff[MAX_PTP_FRAME_SIZE];
	ed.recbptr = ptpMsgBuff;
	while(1)
	{
		retval= 0;
		OS_DELAY(5); 
		if(OS_SUCCESS != OS_TICK_GET(cts64))
		{
			printf("/n => system time get error !! ? /n");
			continue;
		}
		sync_main(cts64);
		pDelay_main(cts64);
		while(retval == 0)
		{
			retval = get_gptp_frame(ed.recbptr,&ed.ts64,&ed.ts64_sysclk, &ed.msgtype, &ed.seqid,&ed.msgDir,&ed.portid,&ed.domain);
			if(retval == 0)
			{
				if(ed.msgDir == PTP_TX_BACK_MSG_TYPE)
				{
					gptpnet_cb_txts(gptpMainData,&ed);
				}
				else
				{
					gptpnet_cb_recv(gptpMainData,&ed);
				}
				
			}
			else if(retval == SW_REG_EMPTY_ERROR)
			{
				break;
			}
			else
			{
				retval = 0;
			}
		}
		system_sync_sync(cts64);//
	}
	return;
}

int32_t get_sync_info(int32_t domain)   /*from 0*/
{
	printf("===sync info=== \n");
	if(gptpMainData->pGptpVar[domain].gptpDoVarP.gmrole == Master )
	{

		printf("---sync role master\n");
		printf("---domain %d \n",domain);

	}
	else if(gptpMainData->pGptpVar[domain].gptpDoVarP.gmrole== BKMaster)
	{
		printf("---sync role BKmaster \n");
		printf("---domain %d \n",domain);

	}
	else if(gptpMainData->pGptpVar[domain].gptpDoVarP.gmrole == Slave)
	{
		printf("---sync role slave\n");
		printf("---domain %d\n",domain);
		printf("---master time %lld \n",GPTPMAIN_TIMAWARE_SYSTEM(domain)->syncTimeStamp64_master);
		printf("---slave time %lld \n",GPTPMAIN_TIMAWARE_SYSTEM(domain)->syncTimeStamp64);
		printf("---curlrate  %llf \n",GPTPMAIN_TIMAWARE_SYSTEM(domain)->rateCurmulate);
		printf("---signed slaveOffset %d \n",GPTPMAIN->slaveOffset32);
		printf("---unsigned slaveOffset %lld \n",GPTPMAIN->slaveOffset);
	}
	else
	{
		printf("---sync role unkown\n");
	}
	if(get_sync_stable_do(domain))
	{
		printf("---sync stable true \n");
	}
	else
	{
		printf("---sync stable false \n");
	}
	return 0;
}

int32_t get_pdelay_info(int32_t portIndex)
{
	printf("===pdelay info=== \n");
	printf("---portIndex %d \n",portIndex);
	printf("---neighborPropDelay %d\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->neighborPropDelay);
	printf("---neiborRateRatio %f\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->neiborRateRatio);
	printf("---t1TsInit %lld\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->t1TsInit);
	printf("---t2TsInit %lld\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->t2TsInit);
	printf("---t3TsInit %lld\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->t3TsInit);
	printf("---t4TsInit %lld\n",GPTPMAIN_PER_PORT_MD(0,portIndex)->t4TsInit);
	return 0;
}



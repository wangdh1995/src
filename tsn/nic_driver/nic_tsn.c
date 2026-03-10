
#include "nic_tsn.h"

int32_t port_map_cfg()
{
	int32_t retval = 0;
	uint32_t i = 0;
	routine_cfg_enable();
	retval = unicast_clear();
	if(retval != DRIVER_SUCCESS)
	{
		return retval;
	}
	unicast_set(gTsnSwCfg.appCfgTsn.srcMac,0);
	printf("[TSN_SW_615]:dev unicastSet ok port_id 0x%x-- mac 0x%llx  \n",0,gTsnSwCfg.appCfgTsn.srcMac);
	for(i = 0 ; (i < gTsnSwCfg.unicastNum );i++)
	{
		unicast_set(gTsnSwCfg.unicastList[i].mac,(uint16_t)gTsnSwCfg.unicastList[i].outputport);
		printf("[TSN_SW_615]:dev unicastSet ok port_id 0x%x-- mac 0x%llx  \n",gTsnSwCfg.unicastList[i].outputport,gTsnSwCfg.unicastList[i].mac);
	}
	routine_cfg_dis();
	return DRIVER_SUCCESS;
}

int32_t multi_map_cfg()
{
	uint32_t i = 0;
	uint32_t retval = 0;
	uint64_t oPortVec64;
	routine_cfg_enable();
	retval = multicast_clear();
	if(retval != DRIVER_SUCCESS)
	{
		routine_cfg_dis();
		return retval;
	}
	multicast_set(0x03603a0200FD,0xFFFFFFFF,0xFFFFFFFF);
	for(i = 0 ; i< gTsnSwCfg.multicastNum;i++)
	{
		//change
		oPortVec64 = ((uint64_t)gTsnSwCfg.multicastList[i].outputportVec_H)<<33 | (uint64_t)gTsnSwCfg.multicastList[i].outputportVec_L<<1;
//		oPortVec64 = oPortVec64 <<1;
		multicast_set(gTsnSwCfg.multicastList[i].mac,(uint32_t)((oPortVec64>>32)&0x1F),(uint32_t)(oPortVec64&0xFFFFFFFE));
		printf("[TSN_SW_615]:dev multiMapCfg ok multi_index 0x%x-- mac 0x%llx --outvecH 0x%x outvecL 0x%x  \n",i,gTsnSwCfg.multicastList[i].mac,gTsnSwCfg.multicastList[i].outputportVec_H,gTsnSwCfg.multicastList[i].outputportVec_L);
	}
	routine_cfg_dis();
	return DRIVER_SUCCESS;
}

int32_t monitor_cfg()
{
	routine_cfg_enable();
	
	oPortMonCfg();
	
	routine_cfg_dis();
	return DRIVER_SUCCESS;
}




int32_t qav_para_cfg()
{
	int32_t i =0,j=0;
	ES_CFG_TSN * pTsnCfg= (ES_CFG_TSN *)&gTsnSwCfg;
	printf("[TSN_SW_615]:tsn_handle_local->tsnSwCfg->maxPortNum 0x%x \n",gTsnSwCfg.cfgPortNum);
	for(i = 0 ; i < (pTsnCfg->cfgPortNum)  && (i<port_num_get());i++)
	{
		printf("=== portIndex 0x%04x dev qavMapCfg----------------- \n",pTsnCfg->portTSNCfg[i].gateList.portIndex);
		for(j = 0 ; j < QUENE_MAX_NUM; j++)
		{
			cbs_cfg(pTsnCfg->portTSNCfg[i].gateList.portIndex, pTsnCfg->portTSNCfg[i].cbsControl[j].quenuIndex,pTsnCfg->portTSNCfg[i].cbsControl[j].cbsEn,
					pTsnCfg->portTSNCfg[i].cbsControl[j].idleSlop,pTsnCfg->portTSNCfg[i].cbsControl[j].sendSlope,
					pTsnCfg->portTSNCfg[i].cbsControl[j].hiCredit,pTsnCfg->portTSNCfg[i].cbsControl[j].loCredit);
			printf("ok   quenu_index 0x%02x  cbs_en 0x%01x  \n",pTsnCfg->portTSNCfg[i].cbsControl[j].quenuIndex,pTsnCfg->portTSNCfg[i].cbsControl[j].cbsEn);
			printf("ok   idleSlop 0x%08x  sendSlope %d  hiCredit 0x%x  loCredit %d\n",pTsnCfg->portTSNCfg[i].cbsControl[j].idleSlop,pTsnCfg->portTSNCfg[i].cbsControl[j].sendSlope,pTsnCfg->portTSNCfg[i].cbsControl[j].hiCredit,pTsnCfg->portTSNCfg[i].cbsControl[j].loCredit);
		}
	}
	return DRIVER_SUCCESS;
}
int32_t qbv_para_cfg()
{
	int32_t i =0,j=0;
	uint32_t qbvTableIndex = 0;
	uint32_t timeIntervalCumulate= 0;
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
//	printf("in function qbv_para_cfg \n");
//	printf("gTsnSwCfg.cfgPortNum %d  %d\n",gTsnSwCfg.cfgPortNum,port_num_get());

	for(i = 0 ; i < (gTsnSwCfg.cfgPortNum)  && (i<port_num_get() );i++)/*TODO*/
	{
#if 0
		
		pTsnCfg->portTSNCfg[i].gateList.gateEn = 1;
		pTsnCfg->portTSNCfg[i].gateList.cycleTime = 400000;
		
		pTsnCfg->portTSNCfg[i].gateList.listLen = 2;
		pTsnCfg->portTSNCfg[i].gateList.baseTime_s = 120;
		pTsnCfg->portTSNCfg[i].gateList.baseTime_ns = 0;
		for(j = 0;j<2;j++)
		{
			pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].gateState = 0x1 << j;
			pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval= pTsnCfg->portTSNCfg[i].gateList.cycleTime /2;
		}
#endif
		
		if(pTsnCfg->portTSNCfg[i].gateList.cycleTime ==0 || (BOOL)pTsnCfg->portTSNCfg[i].gateList.gateEn !=true)
		{
//			printf("wrong cfg qbv \n");
			continue;
		}
		timeIntervalCumulate = 0;
		
		printf("=== portIndex 0x%04x dev qbMapCfg----------------- \n",pTsnCfg->portTSNCfg[i].gateList.portIndex);
		printf("    gateEn 0x%01x --baseTime_s 0x%08x -- baseTime_ns 0x%08x -- cycleTime 0x%08x-- gate_len 0x%08x\n",pTsnCfg->portTSNCfg[i].gateList.gateEn,pTsnCfg->portTSNCfg[i].gateList.baseTime_s,pTsnCfg->portTSNCfg[i].gateList.baseTime_ns,
				pTsnCfg->portTSNCfg[i].gateList.cycleTime,pTsnCfg->portTSNCfg[i].gateList.listLen);

		qbv_var_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,(BOOL)pTsnCfg->portTSNCfg[i].gateList.gateEn, pTsnCfg->portTSNCfg[i].gateList.baseTime_s, pTsnCfg->portTSNCfg[i].gateList.baseTime_ns,pTsnCfg->portTSNCfg[i].gateList.cycleTime
				,(BOOL)pTsnCfg->portTSNCfg[i].gateList.gateListEle[0].guardBandEn,pTsnCfg->portTSNCfg[i].gateList.listLen);

		for(j = 0,qbvTableIndex =0; j< pTsnCfg->portTSNCfg[i].gateList.listLen;j++,qbvTableIndex++)
		{
			timeIntervalCumulate +=  pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval;
			qbv_tab_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,(BOOL)pTsnCfg->portTSNCfg[i].gateList.gateListEle[0].guardBandEn,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].gateState,qbvTableIndex,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval);
		}
		
		if(timeIntervalCumulate != pTsnCfg->portTSNCfg[i].gateList.cycleTime)
		{
			printf("timeIntervalCumulate != pTsnCfg->portTSNCfg[i].gateList.cycleTime \n");
			continue;
		}
		qbv_tab_cfg_change();
	}
	return DRIVER_SUCCESS;
}

void qbv_basetime_updatefun(uint64_t curTime64)
{
	uint64_t offsetTime = 0;
	uint64_t baseTime64 = 0;
	uint64_t baseTimeNew64 = 0;
	uint32_t baseTimeNew_s = 0;
	uint32_t baseTimeNew_ns = 0;
	int32_t i =0;
	ES_CFG_TSN * pTsnCfg= &gTsnSwCfg;
	baseTime64 = (uint64_t)pTsnCfg->portTSNCfg[i].gateList.baseTime_s*1000000000 + (uint64_t)pTsnCfg->portTSNCfg[i].gateList.baseTime_ns;
//	
	for(i = 0 ; ( i < pTsnCfg->cfgPortNum ) && ( i < port_num_get() );i++)
//	i = 12;
	{
		if( baseTime64 < curTime64  )
		{
//			curTime64 =100;
//			baseTime64 = 0;
			offsetTime = curTime64 -baseTime64;
			offsetTime = (offsetTime /(uint64_t)pTsnCfg->portTSNCfg[i].gateList.cycleTime)*(uint64_t)pTsnCfg->portTSNCfg[i].gateList.cycleTime;
			baseTimeNew64 = offsetTime + baseTime64;
			baseTimeNew_s = (uint32_t)((baseTimeNew64 ) / 1000000000);
			baseTimeNew_ns =((uint32_t)((baseTimeNew64 )  % 1000000000));  /**/
			if( (baseTimeNew_ns+(2000*1000000/pTsnCfg->portTSNCfg[i].gateList.cycleTime)*pTsnCfg->portTSNCfg[i].gateList.cycleTime) > 1000000000 ) //�ݶ�125ms
			{
				baseTimeNew_ns = baseTimeNew_ns+(2000*1000000/pTsnCfg->portTSNCfg[i].gateList.cycleTime)*pTsnCfg->portTSNCfg[i].gateList.cycleTime -1000000000;
				baseTimeNew_s = baseTimeNew_s+1;
			}
			else
			{
				baseTimeNew_ns = baseTimeNew_ns+(2000*1000000/pTsnCfg->portTSNCfg[i].gateList.cycleTime)*pTsnCfg->portTSNCfg[i].gateList.cycleTime;
				baseTimeNew_s = baseTimeNew_s;
			}
			qbv_var_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,1, baseTimeNew_s,baseTimeNew_ns,pTsnCfg->portTSNCfg[i].gateList.cycleTime,(BOOL)pTsnCfg->portTSNCfg[i].gateList.gateListEle[0].guardBandEn,pTsnCfg->portTSNCfg[i].gateList.listLen);
			int j = 0 ;
			for(j = 0; j< pTsnCfg->portTSNCfg[i].gateList.listLen;j++)
			{
				qbv_tab_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,(BOOL)pTsnCfg->portTSNCfg[i].gateList.gateListEle[0].guardBandEn,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].gateState,j,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval);
			}
			qbv_tab_cfg_change();
			printf("[TSN_SW_615]:base time has update port %d  bs:%ds bs:%dns \n",i,baseTimeNew_s,baseTimeNew_ns);

		}
	}
	return ;
}

int32_t TSN_para_cfg()
{
	int32_t retval;
#if 1
	retval = qav_para_cfg();
	if(retval != 0)
	{
		return retval;
	}
#endif
#if 1
	retval = qbv_para_cfg();
	if(retval != 0)
	{
		return retval;
	}
#endif
	return DRIVER_SUCCESS;
}

int32_t TSN_routemap_cfg()
{
	int32_t retval = 0;
	retval = port_map_cfg();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:port_map_cfg error\n");
		return retval;
	}
	printf("[TSN_SW_615]:port_map_cfg ok\n");
#if 1
	retval = multi_map_cfg();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:multi_map_cfg error\n");
		return retval;
	}
	printf("[TSN_SW_615]:multi_map_cfg ok\n");
#endif
	broadcast_cfg();
	printf("[TSN_SW_615]:broadcast_cfg ok\n");
	iPortMonCfg();
	printf("oPortMonCfg ok\n");
	return DRIVER_SUCCESS;
}

void broadcast_show()
{
	uint32_t broadcastvec_L = 0;
	uint32_t broadcastvec_H = 0;
	int32_t i = 0;
	printf("---------broadcast table----------\n");
	for(i = 0; i < port_num_get_hw();i++ )
	{
		if(i < BROADCAST_ROUTE_VEC_MAX )
		{
			broadcastvec_L = (0x1<<i) | broadcastvec_L;
		}
		else
		{
			broadcastvec_H = (0x1<<(i-BROADCAST_ROUTE_VEC_MAX)) | broadcastvec_H;
		}
	}
	printf("broadcastvec_L 0x%x  broadcastvec_H 0x%x \n ",broadcastvec_L,broadcastvec_H);
	return;
}

void TSN_Soft_Ver_Get(T_DEV_SOFT_VER* ver)
{
	if(ver== NULL)
	{
		return;
	}
	ver->versionA = tsn_drv_handle.driverVersion.versA;
	ver->versionB =tsn_drv_handle.driverVersion.versB;
	ver->versionC =tsn_drv_handle.driverVersion.versC;
	return;
}

void TSN_Logic_Ver_Get(T_DEV_LOGIC_VER* ver)
{
	if(ver== NULL)
	{
		return;
	}
	ver->versionA = tsn_drv_handle.logicVersion.versA;
	ver->versionB =tsn_drv_handle.logicVersion.versB;
	ver->versionC =tsn_drv_handle.logicVersion.versC;
	return;
}



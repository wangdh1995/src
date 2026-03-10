/*
 * nic_drv.c
 *
 *  Created on: 2024��9��23��
 *      Author: 13723
 */

#include "nic_drv.h"
#include "../tsn_eth.h"

uint32_t G_PCIE_BAR0 = 0;  /*LOCAL*/
NIC_DRV_HANDLE tsn_drv_handle = {0};

void logic_ver_get(ST_LOGIC_VER_REG *pLogicVersion)
{
	*((unsigned int *)(pLogicVersion)) = HW_REG_READ(LOGIC_TIME_REG_OFFSET);
//	printf("*((unsigned int *)LOGIC_TIME_REG_OFFSET) 0x%x \n",*((unsigned int *)LOGIC_TIME_REG_OFFSET));
	*((unsigned int *)(((unsigned int)pLogicVersion)+4)) = HW_REG_READ(LOGIC_VERSION_REG_OFFSET);
//	printf("*((unsigned int *)LOGIC_VERSION_REG_OFFSET) 0x%x \n",*((unsigned int *)LOGIC_VERSION_REG_OFFSET));

	return;
}

#define MAX_MONTH_INDEX    12
void driver_ver_get(ST_NIC_VER_REG *pLogicVersion)
{
	char* driverDateStr=__DATE__","__TIME__;
	char * pChar 		= NULL;
	int i;
	char *monthText[] 	= {"Jan", "Feb", "Mar", "Apr","May", "Jun", "Jul", "Aug","Sep", "Oct", "Nov", "Dec"};
	pLogicVersion->versA = APP_VERSION_A;
	pLogicVersion->versB = APP_VERSION_B;
	pLogicVersion->versC = APP_VERSION_C;
	pLogicVersion->versD = APP_VERSION_D;
	
	pChar = strtok(driverDateStr, " ");
	for(i = 0 ; i < MAX_MONTH_INDEX ;i ++)
	{
		if(0 == strcmp(pChar, monthText[i]))
		{	
			pLogicVersion->month = i+1;
			break;
		}
	}
	if(i >= MAX_MONTH_INDEX)
	{
		return;
	}
	pChar = strtok(NULL, " ");
	if(pChar != NULL) pLogicVersion->day = atoi(pChar);
	pChar = strtok(NULL, ", ");
	if(pChar != NULL) pLogicVersion->year = atoi(pChar);
	pChar = strtok(NULL, ":");
	if(pChar != NULL) pLogicVersion->hour = atoi(pChar);
	pChar = strtok(NULL, ":");
	if(pChar != NULL) pLogicVersion->min = atoi(pChar);
	pChar = strtok(NULL, " ");
	if(pChar != NULL) pLogicVersion->sec = atoi(pChar);
	return;
}

void nic_ver_get()
{
	ST_LOGIC_VER_REG logicVersion;
	logic_ver_get(&logicVersion);
	tsn_drv_handle.logicVersion.day = logicVersion.day;
	tsn_drv_handle.logicVersion.hour = logicVersion.hour;
	tsn_drv_handle.logicVersion.year = logicVersion.year+2000;
	tsn_drv_handle.logicVersion.month = logicVersion.month;
	tsn_drv_handle.logicVersion.versA = logicVersion.versA;
	tsn_drv_handle.logicVersion.versB = logicVersion.versB;
	tsn_drv_handle.logicVersion.versC = logicVersion.versC;
	tsn_drv_handle.logicVersion.versD = logicVersion.versD;
	driver_ver_get(&tsn_drv_handle.driverVersion);
	return;
}

void logic_ver_show()
{
	ST_LOGIC_VER_REG logicVersion;
	logic_ver_get(&logicVersion);
	printf("\n" );
	printf("##  FPGA Vers Info  ##\n");
	printf("Version	    :%d.%d.%d.%d \n",logicVersion.versA,logicVersion.versB ,logicVersion.versC,logicVersion.versD);
	printf("YY-MM-DD_HH :%d-%d-%d %d \n",logicVersion.year+2000,logicVersion.month,logicVersion.day,logicVersion.hour);
	printf("\n" );
	return;
}

void driver_ver_show()
{
	printf("\n" );
	printf("##  APP Vers Info  ##\n");
	printf("Version	  	 :%d.%d.%d.(MDY%d) \n",APP_VERSION_A,APP_VERSION_B,APP_VERSION_C,APP_VERSION_D);
	printf("modified time: %s %s\n",__DATE__,__TIME__);
	printf("\n" );
	return;
}

#define MAX_FAN_RATE    156
void fan_rate_set(uint32_t fanSpeed)
{
	if(fanSpeed  <= MAX_FAN_RATE)
	{
		HW_REG_WRITE (FAN_RATE_REG,fanSpeed);
	}
	else
	{
		HW_REG_WRITE (FAN_RATE_REG,MAX_FAN_RATE);
	}
	return;
}

BOOL sw_vendorid_get_hw()
{
	uint32_t verdorId;
	verdorId = HW_REG_READ(VEDOR_ID_REG);
	if(verdorId == 0xA615)
	{
		return true;  
	}
	return false;
}
uint32_t set_pci_bar0(uint32_t barAddr)
{
	G_PCIE_BAR0 = barAddr;
	printf("[TSN_SW_615]:FPGA G_PCIE_BAR0 0x%x \n",G_PCIE_BAR0);
	return G_PCIE_BAR0;
}

void routine_cfg_enable()
{
	HW_REG_WRITE(FDB_CFG_ENABLE,FDB_CFG_ENA_KEY);
	return;
}

void routine_cfg_dis()
{
	HW_REG_WRITE(FDB_CFG_ENABLE,FDB_CFG_DIS_KEY);
	return;
}

int32_t get_coretem()
{
	uint32_t temp = 0;
	float temp_f = 0.0;
	temp = HW_REG_READ(FPGA_TEMP_REG);
	temp &= 0xffff; // 16 bit ADC
	temp_f = (float)((((float)temp)*509.314)/65536.0 - 280.231);
	printf("[TSN_SW_615]:fpgaTemp %.1f \n",temp_f);
	return (int32_t)temp_f;
}

#define TIMEOUT_CNT     100
int32_t unicast_clear()
{
	uint32_t status = 0;
	uint32_t cnt = 0;
	HW_REG_WRITE(UCAST_FDB_CLEAR,FDB_CLEAR_OPVAL);
	do{
		status = HW_REG_READ(UCAST_FDB_STATUS);
		cnt ++;
	}while((status&FDB_CFG_BUSY_MASK) && (cnt <= TIMEOUT_CNT));
	if(cnt >= TIMEOUT_CNT)
	{
		return SW_REG_TO_ERROR;
	}
	return DRIVER_SUCCESS;
}

int32_t multicast_clear()
{
	uint32_t status = 0;
	uint32_t cnt = 0;
	HW_REG_WRITE(MCAST_FDB_CLEAR,FDB_CLEAR_OPVAL);
	do{
		status = HW_REG_READ(MCAST_FDB_STATUS);
		cnt ++;
	}while((status&FDB_CFG_BUSY_MASK) && (cnt <= TIMEOUT_CNT));
	if(cnt >= TIMEOUT_CNT)
	{
		return SW_REG_TO_ERROR;
	}
	else
	{
		return DRIVER_SUCCESS;
	}
}

void unicast_set(uint64_t Dmac,uint32_t outPort)
{
	HW_REG_WRITE(UCAST_FDB_DMAC_0,(uint32_t)(Dmac&0xFFFFFFFF));
	HW_REG_WRITE(UCAST_FDB_DMAC_1,(uint32_t)(Dmac >> 32 &0xFFFFFFFF));
	HW_REG_WRITE(UCAST_FDB_DEST_PORT,outPort);
	return ;
}

void unicast_set32(uint32_t DmacH, uint32_t DmacL,uint32_t outPort)
{
	HW_REG_WRITE(UCAST_FDB_DMAC_0,(uint32_t)(DmacL));
	HW_REG_WRITE(UCAST_FDB_DMAC_1,(uint32_t)(DmacH));
	HW_REG_WRITE(UCAST_FDB_DEST_PORT,outPort);
	printf("[TSN_SW_615]:DmacL 0x%x \n",(uint32_t)(DmacL));
	printf("[TSN_SW_615]:DmacH 0x%x \n",(uint32_t)(DmacH));
	printf("[TSN_SW_615]:outPort %d \n",outPort);
	return ;
}


void multicast_set(uint64_t Dmac,uint32_t outPortVec_H,uint32_t outPortVec_L)
{

	HW_REG_WRITE(MCAST_FDB_DMAC_0,(uint32_t)(Dmac&0xFFFFFFFF));
	HW_REG_WRITE(MCAST_FDB_DMAC_1,(uint32_t)(Dmac >> 32 &0xFFFFFFFF));
	HW_REG_WRITE(MCAST_FDB_DEST_BITMAP_0,(uint32_t)(outPortVec_L));
	HW_REG_WRITE(MCAST_FDB_DEST_BITMAP_1,(uint32_t)(outPortVec_H));
	return;
}

void multicast_set32(uint32_t DmacH, uint32_t DmacL,uint32_t outPortVec_H,uint32_t outPortVec_L)
{

	HW_REG_WRITE(MCAST_FDB_DMAC_0,(uint32_t)(DmacL));
	HW_REG_WRITE(MCAST_FDB_DMAC_1,(uint32_t)(DmacH));
	HW_REG_WRITE(MCAST_FDB_DEST_BITMAP_0,(uint32_t)(outPortVec_L));
	HW_REG_WRITE(MCAST_FDB_DEST_BITMAP_1,(uint32_t)(outPortVec_H));
	printf("[TSN_SW_615]:DmacL 0x%x \n",(uint32_t)(DmacL));
	printf("[TSN_SW_615]:DmacH 0x%x \n",(uint32_t)(DmacH));
	printf("[TSN_SW_615]:outPortVec_L 0x%x \n",(uint32_t)(outPortVec_L));
	printf("[TSN_SW_615]:outPortVec_H 0x%x \n",(uint32_t)(outPortVec_H));
	return;
}

void broadcast_cfg()
{
	uint32_t i = 0;
	uint32_t multiCastVec_l = 0;
	uint32_t multiCastVec_h = 0;
	routine_cfg_enable();

	for(i = 0; i <= tsn_drv_handle.portNum;i++ )
	{
		if(i < BROADCAST_ROUTE_VEC_MAX )
		{
			multiCastVec_l = (0x1<<i) | multiCastVec_l;
		}
		else
		{
			multiCastVec_h = (0x1<<(i-BROADCAST_ROUTE_VEC_MAX)) | multiCastVec_h;
		}
	}
	HW_REG_WRITE(BCAST_DEST_BITMAP_0,multiCastVec_l);
	HW_REG_WRITE(BCAST_DEST_BITMAP_1,multiCastVec_h);
	routine_cfg_dis();
	return ;
}

void iPortMonCfg()
{
	HW_REG_WRITE(MONITOR_IPORT_LOW,0xFFFFFFFF);
	HW_REG_WRITE(MONITOR_IPORT_HIGN,0xFFFFFFFF);
	return;
}

void oPortMonCfg()
{
	HW_REG_WRITE(MONITOR_OPORT_LOW,0xFFFFFFFF);
	HW_REG_WRITE(MONITOR_OPORT_HIGN,0xFFFFFFFF);
	return;
}

void mon_sta_show( )
{
	uint32_t temp = 0;
	temp = HW_REG_READ(STA_MON_TX_CNT);
	printf("[TSN_SW_615]:STA_MON_TX_CNT 0x%x \n",temp);
	return;
}


#define MAX_FRAME_SIZE  1524
#define MF_WIDTH  		36
#define OVERHEAD_SIZE 	24
#define SLOPE_1M		1000
#define SLOPE_10G		10000000
#define BIT_1BYTE			8
#define MAX_QUNENE_DEPTH	8
/*
 * idle_slope :kbps
 * OVERHEAD_SIZE: ifg crc
 */
void cbs_cfg(uint32_t pt, uint32_t q, BOOL enalbe, uint32_t idle_slope, uint32_t send_slope, uint32_t hi_credit, uint32_t lo_credit)
{
	uint32_t tcqFreMhz = 0;
	uint32_t tcqTKeep = 0;
	uint32_t tcqDataWidth = 0;
	uint64_t hiCreditMF = 0;
	uint64_t loCreditMF = 0;
	uint64_t mFactor;
	uint32_t tcqBw = 0;
	uint32_t idleSlopeMF;
	int32_t  sendSlopeMF;
	uint8_t  i = 0;
	int64_t  cdvLast = 0;
	
	if((idle_slope > SLOPE_10G) || (idle_slope < SLOPE_1M))
	{
		return;
	}
	idle_slope = idle_slope/SLOPE_1M;
	
	hi_credit =  (MAX_FRAME_SIZE + OVERHEAD_SIZE)*sizeof(int8_t)*BIT_1BYTE*MAX_QUNENE_DEPTH;
	
	tcqFreMhz = HW_REG_READ(CBS_TX_CLOCK_FERQ);    
	tcqTKeep =  HW_REG_READ(CBS_TX_TKEEP);
	tcqDataWidth = tcqTKeep*BIT_1BYTE;
	hiCreditMF = pow(2,MF_WIDTH-1)-1; //signed
	mFactor = (uint64_t)((double)hiCreditMF/hi_credit);
	loCreditMF = (uint64_t)lo_credit*mFactor ;
	tcqBw = tcqFreMhz*tcqDataWidth; //actual band width
	idleSlopeMF = (uint32_t)round((double)idle_slope*mFactor/tcqBw);
	sendSlopeMF = (int32_t)round(((double)idle_slope/tcqBw -1) *mFactor);
	HW_REG_WRITE(CBS_PORT_TXQ_INDX, (pt)| (q<<8));
	HW_REG_WRITE(CBS_IDLE_SLOPE_LSB, (uint32_t)((idleSlopeMF)&0xFFFFFFFF));
	HW_REG_WRITE(CBS_IDLE_SLOPE_MSB, 0); 
	HW_REG_WRITE(CBS_SEND_SLOPE_LSB, (uint32_t)((sendSlopeMF)&0xFFFFFFFF));
	HW_REG_WRITE(CBS_SEND_SLOPE_MSB, (uint32_t)(0));
	HW_REG_WRITE(CBS_HI_CREDIT_LSB, (uint32_t)((hiCreditMF)&0xFFFFFFFF));
	HW_REG_WRITE(CBS_HI_CREDIT_MSB, (uint32_t)(((hiCreditMF)>>32)&0xFFFFFFFF)); 
	
	HW_REG_WRITE(CBS_LO_CREDIT_LSB, (uint32_t)((loCreditMF)&0xFFFFFFFF));
	HW_REG_WRITE(CBS_LO_CREDIT_MSB,(uint32_t)(((loCreditMF)>>32)&0xFFFFFFFF)); 

	if(enalbe)
	{
		HW_REG_WRITE(CBS_ENABLE,1);
	}
	else
	{
		HW_REG_WRITE(CBS_ENABLE,0);
	}
	for(i = 0; i < tcqTKeep; i++)
	{
		cdvLast = (int64_t)sendSlopeMF*(OVERHEAD_SIZE+1+i)/tcqTKeep + (int64_t)idleSlopeMF*(tcqTKeep-i-1)/tcqTKeep -3*idleSlopeMF;
		HW_REG_WRITE(CBS_CDV_LAST_INDEX, i);
		HW_REG_WRITE(CBS_CDV_LAST_VALUE_LSB, (int32_t)((cdvLast)&0xFFFFFFFF));
		HW_REG_WRITE(CBS_CDV_LAST_VALUE_MSB,0);
	}
	return;
}

#define GATE_BAND_INTERVAL	1500

/*
 * base qbv var set
 * 
 */
void qbv_tab_cfg(uint32_t pt,BOOL guardBandEn, uint32_t gateStatus,uint32_t gateIndex,uint32_t gateTimeInterval)
{
	HW_REG_WRITE(QBV_PORT_INDX, pt );
	HW_REG_WRITE(QBV_GATE_STATUS,(gateIndex<<8) | gateStatus);
	if(guardBandEn && (gateTimeInterval > GATE_BAND_INTERVAL))
	{
		gateTimeInterval -= GATE_BAND_INTERVAL;
	}
	HW_REG_WRITE(QBV_TIME_INTERVAL,(uint32_t)(gateTimeInterval));
	return ;
}

/*
 * after qbv_var_cfg call switch the table index
 */
void qbv_tab_cfg_change() 
{
	HW_REG_WRITE(QBV_CONFIG_CHANGE,1);
	return;
}

void qbv_var_cfg(uint32_t pt, BOOL enalbe, uint32_t baseTime_s, uint32_t baseTime_ns, UINT32 cycleTime,BOOL guardBandEn,uint32_t table_len)
{
	HW_REG_WRITE(QBV_PORT_INDX, pt );
	HW_REG_WRITE(QBV_BASETIME_NS,baseTime_ns);
	HW_REG_WRITE(QBV_BASETIME_S,baseTime_s);
	HW_REG_WRITE(QBV_CYCLE_TIME,cycleTime);
	HW_REG_WRITE(QBV_CYCLE_TIME_EXT,0);
	HW_REG_WRITE(QBV_ADMIN_GATE_STATUS,0xFF);
//	HW_REG_WRITE(QBV_ADMIN_GATE_STATUS,0);
	if(guardBandEn)
	{
		HW_REG_WRITE(QBV_GUARD_BAND,1500);
	}
	else
	{
		HW_REG_WRITE(QBV_GUARD_BAND,0);
	}
	HW_REG_WRITE(QBV_GATE_LIST_LENTH,table_len);
	HW_REG_WRITE(QBV_GATE_ENABLE,enalbe);
	return ;
}


void qci_gate_tab_cfg(uint32_t pt,BOOL guardBandEn, uint32_t gateStatus,uint32_t gateIndex,uint32_t gateTimeInterval)
{
	HW_REG_WRITE(QCI_PORT_INDEX, pt );
	HW_REG_WRITE(QCI_GATE_STATUS,(gateIndex<<8) | gateStatus);
	HW_REG_WRITE(QCI_GATE_ENTRY_INDEX,gateIndex);
	gateTimeInterval = gateTimeInterval;
	if(guardBandEn)
	{
		gateTimeInterval -= 1500;
	}
	HW_REG_WRITE(QCI_GATE_TIME_INTERVAL,(uint32_t)(gateTimeInterval));
	return ;
}

void qci_gate_tab_cfg_change()  
{
	HW_REG_WRITE(QCI_GATE_CONFIG_CHANGE,1);
	return;
}

void qci_gate_var_cfg(uint32_t pt, BOOL enalbe, uint32_t baseTime_s, uint32_t baseTime_ns, UINT32 cycleTime,BOOL guardBandEn,uint32_t table_len)
{
	HW_REG_WRITE(QCI_PORT_INDEX, pt );
	HW_REG_WRITE(QCI_GATE_BASETIME_NS,baseTime_ns);
	HW_REG_WRITE(QCI_GATE_BASETIME_S,baseTime_s);
	HW_REG_WRITE(QCI_GATE_CYCLETIME,cycleTime);
	HW_REG_WRITE(QCI_GATE_CYCLETIME_EXT,0);
	HW_REG_WRITE(QCI_ADMIN_GATE_STATES,0xFF);
	if(guardBandEn)
	{
		HW_REG_WRITE(QCI_GATE_GUARD_BAND,1500); 
	}
	else
	{
		HW_REG_WRITE(QCI_GATE_GUARD_BAND,0);
	}
	HW_REG_WRITE(QCI_GATE_LIST_LENGTH,table_len);
	HW_REG_WRITE(QCI_GATE_ENABLE,enalbe);
	return ;
}
void qci_port_enable(uint32_t pt,BOOL enbale)
{
	HW_REG_WRITE(QCI_PORT_INDEX, pt );
	HW_REG_WRITE(PORT_QCI_ENABLE,enbale);
	return;
}


void qci_str_cfg(uint32_t pt,BOOL enbale,uint32_t sip,uint8_t PCP,uint32_t gateId,uint32_t meterId,uint32_t maxSdu)
{
	HW_REG_WRITE(QCI_PORT_INDEX, pt );
	HW_REG_WRITE(QCI_STR_SIP,sip);
	HW_REG_WRITE(QCI_STR_DSCP,PCP);
	HW_REG_WRITE(QCI_ENABLE,enbale);
	HW_REG_WRITE(QCI_MAX_SDU_SIZE,maxSdu);
	HW_REG_WRITE(QCI_REF_GATE_ID,gateId);
	HW_REG_WRITE(QCI_REF_METER_ID,meterId);
	return;
}


void qci_meter_cfg(uint32_t pt,uint32_t meterId,uint32_t CBS,uint32_t CIR,uint32_t EBS,uint32_t EIR,uint32_t CF)
{
	uint32_t tcqFreMhz = 0;
	HW_REG_WRITE(QCI_PORT_INDEX,pt); 				
	HW_REG_WRITE(QCI_METER_ID,meterId);  
	tcqFreMhz = HW_REG_READ(CBS_TX_CLOCK_FERQ);  
	double credit_tick=((double)CIR*pow(2,16))/((double)tcqFreMhz*8);
	CBS = CBS*pow(2,16);
	HW_REG_WRITE(QCI_METER_CIR,(uint32_t)(credit_tick/2));	
	HW_REG_WRITE(QCI_METER_CBS,CBS);				
	HW_REG_WRITE(QCI_METER_CF_CM,CF);				
	return;
}

uint32_t  qci_meter_static_get(uint32_t pt,uint32_t type)
{
	uint32_t counter;
	HW_REG_WRITE(QCI_STATE_TYPE,(pt<<8) |(type));
	counter = HW_REG_READ(QCI_STATTE_COUNTER);
	return counter;
}


void qci_meter_static_show(uint32_t pt)
{
	uint32_t counter;
	counter = qci_meter_static_get(pt,QCI_STATE_TYPE_MATCH); 
	printf("QCI_STATE_TYPE_MATCH		:counter 0x%x \n",counter);
	counter = qci_meter_static_get(pt,QCI_STATE_TYPE_MISMATCH); 
	printf("QCI_STATE_TYPE_MISMATCH	 	:counter 0x%x \n",counter);
	counter = qci_meter_static_get(pt,QCI_STATE_TYPE_GATEDROP); 
	printf("QCI_STATE_TYPE_GATEDROP 	:counter 0x%x \n",counter);
	counter = qci_meter_static_get(pt,QCI_STATE_TYPE_OVERSIZEDROP); 
	printf("QCI_STATE_TYPE_OVERSIZEDROP	:counter 0x%x \n",counter);
	counter = qci_meter_static_get(pt,QCI_STATE_TYPE_METERDROP); 
	printf("QCI_STATE_TYPE_METERDROP	:counter 0x%x \n",counter);
	return;
}

void sync_time_set(uint32_t sysClock_s,uint32_t sysClock_ns)
{
	HW_REG_WRITE(SET_SYNC_CLOCK_NS,sysClock_ns);
	HW_REG_WRITE(SET_SYNC_CLOCK_S,sysClock_s);
	return;
}

void sync_offset_set(int32_t offset_ns)
{
	if(offset_ns > 0)
	{
		HW_REG_WRITE(SET_SYNC_CLOCK_OFFSET,offset_ns);
	}
	else
	{

		HW_REG_WRITE(SET_SYNC_CLOCK_OFFSET,(int32_t)offset_ns);
	}
	return;
}

void sync_tick_set(double rate_local)
{
	double gTickLen =6.4;
	gTickLen = 6.4;
	uint64_t tick_len =(uint64_t) (gTickLen * (double)((uint64_t)1 << 32)*rate_local);
	HW_REG_WRITE(SET_PTP_PERIOD_NS,(uint32_t)(tick_len>>32));
	HW_REG_WRITE(SET_PTP_PERIOD_FNS,(uint32_t)(tick_len&0xFFFFFFFF));
	return;
}

int32_t port_num_get_hw()
{
	int32_t portNum = 0;
	tsn_drv_handle.portNum1 = HW_REG_READ(ETH_PORT_1G_NUM_REG) ;
	tsn_drv_handle.portNum10 = HW_REG_READ(ETH_PORT_10G_NUM_REG) ;
	tsn_drv_handle.mportNum = HW_REG_READ(MON_PORT_10G_NUM_REG) ;
	portNum =tsn_drv_handle.portNum10 + tsn_drv_handle.portNum1;
	if( (MAX_PORT_NUM < portNum) || (tsn_drv_handle.mportNum<MAX_MPORT_NUM))
	{
		tsn_drv_handle.portNum1 = 0;
		tsn_drv_handle.portNum10 = 0;
		tsn_drv_handle.portNum = 0;
		tsn_drv_handle.mportNum = 0;
		return SW_REG_OVERSIZE_ERROR;
	}
	tsn_drv_handle.portNum = portNum;
	return DRIVER_SUCCESS;
}

int32_t is_link_active(uint32_t portIndex)
{
	
	uint32_t portSts = 0;
	uint32_t portSts1 = 0;
	if(portIndex < tsn_drv_handle.portNum1)
	{
		portSts = HW_REG_READ(GE_PHY_LINK_STATUS);
		if( ((portSts>>portIndex)&0x1) == 0x1)
		{
			return DRIVER_SUCCESS;
		}
	}
	else if( (portIndex - tsn_drv_handle.portNum1)  < tsn_drv_handle.portNum10)
	{
		portSts = HW_REG_READ(XG_PHY_RX_STATUS);
		portSts1 = HW_REG_READ(XG_PHY_TX_STATUS);
		if( ((portSts>>((portIndex - tsn_drv_handle.portNum1)))&0x1) == 0x1  && ((portSts1>>((portIndex - tsn_drv_handle.portNum1)))&0x1) == 0x1 )
		{
			return DRIVER_SUCCESS;
		}
	}
	else
	{
		/*无需处理*/
	}
	return SW_DST_PORT_LINK_ERROR;

}

int32_t ptp_msg_q_init(void)
{
	uint32_t 	qLen = 0;
	uint8_t * 	qAddr = NULL;
	uint32_t 	i = 0;
	qLen = HW_REG_READ(EP_PTP_RXQ_DEPTH);
	
	qAddr = (uint8_t*)OS_DMA_MALLOC(qLen*PTP_FRAME_BLK_SIZE);
	if(NULL == qAddr)
	{
		printf("[TSN_SW_615]:memalign eth malloc len 0x%x error.\n",qLen);
		return SW_REG_MALLOC_ERROR;
	}
	HW_REG_WRITE(EP_PTP_RXQ_BA,(unsigned int)qAddr);
	for(i = 0; i < qLen; i++)
	{
		HW_REG_WRITE(EP_IDLE_PTP_RXQ_INDEX,i);
	}
	tsn_drv_handle.gHwPtpRxqBar = (uint32_t) qAddr;
	tsn_drv_handle.gHwPtpRxDepth = qLen;
	qLen = HW_REG_READ(EP_PTP_TXQ_DEPTH);
	qAddr = (uint8_t*)OS_DMA_MALLOC(qLen*PTP_FRAME_BLK_SIZE);
	if(NULL == qAddr)
	{
		printf("[TSN_SW_615]:memalign eth malloc len 0x%x error.\n",qLen);
		free((void *)tsn_drv_handle.gHwPtpRxqBar);
		tsn_drv_handle.gHwPtpRxqBar = 0;
		return SW_REG_MALLOC_ERROR;
	}
	HW_REG_WRITE(EP_PTP_TXQ_BA,(unsigned int)qAddr);
	tsn_drv_handle.gHwPtpTxqBar = (uint32_t)qAddr;
	tsn_drv_handle.gHwPtpTxDepth = qLen;
	for(i = 0; i < qLen; i++)
	{;}
	return DRIVER_SUCCESS;
}

int32_t eth_msg_q_init(void)
{
	int32_t qLen = 0;
	uint8_t * qAddr = NULL;
	int32_t i = 0;
	qLen = HW_REG_READ(EP_ETH_RXQ_DEPTH);
	qAddr = (uint8_t*)OS_DMA_MALLOC(qLen*ETH_BLK_SIZE);
	if(NULL == qAddr)
	{
		printf("[TSN_SW_615]:memalign gptp malloc len 0x%x error.\n",qLen);
		return SW_REG_MALLOC_ERROR;
	}
	HW_REG_WRITE(EP_ETH_RXQ_BA,(unsigned int)qAddr);
	for(i = 0; i < qLen; i++)
	{
		HW_REG_WRITE(EP_IDLE_ETH_RXQ_INDEX,i);
	}
	tsn_drv_handle.gHwEthRxqBar = (uint32_t) qAddr;
	tsn_drv_handle.gHwEthRxDepth = qLen;
	qLen = HW_REG_READ(EP_ETH_TXQ_DEPTH);
	qAddr = (uint8_t*)OS_DMA_MALLOC(qLen*ETH_BLK_SIZE);
	if(NULL == qAddr)
	{
		printf("[TSN_SW_615]:memalign gptp malloc len 0x%x error.\n",qLen);
		free((void *)tsn_drv_handle.gHwEthRxqBar);
		tsn_drv_handle.gHwEthRxqBar = 0;
		return SW_REG_MALLOC_ERROR;
	}
	HW_REG_WRITE(EP_ETH_TXQ_BA,(uint32_t)qAddr);
	for(i = 0; i < qLen; i++)
	{;}
	tsn_drv_handle.gHwEthTxqBar = (uint32_t)qAddr;
	tsn_drv_handle.gHwEthTxDepth = qLen;
	return DRIVER_SUCCESS;
}

int32_t ptp_read_msg_io(uint8_t * pmsg ,PTP_CH_MSG_TYPE * msgtype)
{
	uint32_t rxqReg = 0;
	int32_t rxqIndex = 0;
	int8_t * ptemp = NULL;
	if(NULL == pmsg)
	{
		printf("[TSN_SW_615]:ptp_read_msg_io pmsg NULL\n");
		return SW_REG_BUFF_NULL_ERROR;
	}
	rxqReg = HW_REG_READ(EP_CMMT_PTP_RXQ_STATUS);
	if(0 == (rxqReg & RXQ_N_EMPTY_MASK))
	{
		return SW_REG_EMPTY_ERROR;
	}
	if((RX_PTP_CH_TYPE_MASK &rxqReg) == 0 )
	{
		*msgtype = PTP_CH_TYPE_PTP;
	}
	else
	{
		*msgtype = PTP_CH_TYPE_EAP;
	}
	rxqIndex = rxqReg&0xFF;
	if(rxqIndex >= tsn_drv_handle.gHwPtpRxDepth)
	{
		printf("error index occured %d \n",rxqIndex);
		return -1;
	}
	ptemp = (int8_t *)(tsn_drv_handle.gHwPtpRxqBar + rxqIndex*PTP_FRAME_BLK_SIZE);
	memcpy(pmsg,ptemp+16,PTP_FRAME_BLK_SIZE-16);
	HW_REG_WRITE(EP_IDLE_PTP_RXQ_INDEX,rxqIndex);
	return DRIVER_SUCCESS;
}

int32_t eth_read_msg_io(uint8_t * pmsg)
{
	uint32_t rxq_reg = 0;
	int32_t rxq_index = 0;
	int8_t * ptemp = NULL;
	if(NULL == pmsg)
	{
		printf("[TSN_SW_615]:ptp_read_msg_io pmsg NULL\n");
		return SW_REG_BUFF_NULL_ERROR;
	}
	rxq_reg = HW_REG_READ(EP_COMMT_ETH_RXQ_STATUS);
	if(0 == (rxq_reg & RXQ_N_EMPTY_MASK))
	{
		return SW_REG_EMPTY_ERROR;
	}
	rxq_index = rxq_reg&0xFF;
	if(rxq_index >= tsn_drv_handle.gHwEthRxDepth)
	{
		printf("error index occured %d \n",rxq_index);
		return -1;
	}
	ptemp = (int8_t *)(tsn_drv_handle.gHwEthRxqBar + rxq_index*ETH_BLK_SIZE);
	memcpy(pmsg,ptemp,ETH_BLK_SIZE);
	HW_REG_WRITE(EP_IDLE_ETH_RXQ_INDEX,rxq_index);
	return DRIVER_SUCCESS;
}

int32_t ptp_write_msg_io(const uint8_t * pmsg, const uint32_t len,const uint32_t dst,PTP_CH_MSG_TYPE msgtype)  //0 ptp   1  eap
{
	uint32_t txqReg = 0;
	int32_t txqIndex = 0;
	int8_t * ptemp = NULL;
	if(dst > port_num_get()  || dst == 0 )
	{
		return SW_PTP_DST_PORT_ERROR;
	}
	if(NULL == pmsg)
	{
		printf("[TSN_SW_615]:ptp_write_msg_io pmsg NULL\n");
		return SW_REG_BUFF_NULL_ERROR;
	}
	if(len > PTP_FRAME_BLK_SIZE)
	{
		printf("[TSN_SW_615]:ptp_write_msg_io len oversize %d\n",len);
		return SW_REG_OVERSIZE_ERROR;
	}
	txqReg = HW_REG_READ(EP_PTP_TXQ_STATUS);
	if(0 != (txqReg & TXQ_FULL_MASK))
	{
		return SW_REG_FULL_ERROR;
	}
	txqIndex = txqReg&0x3FF;
	if(txqIndex >= tsn_drv_handle.gHwPtpTxDepth)
	{
		printf("error index occured %d \n",txqIndex);
		return -1;
	}
	ptemp = (int8_t *)(tsn_drv_handle.gHwPtpTxqBar + txqIndex*PTP_FRAME_BLK_SIZE);
	memcpy(ptemp,pmsg,PTP_FRAME_BLK_SIZE);
	if(msgtype == PTP_CH_TYPE_PTP)
	{
		HW_REG_WRITE(EP_PTP_TX_DESC, ((dst<<16)|len) );
	}
	else
	{
		HW_REG_WRITE(EP_PTP_TX_DESC, ((dst<<16)|len) | (((uint32_t)0x1) << 31) );
	}
	return DRIVER_SUCCESS;
}


int32_t eth_write_msg_io(const uint8_t * pmsg, const uint32_t len)
{
	uint32_t txqReg = 0;
	int32_t txqIndex = 0;
	int8_t * ptemp = NULL;
	if(NULL == pmsg)
	{
		printf("[TSN_SW_615]:eth_write_msg_io pmsg NULL\n");
		return SW_REG_BUFF_NULL_ERROR;
	}
	if(len > ETH_BLK_SIZE)
	{
		printf("[TSN_SW_615]:eth_write_msg_io len oversize %d\n",len);
		return SW_REG_OVERSIZE_ERROR;
	}
	
	txqReg = HW_REG_READ(EP_ETH_TXQ_STATUS);
	
	if(0 != (txqReg & TXQ_FULL_MASK))
	{
		return SW_REG_FULL_ERROR;
	}

	txqIndex = txqReg&0x3FF;
	if(txqIndex >= tsn_drv_handle.gHwEthTxDepth)
	{
		printf("error index occured %d \n",txqIndex);
		return -1;
	}
	ptemp = (int8_t *)(tsn_drv_handle.gHwEthTxqBar + txqIndex*ETH_BLK_SIZE);
	memcpy(ptemp,pmsg,len);
	HW_REG_WRITE(EP_ETH_TX_LEN,len);

	return DRIVER_SUCCESS;
}

int32_t nic_drv_init(NIC_DRV_HANDLE **nicDrvHandle)
{
	int32_t retVal = 0;
	nic_ver_get();
	logic_ver_show();
	driver_ver_show();
	fan_rate_set(64);

	
	retVal = ptp_msg_q_init();
	if(retVal != 0)
	{
		return retVal;
	}
	retVal = eth_msg_q_init();
	if(retVal != 0)
	{
		return retVal;
	}
	retVal = port_num_get_hw();
	if(retVal != 0)
	{
		printf("[TSN_SW_615]:port_num_get_hw  error \n");
		return retVal;
	}
	//	port_eap_enable_all(); 
	port_eap_disable_all(); 
	printf("[TSN_SW_615]:port_num_get_hw  ok : %d \n",	tsn_drv_handle.portNum);
	*nicDrvHandle = &tsn_drv_handle;
	printf("[TSN_SW_615]:port_num_get_hw  ok : %d \n",	(*nicDrvHandle)->portNum);
	
	
	return DRIVER_SUCCESS;
}

int32_t port_num_get()
{
	return tsn_drv_handle.portNum;
}
int32_t mport_num_get()
{
	return tsn_drv_handle.mportNum;
}

void get_port_statistic(uint8_t portIndex ,NIC_PORT_STATISTIC *portSta)
{
	portSta->portIndex = portIndex+1;
	portSta->RxRrameCnt = 10;
	portSta->TxRrameCnt = 10;
	portSta->CRCErrCnt = 10;
	portSta->MinFrameErrCnt = 10;
	portSta->MaxFrameErrCnt = 10;
	portSta->gateErrCnt = 10;
	portSta->meterErrCnt = 10;
	portSta->overBufErrCnt = 10;
	return;
}

uint64_t get_net_rtc()
{
	uint32_t rtc32L = 0;
	uint32_t rtc32H = 0;
	uint64_t rtc64 = 0;
	rtc32L = HW_REG_READ(NIC_FPGA_RTC_L); //1us calc
	rtc32H = HW_REG_READ(NIC_FPGA_RTC_H);
	rtc64 = (uint64_t)rtc32L | (((uint64_t)rtc32H) << 32);
	return rtc64;
}


uint64_t net_rtc_show()
{
	uint32_t rtc32L = 0;
	uint32_t rtc32H = 0;
	int64_t rtc64 = 0;
	struct tm *pRet = 0;
	rtc32L = HW_REG_READ(NIC_FPGA_RTC_L); //1us calc
	rtc32H = HW_REG_READ(NIC_FPGA_RTC_H);
	rtc64 = (uint64_t)rtc32L | (((uint64_t)rtc32H) << 32);  // us
	rtc64 = rtc64/1000000;//s
	struct tm structTime;
	pRet = gmtime_r(&rtc64,&structTime);
	if(pRet != NULL)
	{
		printf("  YY-MM-DD: %04d-%02d-%02d \n  hh-mm-ss: %4d-%02d-%02d \n  ",structTime.tm_year+1900,structTime.tm_mon+1,
				structTime.tm_mday,structTime.tm_hour+1,structTime.tm_min+1,structTime.tm_sec+1);
	}
	printf("  rtc64 0x%llx  rtc32L 0x%x  rtc32H 0x%x \n",rtc64,rtc32L,rtc32H);
	return rtc64;
}

/*获取EAP认证的结果，通过端口获取*/
PORT_EAP_STATE eap_port_get(uint32_t portIndex)
{
	
	uint32_t portSts = 0;
	if(portIndex < 32)
	{
		portSts = HW_REG_READ(DOT1X_AUTH_STATUS_L);
		if( ((portSts>>portIndex)&0x1) == 0x1)
		{
			return port_eap_success;
		}
	}
	else if(portIndex <  (port_num_get() + mport_num_get()) )
	{
		portSts = HW_REG_READ(DOT1X_AUTH_STATUS_H);
		if( ((portSts>>((portIndex - 32)))&0x1) == 0x1)
		{
			return port_eap_success;
		}
	}
	else
	{
		/*无需处理*/
	}
	return port_eap_failure;
	
}
/*eap认证成功，允许通过 或依旧禁止通过*/
void eap_portstate_set(uint32_t portIndex,PORT_EAP_STATE portEapState)
{
	HW_REG_WRITE(DOT1X_AUTH_SET, (portIndex<<8) | portEapState );
	return;
}
/*启动 eap认证的功能 */
void port_eap_enable( uint32_t portIndex )
{
	HW_REG_WRITE(DOT1X_AUTH_CTRL, (portIndex<<8) | port_eap_success );
	return;
}
/*关闭 eap认证的功能 */
void port_eap_disable( uint32_t portIndex )
{
	HW_REG_WRITE(DOT1X_AUTH_CTRL, (portIndex<<8) | port_eap_failure );
	return;
}

/*启动 eap认证的功能 */
void port_eap_enable_all()
{
	uint32_t i = 0;
	for(i = 1 ; i <= (port_num_get() + mport_num_get()); i ++)
	{
		port_eap_enable(i);
	}
	printf("port_eap_enable_all \n");
	return;
}

/*关闭 eap认证的功能 */
void port_eap_disable_all()
{
	uint32_t i = 0;
	for(i = 1 ; i <= (port_num_get() + mport_num_get()); i ++)
	{
		port_eap_disable(i);
	}
	printf("port_eap_disable_all \n");
	return;
}


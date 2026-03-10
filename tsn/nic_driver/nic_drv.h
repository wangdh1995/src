/*
 * nic_drv.h
 *
 *  Created on: 2024年9月23日
 *      Author: 13723
 */

#ifndef NIC_DRV_H_
#define NIC_DRV_H_
#include "../tsn_eth.h"
#include "nic_platform.h"
#include "nic_ret.h"

#define APP_VERSION_A	0
#define APP_VERSION_B	0
#define APP_VERSION_C	0
#define APP_VERSION_D	1

extern uint32_t G_PCIE_BAR0;
#define MAX_PORT_NUM		  	36
#define MAX_MPORT_NUM		  	2
#define	FDB_CFG_ENA_KEY			(0x55555555)	// FDB configure enable key
#define	FDB_CFG_DIS_KEY			(0xAAAAAAAA)	// FDB configure disable key
#define FDB_CLEAR_OPVAL			(1)
#define FDB_CFG_BUSY_MASK		(0x1)
#define FDB_CFG_ERROR_MASK		(0x2)
#define BROADCAST_ROUTE_VEC_MAX  (32)

#define RXQ_N_EMPTY_MASK  		(0x80000000)
#define RX_PTP_CH_TYPE_MASK  	(0x40000000)
#define TX_PTP_CH_TYPE_MASK  	(0x80000000)
#define PTP_FRAME_BLK_SIZE		(0x400) 
#define ETH_BLK_SIZE			(2048)
#define TXQ_FULL_MASK			(0x80000000)



#define HW_REG_READ(addr) 			(*(volatile unsigned int *)(G_PCIE_BAR0 + addr))
#define HW_REG_WRITE(addr,val)		(*(volatile unsigned int *)(G_PCIE_BAR0 + addr) = (val))



#define LOGIC_VER_REG_ADDR			(0x20000) //逻辑版本
#define SPI_IP_CORE_ADDR 			(0x30000) //SPI IP核
#define IIC_IP_CORE_ADDR 			(0x40000) //IIC IP核


#define LOGIC_TIME_REG_OFFSET		(LOGIC_VER_REG_ADDR+0x0)
#define LOGIC_VERSION_REG_OFFSET	(LOGIC_VER_REG_ADDR+0x10)



#define 	BAR_ROUTE_OFFSET  0  

#define		FDB_CFG_ENABLE				(BAR_ROUTE_OFFSET +0 )		// FDB configure enbale/disbale control
#define		UCAST_FDB_CLEAR				(BAR_ROUTE_OFFSET +0x4 )	// unicast fdb clear
#define		UCAST_FDB_STATUS			(BAR_ROUTE_OFFSET +0x8 )	// unicast fdb status   1 in  progress   0 finish    bit 1 - 满了 hash满，
#define		UCAST_FDB_DMAC_0			(BAR_ROUTE_OFFSET +0xc )	// unicast DMAC[31:0]
#define		UCAST_FDB_DMAC_1			(BAR_ROUTE_OFFSET +0x10 )	// unicast DMAC[47:32]
#define     UCAST_FDB_DEST_PORT	 		(BAR_ROUTE_OFFSET + 0x0014) //WO 单播转发表配置目的端口号

#define		MCAST_FDB_CLEAR				(BAR_ROUTE_OFFSET +0x1c )		// multicast fdb clear
#define		MCAST_FDB_STATUS			(BAR_ROUTE_OFFSET +0x20 )		// multicast fdb status
#define		MCAST_FDB_DMAC_0			(BAR_ROUTE_OFFSET +0x24 )		// multicast DMAC[31:0]
#define		MCAST_FDB_DMAC_1			(BAR_ROUTE_OFFSET +0x28 )		// multicast DMAC[47:32]
#define		MCAST_FDB_DEST_BITMAP_0		(BAR_ROUTE_OFFSET +0x2c )		// multicast dest_bitmap[31:0]
#define		MCAST_FDB_DEST_BITMAP_1		(BAR_ROUTE_OFFSET +0x30 )		// multicast dest_bitmap[63:32]

#define		BCAST_DEST_BITMAP_0			(BAR_ROUTE_OFFSET +0x34 )		// broadcast dest port bitmap[31:0]
#define		BCAST_DEST_BITMAP_1			(BAR_ROUTE_OFFSET +0x38 )		// broadcast dest port bitmap[63:32]

#define		CMD_SOFT_RESET				(BAR_ROUTE_OFFSET +0x1000 )		// cpu issue reset  gt复位

#define		ETH_PORT_10G_NUM_REG		(BAR_ROUTE_OFFSET +0x1200 ) 	 //端口数目可读
#define		ETH_PORT_1G_NUM_REG			(BAR_ROUTE_OFFSET +0x1204 ) 	 //端口数目可读
#define		MON_PORT_10G_NUM_REG		(BAR_ROUTE_OFFSET +0x120C ) 	 //端口数目可读
//todo mport num get 

#define 	DOT1X_AUTH_CTRL				(BAR_ROUTE_OFFSET +0x1500 ) 
#define 	DOT1X_AUTH_SET				(BAR_ROUTE_OFFSET +0x1504 ) 

#define 	DOT1X_AUTH_STATUS_L			(BAR_ROUTE_OFFSET +0x1508 )
#define 	DOT1X_AUTH_STATUS_H			(BAR_ROUTE_OFFSET +0x150C )


#define     FAN_RATE_REG				(BAR_ROUTE_OFFSET +0x1604 ) 
#define		FPGA_TEMP_REG				(BAR_ROUTE_OFFSET +0x1608 )		// fpga internal temperature，读一下
#define		FPGA_VOL_INT_REG			(BAR_ROUTE_OFFSET +0x160C )		// voltage of internal
#define		FPGA_VOL_AUX_REG			(BAR_ROUTE_OFFSET +0x1610 )		// vlotage of aux
#define		FPGA_VOL_BRAM_REG			(BAR_ROUTE_OFFSET +0x1614 )		// vlotage of bram

#define     NIC_FPGA_RTC_L				(BAR_ROUTE_OFFSET +0x1620 )	
#define     NIC_FPGA_RTC_H				(BAR_ROUTE_OFFSET +0x1624 )	


#define     STA_MON_TX_CNT				(BAR_ROUTE_OFFSET +0x2014 )
#if 0
#define     STA_PORT_INDEX				(BAR_ROUTE_OFFSET +0x2000 )
#define     STA_RX_START_CNT			(BAR_ROUTE_OFFSET +0x2004 )
#define     STA_RX_BAD_CNT				(BAR_ROUTE_OFFSET +0x2008 )
#define     STA_RX_OVF_CNT				(BAR_ROUTE_OFFSET +0x200C )
#define     STA_RX_CMMT_CNT				(BAR_ROUTE_OFFSET +0x2010 )
#define     STA_RX_EOF_CNT				(BAR_ROUTE_OFFSET +0x2014 )
#endif
//*****************************QCI
#define		QCI_PORT_INDEX				(BAR_ROUTE_OFFSET +0x3000 ) // Stream Filter对应端口号
#define		QCI_STR_SIP					(BAR_ROUTE_OFFSET +0x3004 ) // Source IP for Stream Identification
#define		QCI_STR_DSCP				(BAR_ROUTE_OFFSET +0x3008 ) // DSCP for Stream Identification
#define		QCI_ENABLE					(BAR_ROUTE_OFFSET +0x300C ) // Qci enable for the stream
#define		QCI_MAX_SDU_SIZE			(BAR_ROUTE_OFFSET +0x3010 ) 
#define		QCI_REF_GATE_ID				(BAR_ROUTE_OFFSET +0x3014 ) 
#define		QCI_REF_METER_ID			(BAR_ROUTE_OFFSET +0x3018 ) 
#define		PORT_QCI_ENABLE				(BAR_ROUTE_OFFSET +0x301C ) 
			
// Qci Stream Gate参数配置
// 按端口进行流门控配置
#define		QCI_GATE_ENABLE 			(BAR_ROUTE_OFFSET +0x3100 )		// Qci Gate Enable 
#define		QCI_GATE_BASETIME_NS		(BAR_ROUTE_OFFSET +0x3104 )		// Qci门控基准时间-纳秒
#define		QCI_GATE_BASETIME_S			(BAR_ROUTE_OFFSET +0x3108 ) // Qci门控基准时间-秒
#define		QCI_GATE_CYCLETIME			(BAR_ROUTE_OFFSET +0x310C ) // Qci门控表项循环周期-单位纳秒
#define		QCI_GATE_CYCLETIME_EXT		(BAR_ROUTE_OFFSET +0x3110 ) // CycleTime Extension - 单位纳秒
#define		QCI_GATE_LIST_LENGTH		(BAR_ROUTE_OFFSET +0x3114 )  
#define		QCI_ADMIN_GATE_STATES		(BAR_ROUTE_OFFSET +0x3118 )  
#define		QCI_GATE_GUARD_BAND			(BAR_ROUTE_OFFSET +0x311C ) 

#define		QCI_GATE_ENTRY_INDEX		(BAR_ROUTE_OFFSET +0x3120 ) 
#define		QCI_GATE_STATUS				(BAR_ROUTE_OFFSET +0x3124 ) // gate entry index + gate status
#define		QCI_GATE_TIME_INTERVAL		(BAR_ROUTE_OFFSET +0x3128 ) 

#define		QCI_GATE_CONFIG_CHANGE		(BAR_ROUTE_OFFSET +0x312C ) 
			
// Qci Stream Meter参数配置
// 按端口进行流量计配置
#define		QCI_METER_ID				(BAR_ROUTE_OFFSET +0x3200 )  		// 
#define		QCI_METER_CIR				(BAR_ROUTE_OFFSET +0x320C )
#define		QCI_METER_CBS 				(BAR_ROUTE_OFFSET +0x3208 ) 
//#define		QCI_METER_EIR				(BAR_ROUTE_OFFSET +0x3210 ) 
//#define		QCI_METER_EBS				(BAR_ROUTE_OFFSET +0x3214 ) 
#define		QCI_METER_CF_CM				(BAR_ROUTE_OFFSET +0x3210 ) 

#define     QCI_STATE_TYPE				(BAR_ROUTE_OFFSET +0x3300 ) 
#define     QCI_STATTE_COUNTER			(BAR_ROUTE_OFFSET +0x3304 ) 


//monitor
#define		MONITOR_IPORT_LOW			(BAR_ROUTE_OFFSET + 0x4A04)
#define		MONITOR_IPORT_HIGN			(BAR_ROUTE_OFFSET + 0x4A08)
#define		MONITOR_OPORT_LOW			(BAR_ROUTE_OFFSET + 0x4A0C)
#define		MONITOR_OPORT_HIGN			(BAR_ROUTE_OFFSET + 0x4A10)


#define QBV_PORT_INDX			(BAR_ROUTE_OFFSET +0x4000)
#define	QBV_GATE_ENABLE			(BAR_ROUTE_OFFSET +0x4004)
#define QBV_BASETIME_NS			(BAR_ROUTE_OFFSET +0x4008)
#define QBV_BASETIME_S			(BAR_ROUTE_OFFSET +0x400C)
#define QBV_CYCLE_TIME			(BAR_ROUTE_OFFSET +0x4010)
#define QBV_GUARD_BAND			(BAR_ROUTE_OFFSET +0x4014)  //使用使用是门的长度
#define QBV_GATE_STATUS			(BAR_ROUTE_OFFSET +0x4018)
#define QBV_TIME_INTERVAL		(BAR_ROUTE_OFFSET +0x401C)

#define QBV_CYCLE_TIME_EXT		(BAR_ROUTE_OFFSET +0x4020)
#define QBV_GATE_LIST_LENTH		(BAR_ROUTE_OFFSET +0x4024)
#define QBV_ADMIN_GATE_STATUS	(BAR_ROUTE_OFFSET +0x4028)
#define QBV_CONFIG_CHANGE		(BAR_ROUTE_OFFSET +0x402C)



//615逻辑改 20250825
#define	CBS_PORT_TXQ_INDX			(BAR_ROUTE_OFFSET +0x4100)
#define CBS_ENABLE					(BAR_ROUTE_OFFSET +0x4104)
#define	CBS_IDLE_SLOPE_LSB			(BAR_ROUTE_OFFSET +0x4108)
#define	CBS_IDLE_SLOPE_MSB			(BAR_ROUTE_OFFSET +0x410C)
#define	CBS_SEND_SLOPE_LSB			(BAR_ROUTE_OFFSET +0x4110)
#define	CBS_SEND_SLOPE_MSB			(BAR_ROUTE_OFFSET +0x4114)
#define	CBS_HI_CREDIT_LSB			(BAR_ROUTE_OFFSET +0x4118)
#define	CBS_HI_CREDIT_MSB			(BAR_ROUTE_OFFSET +0x411C)
#define	CBS_LO_CREDIT_LSB			(BAR_ROUTE_OFFSET +0x4120)
#define	CBS_LO_CREDIT_MSB			(BAR_ROUTE_OFFSET +0x4124)
#define	CBS_CDV_LAST_INDEX			(BAR_ROUTE_OFFSET +0x4128)
#define	CBS_CDV_LAST_VALUE_LSB		(BAR_ROUTE_OFFSET +0x412C)
#define	CBS_CDV_LAST_VALUE_MSB		(BAR_ROUTE_OFFSET +0x4130)
#define	CBS_TX_CLOCK_FERQ			(BAR_ROUTE_OFFSET +0x4134)
#define	CBS_TX_TKEEP				(BAR_ROUTE_OFFSET +0x4138)

//QCI
#define EP_PTP_RXQ_DEPTH		(BAR_ROUTE_OFFSET + 0x4400) //CPU接收PTP帧队列深度
#define EP_PTP_TXQ_DEPTH		(BAR_ROUTE_OFFSET + 0x4404) //CPU发送PTP帧队列深度
#define EP_ETH_RXQ_DEPTH		(BAR_ROUTE_OFFSET + 0x4408) //CPU接收普通帧队列深度
#define EP_ETH_TXQ_DEPTH		(BAR_ROUTE_OFFSET + 0x440C) //CPU发送普通帧队列深度
#define EP_IDLE_PTP_RXQ_INDEX	(BAR_ROUTE_OFFSET + 0x4500) //CPU配置PTP帧接收队列可用索引号
#define EP_CMMT_PTP_RXQ_STATUS	(BAR_ROUTE_OFFSET + 0x4504) //PTP接收队列状态，
										 //bit[31]：队列非空
										 //bit[15:0]：可读接收队列索引号
#define EP_IDLE_ETH_RXQ_INDEX	(BAR_ROUTE_OFFSET + 0x4508) //CPU配置普通帧接收队列可用索引号
#define EP_COMMT_ETH_RXQ_STATUS	(BAR_ROUTE_OFFSET + 0x450C) //CPU配置普通帧接收队列状态
#define EP_PTP_RXQ_BA 			(BAR_ROUTE_OFFSET + 0x4510) //PTP帧接收队列基地址
#define EP_ETH_RXQ_BA			(BAR_ROUTE_OFFSET + 0x4514) //普通帧接收队列基地址
#define EP_PTP_TX_DESC			(BAR_ROUTE_OFFSET + 0x4600) //CPU发送PTP帧描述符
										 //bit[15:0]： PTP帧字节长度
										 //bit[31:16]： PTP帧发送目的端口号
#define EP_PTP_TXQ_STATUS		(BAR_ROUTE_OFFSET + 0x4604) //PTP发送队列状态，CPU在发送PTP帧之前先读取该寄存器
										 //判断发送队列是否为满，获取发送队列索引
										 //bit[31]：队列满状态， 1-满， 0-非满
										 //bit[9:0]：当前可用发送队列索引号
										 //bit[20:10]：当前可用队列数量
#define EP_ETH_TX_LEN			(BAR_ROUTE_OFFSET + 0x4608) //CPU发送普通帧字节长度
#define EP_ETH_TXQ_STATUS		(BAR_ROUTE_OFFSET + 0x460C) //普通帧发送队列状态， CPU在发送普通帧之前先读取该寄存器
										 //判断发送队列是否为满，获取发送队列索引
										 //bit[31]：队列满状态， 1-满， 0-非满
										 //bit[9:0]：当前可用发送队列索引号
										 //bit[20:10]：当前可用队列数量
#define EP_PTP_TXQ_BA			(BAR_ROUTE_OFFSET + 0x4610) //PTP帧发送队列基地址
#define EP_ETH_TXQ_BA			(BAR_ROUTE_OFFSET + 0x4614) //普通帧发送队列基地址

#define SET_SYNC_CLOCK_NS		(BAR_ROUTE_OFFSET + 0x4800)
#define SET_SYNC_CLOCK_S		(BAR_ROUTE_OFFSET + 0x4804)
#define SET_SYNC_CLOCK_OFFSET	(BAR_ROUTE_OFFSET + 0x4808)
#define SET_PTP_PERIOD			(BAR_ROUTE_OFFSET + 0x480C)
#define SET_SYNC_STATUS			(BAR_ROUTE_OFFSET + 0x4810)

#define SET_LOCAL_CLOCK_NS		(BAR_ROUTE_OFFSET + 0x4820)
#define SET_LOCAL_CLOCK_S		(BAR_ROUTE_OFFSET + 0x4824)
#define SET_PTP_PERIOD_NS		(BAR_ROUTE_OFFSET + 0x4830)
#define SET_PTP_PERIOD_FNS		(BAR_ROUTE_OFFSET + 0x4834)
#define VEDOR_ID_REG			(BAR_ROUTE_OFFSET + 0x8000)

#define GE_PHY_LINK_STATUS		(BAR_ROUTE_OFFSET + 0x1300)
#define	XG_PHY_RX_STATUS		(BAR_ROUTE_OFFSET + 0x1304)
#define XG_PHY_TX_STATUS		(BAR_ROUTE_OFFSET + 0x1308)

#define tsn_hd_write32(addr,value)   				(*(volatile unsigned int *)addr = value)
#define tsn_hd_read32(addr)   						(*(volatile unsigned int *)addr)

typedef struct
{

	unsigned int minor_ver	: 8;
	unsigned int major_ver	: 4;
	unsigned int hour		: 5;
	unsigned int year		: 6;
	unsigned int month		: 4;
	unsigned int day		: 5;
	
	unsigned int versD		: 8;
	unsigned int versC		: 8;
	unsigned int versB		: 8;
	unsigned int versA		: 8;

}ST_LOGIC_VER_REG;

typedef struct
{
	unsigned int year;
	unsigned int month;
	unsigned int day;
	unsigned int hour;
	unsigned int min;
	unsigned int sec;
	
	unsigned int versD		: 8;
	unsigned int versC		: 8;
	unsigned int versB		: 8;
	unsigned int versA		: 8;

}ST_NIC_VER_REG;
typedef enum 
{
	QCI_STATE_TYPE_MATCH=  0,
	QCI_STATE_TYPE_MISMATCH=  1,
	QCI_STATE_TYPE_GATEDROP=  2,
	QCI_STATE_TYPE_OVERSIZEDROP=  3,
	QCI_STATE_TYPE_METERDROP=  4,
}QCI_STATE_TYPE_ENUM;

typedef enum 
{
	PTP_CH_TYPE_PTP=  0,
	PTP_CH_TYPE_EAP=  1
}PTP_CH_MSG_TYPE;

typedef struct {
	
	uint8_t  portIndex;
	uint32_t RxRrameCnt;
	uint32_t TxRrameCnt;
	uint32_t CRCErrCnt;
	uint32_t MinFrameErrCnt;
	uint32_t MaxFrameErrCnt;
	uint32_t gateErrCnt;
	uint32_t meterErrCnt;
	uint32_t overBufErrCnt;
}NIC_PORT_STATISTIC;

typedef struct {
	uint32_t gHwPtpRxqBar;
	uint32_t gHwPtpTxqBar;
	uint32_t gHwPtpRxDepth;
	uint32_t gHwPtpTxDepth;
	uint32_t gHwEthRxqBar;
	uint32_t gHwEthTxqBar;
	uint32_t gHwEthRxDepth;
	uint32_t gHwEthTxDepth;
	uint32_t portNum;
	uint32_t mportNum;
	uint32_t portNum1;
	uint32_t portNum10;
	ST_NIC_VER_REG logicVersion;
	ST_NIC_VER_REG driverVersion;
}NIC_DRV_HANDLE;

typedef enum{
	port_eap_success = 1,
	port_eap_failure =0
}PORT_EAP_STATE;


extern int32_t port_num_get_hw();
extern BOOL TSN_vendorid_get_hw();
extern uint32_t set_pci_bar0(uint32_t barAddr);

extern void routine_cfg_enable();
extern void routine_cfg_dis();
extern int32_t unicast_clear();
extern int32_t multicast_clear();
extern void unicast_set(uint64_t Dmac,uint32_t outPort);
extern void multicast_set(uint64_t Dmac,uint32_t outPortVec_H,uint32_t outPortVec_L);
extern void broadcast_cfg();

extern void cbs_cfg(uint32_t pt, uint32_t q, BOOL enalbe, uint32_t idle_slope, uint32_t send_slope, uint32_t hi_credit, uint32_t lo_credit);
extern void qbv_tab_cfg(uint32_t pt,BOOL guardBandEn, uint32_t gateStatus,uint32_t gateIndex,uint32_t gateTimeInterval);
extern void qbv_var_cfg(uint32_t pt, BOOL enalbe, uint32_t baseTime_s, uint32_t baseTime_ns, UINT32 cycleTime,BOOL guardBandEn,uint32_t table_len);
extern void qbv_tab_cfg_change();



extern void sync_tick_set(double rate_local);
extern void sync_offset_set(int32_t offset_ns);
extern void sync_time_set(uint32_t sysClock_s,uint32_t sysClock_ns);

extern int32_t ptp_msg_q_init(void);
extern int32_t eth_msg_q_init(void);
extern int32_t ptp_read_msg_io(uint8_t * pmsg, PTP_CH_MSG_TYPE *msgtype);
extern int32_t eth_read_msg_io(uint8_t * pmsg);
extern int32_t ptp_write_msg_io(const uint8_t * pmsg, const uint32_t len,const uint32_t dst,PTP_CH_MSG_TYPE msgtype);
extern int32_t eth_write_msg_io(const uint8_t * pmsg, const uint32_t len);

extern void qci_gate_tab_cfg(uint32_t pt,BOOL guardBandEn, uint32_t gateStatus,uint32_t gateIndex,uint32_t gateTimeInterval);
extern void qci_gate_tab_cfg_change() ;
extern void qci_gate_var_cfg(uint32_t pt, BOOL enalbe, uint32_t baseTime_s, uint32_t baseTime_ns, UINT32 cycleTime,BOOL guardBandEn,uint32_t table_len);

extern void qci_port_enable(uint32_t pt,BOOL enbale);
extern void qci_str_cfg(uint32_t pt,BOOL enbale,uint32_t sip,uint8_t PCP,uint32_t gateId,uint32_t meterId,uint32_t maxSdu);
extern void qci_meter_cfg(uint32_t pt,uint32_t meterId,uint32_t CBS,uint32_t CIR,uint32_t EBS  ,uint32_t EIR,uint32_t CF);
extern void fan_rate_set(uint32_t fanSpeed);
extern void logic_ver_show();
extern void iPortMonCfg();
extern void oPortMonCfg();
extern void mon_sta_show( );
extern int32_t port_num_get();
extern int32_t mport_num_get();
extern int32_t is_link_active(uint32_t portIndex);
extern int32_t nic_drv_init(NIC_DRV_HANDLE ** nicDrvHandle);
extern void get_port_statistic(uint8_t portIndex ,NIC_PORT_STATISTIC *portSta);
extern int32_t get_coretem();
extern uint64_t get_net_rtc();
extern void port_eap_enable_all();
extern void port_eap_disable_all();
extern void eap_portstate_set(uint32_t portIndex,PORT_EAP_STATE portEapState);
extern PORT_EAP_STATE eap_port_get(uint32_t portIndex);
extern NIC_DRV_HANDLE tsn_drv_handle;
#endif /* NIC_DRV_H_ */

/*
 * nic_comm.h
 *
 *  Created on: 2024��9��25��
 *      Author: 13723
 */

#ifndef NIC_COMM_H_
#define NIC_COMM_H_

#include "nic_platform.h"
#include "nic_ret.h"
#include "tsn_eth.h"
#include "nic_cfg.h"
#include "nic_comm.h"
#include "nic_drv.h"

#define TSN_SW_PORT_MAX_NUM	  		MAX_PORT_NUM

#define MAX_SOCKET_FD_NUM	  		0x10000
#define  SOCK_FD_VALID  			0x1      //true
#define  SOCK_FD_INVALID  			0x0		 //false

#define MSGQFREEADDR_RX8K    		0
#define MSGQFREEADDR_RX64K   		1
#define MSGQFREEADDR_NUM			2
#define ETH_MSGQ_DEPTH				(32)
#define ETH_MSGQADDR_DEPTH_8K		(512)
#define ETH_MSGQADDR_DEPTH_64K		(4)
#define ETH_ADDR_8K					(8*1024)
#define ETH_ADDR_64K				(64*1024)



#define COMM_SEM_TX_INDEX 			0
#define COMM_SEM_RX_INDEX 			1
#define COMM_SEM_PTP_TX_INDEX 		2
#define COMM_SEM_NUM    			3

#define TSN_AF_INET4    	 		2		//socket IP 
#define TSN_AF_PACKET    	 		0x11    //socket RAW

#define TSN_SOCK_DGRAM		 		2		//socket UDP
#define TSN_SOCK_RAW 				3		//socket RAW

#define TSN_IPPROTO_UDP				17		//UDP TYPE

#define ETH_TYPE_CTAG   	0x8100
#define ETH_TYPE_IP     	0x0800
#define ETH_TYPE_EAP    	0x888E
#define ETH_TYPE_RTAG   	0xF1C1
#define ETH_TYPE_PTP   		0x88F7

//mac ptp...
#define DMAC_PTP_H   		0x0180
#define DMAC_PTP_L   		0xC200000E

//set opt level
#define TSN_IPPROTO_IP		0
#define TSN_SOL_SOCKET		0xFFFF

//set opt type
#define TSN_IP_TOS  		3
#define TSN_SO_RCVBUF  		0x1002
#define TSN_SO_SNDBUF  		0x1001

//ptp msg dir
#define  PTP_TX_BACK_MSG_TYPE  		1
#define  PTP_RX_MSG_TYPE  			0

#define  MAX_PTP_FRAME_SIZE  		256
#define  ETH_MIN_SIZE  				60
#define  UDP_MAX_PAYLOAD_SIZE  		1472
#define  IP_MAX_PAYLOAD_SIZE  		1480


typedef struct  
{
    UINT8		sin_len;
    UINT8		sin_family;        /* AF_INET */
    UINT16		sin_port;          /* 16 bit TCP/UDP port in network endian */
    uint32_t 	sin_addr;
    char		sin_zero[8];       /* unused */
}TSN_sockaddr_in;

typedef struct  
{
	uint8_t		sa_len;		/* total length */
	uint8_t		sa_family;	/* address family */
	int8_t		sa_data[14];	/* actually longer; address value */
}TSN_sockaddr;

#define COMM_SLICE_SRC_NUM	8

typedef struct _SOCKET_INFO_
{
	uint16_t 	sinPort ;
	in_addr_t 	sinIpaddr;
	uint8_t 	sockPCP;
	uint16_t 	vlanId;
	BOOL 		validfd;
	BOOL 		validBind;
	BOOL 		ctagEn;
	uint16_t 	type;	  
	uint16_t 	protocol; 
	uint16_t 	sendLen;
	uint16_t 	recvLen;
	

#if 1
	uint32_t 	slicingCnt;
	uint32_t 	freeAddr[COMM_SLICE_SRC_NUM];
	uint32_t 	freeAddrIndex[COMM_SLICE_SRC_NUM];
	uint32_t 	freeAddrtype[COMM_SLICE_SRC_NUM];
	uint32_t 	sliceLenIp[COMM_SLICE_SRC_NUM];
	BOOL 	 	isSlicing[COMM_SLICE_SRC_NUM];
	uint32_t 	recvSliceIp[COMM_SLICE_SRC_NUM];
	uint16_t 	ipSeqID[COMM_SLICE_SRC_NUM];
#endif
	MsgQ_ID   	ethMsgQIdRx;
}SOCKET_INFO;

typedef struct _SOCKET_INFO_G_
{
	int32_t    		curMaxFdAdd1;
	SOCKET_INFO* 	socketFdInfo[MAX_SOCKET_FD_NUM] ;
}SOCKET_INFO_G;

typedef struct _IP_UDP_HEADER_
{
	uint8_t  vers_len;  
	uint8_t  TOS;      
	uint16_t ipLenTatol;
	uint16_t ipSeqID;
	uint16_t ipOffset;		
	uint8_t  TTL;
	uint8_t  protocol;
	uint16_t ipCheckSum;
	uint32_t srcIpaddr;
	uint32_t dstIpaddr;

	uint16_t srcUdpPort;
	uint16_t dstUdpPort;
	uint16_t udpFrameLen;
	uint16_t udpCheckSum;
}  __attribute__((packed)) IP_UDP_HEADER;

typedef struct _IP_HEADER_
{
	uint8_t  vers_len; 
	uint8_t  TOS;      
	uint16_t ipLenTatol;
	uint16_t ipSeqID;
	uint16_t ipOffset;	
	uint8_t  TTL;
	uint8_t  protocol;
	uint16_t ipCheckSum;
	uint32_t srcIpaddr;
	uint32_t dstIpaddr;
}  __attribute__((packed)) IP_HEADER;

typedef struct _UDP_HEADER_
{
	uint16_t srcUdpPort;
	uint16_t dstUdpPort;
	uint16_t udpFrameLen;
	uint16_t udpCheckSum;
}  __attribute__((packed)) UDP_HEADER;

typedef struct _ETH_HEADER_
{
	uint8_t   dmac[6];
	uint8_t   smac[6];
	uint16_t  ethType0;
}  __attribute__((packed)) ETH_HEADER;
typedef struct _ETH_CTAG_HEADER_
{
	uint16_t  vlanTag;  
	uint16_t  ethType1;
}  __attribute__((packed)) ETH_CTAG_HEADER;

typedef struct _ETH_RTAG_HEADER_
{
	uint16_t  resv0;
	uint16_t  sequeceID;
	uint16_t  ethType2;
}  __attribute__((packed)) ETH_RTAG_HEADER;

typedef struct _ETH_HEADER_ALL_
{
	uint8_t   dmac[6];
	uint8_t   smac[6];
	uint16_t  ethType0;
	ETH_CTAG_HEADER		ctag;
	ETH_RTAG_HEADER		rtag;
}  __attribute__((packed)) ETH_HEADER_ALL;

typedef struct _ETH_TSMP_HEADER_
{
	uint32_t  srcip;
	uint32_t  dstip;
	uint16_t  dstport;
	uint16_t  srcport;
	uint64_t  srcmac;
	uint32_t  bufferaddr;
	uint32_t  bufferLen;
}  __attribute__((packed)) ETH_TSMP_HEADER;

// 11.4 Message formats
typedef enum {
	T_SYNC = 0,
	T_DELAY_REQ,
	T_PDELAY_REQ = 2,
	T_PDELAY_RESP = 3,
	T_RESERVED_04,
	T_RESERVED_05,
	T_RESERVED_06,
	T_RESERVED_07,
	T_FOLLOW_UP = 8,
	T_DELAY_RESP,
	T_PDELAY_RESP_FOLLOW_UP = 10,
	T_ANNOUNCE,
	T_SIGNALING,
	T_MANAGEMENT,
	T_RESERVED_14,
	T_RESERVED_15,
} TsmpMsgTypeTsmp;

typedef enum {
	SYNC_TS = 0,
	PDELAY_REQ_TS ,
	PDELAY_RESP_TS ,
	GPTP_FRAME,
	FPGA_REGISTER,
	TSMP_DATA_RESV,
	TSMP_ALL_TS,
} PTPResDataTsmp;

typedef struct _ST_TSN_SW_STA_INFO_
{
	uint32_t esTxEthMsgtotal;
	uint32_t esTxEthMsgsta[MAX_SOCKET_FD_NUM];
	uint32_t esRxEthMsgtotal;
	uint32_t esRxEthMsgsta[MAX_SOCKET_FD_NUM];
	uint32_t ptpTxEthMsgtotal;
	uint32_t ptpTxEthMsgsta[MAX_SOCKET_FD_NUM];
	uint32_t ptpRxEthMsgtotal;
	uint32_t ptpRxEthMsgsta[MAX_SOCKET_FD_NUM];
	uint32_t ptpRxBackMsgtotal;
	uint32_t portTxMsgsta[TSN_SW_PORT_MAX_NUM];
	uint32_t portRxMsgsta[TSN_SW_PORT_MAX_NUM];

}ST_TSN_SW_STA_INFO;

typedef struct
{
	uint32_t localClk_ns;
    uint32_t localClk_s;
    uint32_t synClk_ns;
    uint32_t synClk_s;

} __attribute__((packed)) TsmpRecvHeader;

typedef struct MDPTPMsgHeader_tsmp {
	uint8_t 	dmac[6];
	uint8_t 	smac[6];
	uint16_t 	eth_type;
	uint8_t 	majorSdoId_messageType;
	uint8_t 	minorVersionPTP_versionPTP;
	uint16_t 	messageLength;
	uint8_t 	domainNumber;
	uint8_t 	minorSdoId;
	uint8_t 	flags[2];
	int64_t 	correctionField;
	uint8_t 	messageTypeSpecific[4];
	uint8_t 	sourcePortIdentity[10];
	uint16_t 	sequenceId;
	uint8_t 	control;
	int8_t 		logMessageInterval;
} __attribute__((packed)) MDPTPMsgHeader_tsmp;

extern int32_t TSN_comm_init();
extern int     TSN_recv_task_init();
extern int32_t eth_header_unpack(ETH_HEADER_ALL * ethHeader,uint64_t *srcmac,uint64_t *dstmac,uint16_t *ethType);
extern int32_t udp_header_pack(uint16_t  srcUdpPort,uint16_t dstUdpPort,UDP_HEADER *udp_header ,int32_t len);
extern void  	ip_header_pack(uint32_t srcIpaddr,uint32_t dstIpaddr,IP_HEADER *ipHeader ,int32_t len,uint16_t protocol,uint8_t PCP);
extern int32_t get_gptp_frame(uint8_t *buff,uint64_t *real_time,uint64_t *sys_real_time, uint16_t *msg_type,uint16_t *seq_id,uint8_t *msgDir,uint8_t *portid,uint8_t* domainID);  //
extern int32_t send_gptp_frame(TsmpMsgTypeTsmp ptpType,uint8_t *buffer, uint32_t length,uint32_t ptpPort);
extern int32_t TSN_socket(int32_t domain,int32_t type, int32_t protocol );
extern int32_t TSN_bind(int32_t sockfd,const TSN_sockaddr *addr, int32_t addrlen); /*addrlen == sizeof(servaddr)*/
extern int32_t TSN_setsockopt(int32_t sockfd,int32_t level,int32_t optname,int8_t * optval,int32_t optlen);
extern int32_t TSN_sendto(int32_t sockfd,void *msg,int32_t len,uint32_t flags,const TSN_sockaddr * to,int32_t  tolen);
extern int32_t TSN_recvfrom(int32_t sockfd,void *buf,int32_t len,uint32_t flags,TSN_sockaddr * from,int32_t  *fromlen);
extern int32_t TSN_recv_task_init(void);
extern int32_t eth_header_pack(ETH_HEADER_ALL * eth_header,uint64_t sMac,uint64_t dMac,uint16_t ethType,uint8_t pcp,uint16_t vlanid,BOOL ctag_en,BOOL rtag_en);
extern void    TSN_sock_show();
extern int32_t TSN_close(int32_t sockfd );
extern int32_t eth_header_pack_raw(ETH_HEADER * ethHeader,uint64_t sMac,uint64_t dMac,uint16_t ethType);
extern int32_t TSN_sendto_eap(int32_t sockfd,void *msg,int32_t len,uint32_t dstPort);
extern int32_t TSN_recvfrom_eap(int32_t sockfd,void *msg);  //MAX 1024 LEN
#endif /* NIC_COMM_H_ */

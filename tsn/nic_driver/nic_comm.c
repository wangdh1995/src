/*
 * nic_comm.c
 *
 *  Created on: 2024年9月25日
 *      Author: 13723
 */

#include "nic_comm.h"

OS_SEM_ID gSemIdComm[COMM_SEM_NUM] ={NULL,NULL};
OS_MSG_ID gMsgQFreeAddr[MSGQFREEADDR_NUM] ={NULL};
static SOCKET_INFO_G  gSocketInfo = {0,{NULL,NULL}};

uint32_t  tsn_stream_identify_map(uint32_t sockFd,uint32_t PCP,uint32_t ipAddr)
{
	uint32_t i = 0;
	for(i = 0; i < gTsnSwCfg.appCfgTsn.sendFlowIdNum; i ++)
	{
		if((gSocketInfo.socketFdInfo[sockFd]->validBind) && (ipAddr ==gTsnSwCfg.appCfgTsn.sendFlowMap[i].srcIp)  && (PCP ==gTsnSwCfg.appCfgTsn.sendFlowMap[i].dscp) )
		{
			gSocketInfo.socketFdInfo[sockFd]->vlanId = gTsnSwCfg.appCfgTsn.sendFlowMap[i].vlanId;
			break;
		}
	}
	if( i == gTsnSwCfg.appCfgTsn.sendFlowIdNum)
	{
		return SOCK_STREAM_MAP_ERROR;
	}
	return DRIVER_SUCCESS;
}


int32_t TSN_socket(int32_t domain,int32_t type, int32_t protocol )
{
	int32_t i = 0;
	int32_t sockfdCur = 0 ;
	int32_t retval = DRIVER_SUCCESS;

	switch(domain)
	{
	case TSN_AF_INET4:
		if(TSN_SOCK_DGRAM == type)
		{
			if( (protocol == 0) || (TSN_IPPROTO_UDP == protocol))
			{
				protocol = TSN_IPPROTO_UDP;
			}
			else
			{
				retval = SOCK_VAR_ERROR;
			}
		}
		else
		{
			retval= SOCK_VAR_ERROR;
		}

		break;
	case TSN_AF_PACKET:
		if( type == TSN_SOCK_RAW )
		{
			if(ETH_TYPE_EAP == protocol)
			{

			}
			else
			{
				retval= SOCK_VAR_ERROR;
			}
		}
		else
		{
			retval= SOCK_VAR_ERROR;
		}
		break;
	default:
		retval= SOCK_VAR_ERROR;
	}
	if(retval == DRIVER_SUCCESS)
	{
		for( i = 0 ; i < MAX_SOCKET_FD_NUM ; i++)
		{
			if(gSocketInfo.socketFdInfo[i] == NULL)
			{
				gSocketInfo.socketFdInfo[i] =(SOCKET_INFO *) malloc(sizeof(SOCKET_INFO));
				if(gSocketInfo.socketFdInfo[i] !=NULL)
				{
					bzero((void *)gSocketInfo.socketFdInfo[i],sizeof(SOCKET_INFO));
					sockfdCur= i;
					break;
				}
				else
				{
					retval = SOCK_NO_ACS_FD_ERROR;
				}
			}
			else
			{
				if(gSocketInfo.socketFdInfo[i]->validfd != SOCK_FD_VALID)
				{
					sockfdCur= i;
					break;
				}
			}
		}
		if(i >= MAX_SOCKET_FD_NUM)
		{
			retval = SOCK_NO_ACS_FD_ERROR; 
		}
		if(retval == DRIVER_SUCCESS)
		{
			if( (sockfdCur +1 ) > (gSocketInfo.curMaxFdAdd1) )
			{
				gSocketInfo.curMaxFdAdd1 = sockfdCur+1; 
			}
			gSocketInfo.socketFdInfo[sockfdCur]->type = type;
			gSocketInfo.socketFdInfo[sockfdCur]->protocol = protocol;
			gSocketInfo.socketFdInfo[sockfdCur]->validfd  = SOCK_FD_VALID;
			gSocketInfo.socketFdInfo[sockfdCur]->sendLen = ETH_ADDR_8K;
			gSocketInfo.socketFdInfo[sockfdCur]->recvLen = ETH_ADDR_8K;//default
			return sockfdCur;
		}

	}
	return retval;
}

void TSN_sock_show() //ALL
{
	int32_t i = 0;
	for (i = 0; i <  gSocketInfo.curMaxFdAdd1;i++)
	{
		if(gSocketInfo.socketFdInfo[i]->validfd )
		{
			printf("------------------------------\n");
			printf("--socke fd %d \n",i);
			printf("--socke bind valid %d \n",gSocketInfo.socketFdInfo[i]->validBind);
			printf("--socke type 0x%x \n",gSocketInfo.socketFdInfo[i]->type);
			printf("--socke protocol 0x%x \n",gSocketInfo.socketFdInfo[i]->protocol);
			printf("--socke sinPort 0x%x \n",gSocketInfo.socketFdInfo[i]->sinPort);
			printf("--socke sinIpaddr 0x%x \n",gSocketInfo.socketFdInfo[i]->sinIpaddr);
			printf("--socke pcp %d \n",gSocketInfo.socketFdInfo[i]->sockPCP);
		}
	}
	return;
}
int32_t TSN_close(int32_t sockfd )
{
	int32_t i = 0;
	int32_t retval = DRIVER_SUCCESS;
	
	if((sockfd >= MAX_SOCKET_FD_NUM)  || (sockfd >= gSocketInfo.curMaxFdAdd1))
	{
		retval = SOCK_NO_ACS_FD_ERROR;
	}
	else
	{
		if(	(gSocketInfo.socketFdInfo[sockfd] == NULL) || (gSocketInfo.socketFdInfo[sockfd]->validfd  != SOCK_FD_VALID))
		{
			retval = SOCK_NO_ACS_FD_ERROR;
		}
	}

	if(retval == DRIVER_SUCCESS)
	{
		if( gSocketInfo.socketFdInfo[sockfd]->validBind == SOCK_FD_VALID )
		{
			if(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx != NULL)
			{
				retval  = OS_MSGQ_DEL(gSocketInfo.socketFdInfo[i]->ethMsgQIdRx);
				if(retval == DRIVER_SUCCESS)
				{
					gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx =NULL;
				}
			}
		}
		if(retval == DRIVER_SUCCESS)
		{
			gSocketInfo.socketFdInfo[sockfd]->validBind = SOCK_FD_INVALID;
			gSocketInfo.socketFdInfo[sockfd]->validfd = SOCK_FD_INVALID;
			gSocketInfo.curMaxFdAdd1 = i;
			bzero((void *)gSocketInfo.socketFdInfo[sockfd] ,sizeof(SOCKET_INFO));
		}
	}
	
	return retval;
}

void strgen_uni_4char(int16_t index ,int8_t *str)
{
	int8_t charAsk2[]={'0','1','2','3','4','5','6','7','8','9'};
	uint8_t index0 =  (uint8_t) (index&0xF);
	uint8_t index1 =(uint8_t) ((index&0xF0)>>4) ;
	uint8_t index2 = (uint8_t) ((index&0xF00)>>8);
	uint8_t index3 =(uint8_t) ((index&0xF000)>>16);
	str[0] = charAsk2[index0];
	str[1] = charAsk2[index1];
	str[2] = charAsk2[index2];
	str[3] = charAsk2[index3];
	return;
}
int32_t TSN_bind(int32_t sockfd,const TSN_sockaddr *addr, int32_t addrlen) 
{
	const TSN_sockaddr_in * sockaddr_local= (TSN_sockaddr_in*)addr;
	in_addr_t sinIpaddr = 0;
	uint16_t sinPort = 0;
	int32_t i = 0;
	int32_t retVal = DRIVER_SUCCESS;
	int8_t msgQname[16] = {0};
	
	if(ETH_TYPE_EAP == gSocketInfo.socketFdInfo[sockfd]->protocol)
	{

	}
	else if(TSN_IPPROTO_UDP == gSocketInfo.socketFdInfo[sockfd]->protocol) //只支持UDP
	{
		if (addr != NULL)
		{
//			memcpy(&sinPort,&sockaddr_local->sa_data[0],sizeof(uint16_t));
//			memcpy(&sinIpaddr,&sockaddr_local->sa_data[2],sizeof(in_addr_t));
			sinPort = sockaddr_local->sin_port;
			sinIpaddr = sockaddr_local->sin_addr;
			for(i = 0; i < gSocketInfo.curMaxFdAdd1; i++ )
			{
				if(TSN_IPPROTO_UDP == gSocketInfo.socketFdInfo[i]->protocol && gSocketInfo.socketFdInfo[i]->validBind &&
						(sinPort == gSocketInfo.socketFdInfo[i]->sinPort)&& (sinIpaddr == gSocketInfo.socketFdInfo[i]->sinIpaddr) )
				{
					retVal = SOCK_UDP_PORT_REPEAT_ERROR;/*端口重复*/
				}
			}
			gSocketInfo.socketFdInfo[sockfd]->sinPort = sinPort;
			gSocketInfo.socketFdInfo[sockfd]->sinIpaddr = sinIpaddr;
		}
		else
		{
			retVal = SOCK_ADDR_NULL_ERROR;
		}
	}
	else
	{
		/*无需处理*/
	}

	if(retVal == DRIVER_SUCCESS)
	{
		if(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx == NULL)
		{
			strgen_uni_4char((int16_t)sockfd,msgQname);
			retVal = OS_MSGQ_CREATE((ACoreOs_name)msgQname,ETH_MSGQ_DEPTH,sizeof(ETH_TSMP_HEADER),gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx);
			if(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx == NULL)
			{
				retVal = SOCK_MSGQ_CREATE_ERROR;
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
		if(retVal == DRIVER_SUCCESS)
		{
			gSocketInfo.socketFdInfo[sockfd]->validBind = SOCK_FD_VALID;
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
	return retVal;
}


int32_t TSN_setsockopt(int32_t sockfd,int32_t level,int32_t optname,int8_t * optval,int32_t optlen)
{
	uint32_t PCP ;
	uint32_t size;
	int32_t retval = 0;
	if(optval == NULL)
	{
		return SOCK_VAR_ERROR;
	}
	switch(level)
	{
		case TSN_IPPROTO_IP:
			if(optname == TSN_IP_TOS)
			{
				PCP = *(uint8_t *)optval;
				gSocketInfo.socketFdInfo[sockfd]->sockPCP = PCP;
				retval = tsn_stream_identify_map(sockfd,gSocketInfo.socketFdInfo[sockfd]->sockPCP,gSocketInfo.socketFdInfo[sockfd]->sinIpaddr);
				if(retval != DRIVER_SUCCESS)
				{
					gSocketInfo.socketFdInfo[sockfd]->ctagEn =false;
				}
				else
				{
					gSocketInfo.socketFdInfo[sockfd]->ctagEn =true;
				}

				retval= DRIVER_SUCCESS;
			}
			else
			{
				retval = SOCK_VAR_ERROR;
			}
			break;
		case TSN_SOL_SOCKET:
			if(optname == TSN_SO_RCVBUF)
			{
				if(optlen == 4)
				{
					size =  *(uint32_t *)optval;
					gSocketInfo.socketFdInfo[sockfd]->recvLen = size;

				}
				else
				{
					retval = SOCK_VAR_ERROR;
				}
			}
			else if(optname == TSN_SO_SNDBUF)
			{
				if(optlen == 4)
				{
					size =  *(uint32_t *)optval;
					gSocketInfo.socketFdInfo[sockfd]->sendLen = size;

				}
				else
				{
					retval = SOCK_VAR_ERROR;
				}
			}
			else
			{
				retval = SOCK_VAR_ERROR;
			}
			break;
		default:
			retval = SOCK_VAR_ERROR;
	}
	return retval;
}


int32_t udp_header_pack(uint16_t  srcUdpPort,uint16_t dstUdpPort,UDP_HEADER *udpHeader ,int32_t len)
{
	udpHeader->srcUdpPort = tsn_btol_16(srcUdpPort);
	udpHeader->dstUdpPort = tsn_btol_16(dstUdpPort);
	udpHeader->udpFrameLen = tsn_btol_16(len+sizeof(UDP_HEADER));
	udpHeader->udpCheckSum = 0; 
	return DRIVER_SUCCESS;
}
uint16_t ip_header_checksum(uint16_t * buffer,uint32_t size)
{
	uint32_t chesum_r = 0;
	uint16_t check_base;
	while(size > 1)
	{
		check_base = *buffer;
		chesum_r+=tsn_btol_16(check_base);
		size-= sizeof(uint16_t);
		buffer++;
	}
	if(size ==1)
	{
		chesum_r=chesum_r + *(uint8_t*) (buffer);
	}
	while((chesum_r >> 16) != 0)
	{
		chesum_r+= (chesum_r >> 16) +(chesum_r &0xFFFF);
	}
	return (uint16_t)(~chesum_r &0xFFFF);
}

void ip_header_pack(uint32_t srcIpaddr,uint32_t dstIpaddr,IP_HEADER *ipHeader ,int32_t len,uint16_t protocol,uint8_t PCP)
{
	static uint16_t ipSeqID = 0;
//	sw only have one ip
	uint16_t * pCharSum= NULL;
	bzero((void *)ipHeader,sizeof(IP_HEADER));
	ipHeader->vers_len = 4<<4 | (sizeof(IP_HEADER)/4);
	ipHeader->TOS=PCP<<2;  //TO BE CHECK

	ipHeader->ipSeqID =tsn_btol_16(ipSeqID);
	ipSeqID++;
	ipHeader->TTL = 8;
	if(TSN_IPPROTO_UDP == protocol)
	{
		ipHeader->protocol= (uint8_t)TSN_IPPROTO_UDP;
		if(len >( IP_MAX_PAYLOAD_SIZE ))
		{
			ipHeader->ipLenTatol =tsn_btol_16( IP_MAX_PAYLOAD_SIZE + sizeof(IP_HEADER));  
			ipHeader->ipOffset =tsn_btol_16(0x1<<13|0);
		}
		else
		{
			ipHeader->ipLenTatol =tsn_btol_16( len + sizeof(IP_HEADER));  
			ipHeader->ipOffset =tsn_btol_16(0x0<<13|0);
		}
	}
	ipHeader->srcIpaddr= tsn_btol_32(srcIpaddr);
	ipHeader->dstIpaddr= tsn_btol_32(dstIpaddr);
	pCharSum = (uint16_t*)ipHeader;
	ipHeader->ipCheckSum =tsn_btol_16(ip_header_checksum(pCharSum,sizeof(IP_HEADER)));
	return;
}

//inhernt the befor head
void ip_slice_pack(IP_HEADER *ipHeader ,int32_t lenRemain,int32_t lenTotal)
{
	uint16_t * pCharSum= NULL;
	uint16_t offset = (lenTotal - lenRemain)/8 + sizeof(UDP_HEADER)/8;
	if(lenRemain > IP_MAX_PAYLOAD_SIZE)
	{
		ipHeader->ipLenTatol =tsn_btol_16( IP_MAX_PAYLOAD_SIZE + sizeof(IP_HEADER));
		ipHeader->ipOffset =tsn_btol_16(0x1<<13|offset);
	}
	else
	{
		ipHeader->ipLenTatol =tsn_btol_16( lenRemain + sizeof(IP_HEADER));
		ipHeader->ipOffset =tsn_btol_16(0x0<<13|offset);

	}
	ipHeader->ipCheckSum = 0;
	pCharSum = (uint16_t*)ipHeader;
	ipHeader->ipCheckSum =tsn_btol_16(ip_header_checksum(pCharSum,sizeof(IP_HEADER)));
	return;
}

int32_t eth_header_pack_raw(ETH_HEADER * ethHeader,uint64_t sMac,uint64_t dMac,uint16_t ethType)
{
	uint16_t mac_h;
	uint32_t mac_l;
	mac_h = tsn_btol_16((uint16_t) ((dMac>>32)&0xFFFF) );
	mac_l = tsn_btol_32((uint32_t)(dMac &0xFFFFFFFF));
	memcpy(&ethHeader->dmac[0], &mac_h, sizeof(mac_h));
	memcpy(&ethHeader->dmac[2], &mac_l, sizeof(mac_l));

	mac_h = tsn_btol_16((uint16_t) ((sMac>>32)&0xFFFF) );
	mac_l = tsn_btol_32((uint32_t)(sMac &0xFFFFFFFF));
	memcpy(&ethHeader->smac[0], &mac_h, sizeof(mac_h));
	memcpy(&ethHeader->smac[2], &mac_l, sizeof(mac_l));

	ethHeader->ethType0=tsn_btol_16(ethType);
	return sizeof(ETH_HEADER);
}
void ctag_header_pack(ETH_CTAG_HEADER * ctagHeader,uint8_t pcp,uint16_t vlanId,uint16_t ethType)
{
	ctagHeader->vlanTag =tsn_btol_16  (((uint32_t)pcp&0x7) <<29 | (uint32_t)(vlanId&0xFFF));
	ctagHeader->ethType1 =tsn_btol_16(ethType);
	return;
}

//no need
void rtag_header_pack(ETH_RTAG_HEADER * rtagHeader,uint16_t ethType)
{
	rtagHeader->sequeceID = 0;
	rtagHeader->ethType2 =tsn_btol_16(ethType);
	return;
}
int32_t eth_header_pack(ETH_HEADER_ALL * ethHeader,uint64_t sMac,uint64_t dMac,uint16_t ethType,uint8_t pcp,uint16_t vlanId,BOOL ctagEn,BOOL rtagEn)
{
	if(ctagEn)
	{
		eth_header_pack_raw((ETH_HEADER *)ethHeader,sMac,dMac,ETH_TYPE_CTAG);
		if(rtagEn)
		{
			ctag_header_pack(&ethHeader->ctag,pcp,vlanId,ETH_TYPE_RTAG);

			rtag_header_pack(&ethHeader->rtag,ethType);
			return (sizeof(ETH_HEADER) + sizeof(ETH_CTAG_HEADER) + sizeof(ETH_RTAG_HEADER));
		}
		else
		{
			ctag_header_pack(&ethHeader->ctag,pcp,vlanId,ethType);
			return (sizeof(ETH_HEADER) + sizeof(ETH_CTAG_HEADER));
		}
	}
	else
	{
		eth_header_pack_raw((ETH_HEADER *)ethHeader,sMac,dMac,ethType);
		return sizeof(ETH_HEADER);
	}
}

void eth_header_unpack_raw(ETH_HEADER * ethHeader,uint64_t *srcmac,uint64_t *dstmac,uint16_t *ethType)
{
	int i = 0;
	(*srcmac) = 0;
	(*dstmac) = 0;
	for(i = 0;i < 6; i++)
	{
		(*srcmac) = *(srcmac)<<8;
		(*srcmac)|=ethHeader->smac[i];
		(*dstmac) = *(dstmac)<<8;
		(*dstmac)|=ethHeader->dmac[i];

	}
	(*ethType) = tsn_btol_16 (ethHeader->ethType0);
	return;
}

void ctag_header_unpack(ETH_CTAG_HEADER * ctagHeader,uint8_t* pcp,uint16_t* vlanid,uint16_t *ethType)
{
	*ethType =tsn_btol_16 ( ctagHeader->ethType1) ;
	*pcp = (tsn_btol_16(ctagHeader->vlanTag))>>5;
	return;
}

void rtag_header_unpack(ETH_RTAG_HEADER * rtagHeader,uint16_t* ethType)
{
	*ethType =tsn_btol_16 ( rtagHeader->ethType2) ;
	return;
}

int32_t eth_header_unpack(ETH_HEADER_ALL * ethHeader,uint64_t *srcmac,uint64_t *dstmac,uint16_t *ethType)
{
	eth_header_unpack_raw((ETH_HEADER*)ethHeader,srcmac,dstmac,ethType);
	printf("ethType 0x%x \n",*ethType);
	if((*ethType) == ETH_TYPE_CTAG)
	{
		uint8_t pcp = 0;
		ctag_header_unpack(&ethHeader->ctag,&pcp,NULL,ethType);
		if(*ethType == ETH_TYPE_RTAG)
		{
			rtag_header_unpack(&ethHeader->rtag,ethType);
			return sizeof(ETH_HEADER_ALL);
		}
		else
		{
			return sizeof(ETH_CTAG_HEADER)+sizeof(ETH_HEADER);
		}
	}
	else if((*ethType) == ETH_TYPE_IP)
	{
		return sizeof(ETH_HEADER);
	}
	else if((*ethType) == ETH_TYPE_EAP)
	{
		return sizeof(ETH_HEADER);
	}
	else
	{
		return PKT_UNKOWN_ETH_TYPE_ERROR;
	}
}

void ip_header_unpack(uint32_t *srcIpaddr,uint32_t *dstIpaddr,uint16_t *len,uint8_t *protocol,uint16_t *ipOffset,uint16_t *sequnceId,IP_HEADER *ipHeader)
{
	*srcIpaddr = tsn_btol_32(ipHeader->srcIpaddr);
	*dstIpaddr = tsn_btol_32(ipHeader->dstIpaddr);
	*len = tsn_btol_16(ipHeader->ipLenTatol);
	*protocol = (ipHeader->protocol);
	*ipOffset =tsn_btol_16(ipHeader->ipOffset);
	*sequnceId =tsn_btol_16(ipHeader->ipSeqID);
	return;
}

void udp_header_unpack(uint16_t * srcUdpPort,uint16_t *dstUdpPort,uint16_t *len,UDP_HEADER *udpHeader)
{
	*srcUdpPort = tsn_btol_16(udpHeader->srcUdpPort);
	*dstUdpPort = tsn_btol_16(udpHeader->dstUdpPort);
	*len = tsn_btol_16(udpHeader->udpFrameLen);
	return;
}

int32_t TSN_comm_init()
{
	int32_t retVal = 0;
	int32_t i = 0;
	uint32_t q_addr;
	bzero((char*)&gSocketInfo,sizeof(SOCKET_INFO_G));

	retVal = OS_SEM_CREATE((unsigned char*)"semID_TX",gSemIdComm[COMM_SEM_TX_INDEX]);
	if(retVal != OS_SUCCESS)
	{
		return SOCK_SEM_CREATE_ERROR;
	}
	retVal = OS_SEM_CREATE((unsigned char*)"semID_RX",gSemIdComm[COMM_SEM_RX_INDEX]);
	if(retVal != OS_SUCCESS)
	{
		return SOCK_SEM_CREATE_ERROR;
	}
	retVal = OS_SEM_CREATE((unsigned char*)"semID_PTP_RX",gSemIdComm[COMM_SEM_PTP_TX_INDEX]);
	if(retVal != OS_SUCCESS)
	{
		return SOCK_SEM_CREATE_ERROR;
	}
	
	
	retVal = OS_MSGQ_CREATE((ACoreOs_name)"MSGQRX8K",ETH_MSGQADDR_DEPTH_8K,sizeof(uint32_t), gMsgQFreeAddr[MSGQFREEADDR_RX8K]);
	if((gMsgQFreeAddr[MSGQFREEADDR_RX8K] == NULL) || (retVal!=OS_SUCCESS))
	{
		gMsgQFreeAddr[MSGQFREEADDR_RX8K] = NULL;
		return SOCK_SEM_CREATE_ERROR;
	}
	retVal = OS_MSGQ_CREATE((ACoreOs_name)"MSGQRX64K",ETH_MSGQADDR_DEPTH_64K,sizeof(uint32_t), gMsgQFreeAddr[MSGQFREEADDR_RX64K]);
	if((gMsgQFreeAddr[MSGQFREEADDR_RX64K] == NULL)|| (retVal!=OS_SUCCESS))
	{
		gMsgQFreeAddr[MSGQFREEADDR_RX64K] = NULL;
		return SOCK_SEM_CREATE_ERROR;
	}
	for(i = 0; i < ETH_MSGQADDR_DEPTH_8K;i++  )
	{
		q_addr = (uint32_t)OS_DMA_MALLOC(8*1024+1024);
		if(q_addr == 0)
		{
			return BUFF_DMA_MALLOC_ERROR;
		}
		retVal  = OS_MSGQ_SEND(gMsgQFreeAddr[MSGQFREEADDR_RX8K],q_addr,sizeof(uint32_t));
		if(retVal != 0)
		{
			return BUFF_MSGQ_SEND_ERROR;
		}
	}
	for(i = 0; i < ETH_MSGQADDR_DEPTH_64K;i++  )
	{
		q_addr = (uint32_t)OS_DMA_MALLOC(64*1024+1024);
		if(q_addr == 0)
		{
			return BUFF_DMA_MALLOC_ERROR;
		}
//		printf("q_addr 0x%x \n",q_addr);
		retVal  = OS_MSGQ_SEND(gMsgQFreeAddr[MSGQFREEADDR_RX64K],q_addr,sizeof(uint32_t));
		if(retVal != 0)
		{
			return BUFF_MSGQ_SEND_ERROR;
		}
	}
	return DRIVER_SUCCESS;
}

int32_t TSN_sendto_raw(int32_t sockfd,void *msg,int32_t len,uint32_t flags,const TSN_sockaddr * to,int32_t  tolen)
{
	int32_t i = 0;
	int32_t retval;
	uint8_t buffer[ETH_BLK_SIZE] = {0};
	uint8_t* buffMsg = buffer;
	const TSN_sockaddr_in * sockaddr_local= (TSN_sockaddr_in *)to;
	in_addr_t ipAddr = 0;
	uint16_t udpPort = 0;
	uint64_t  dMac = 0;
	IP_HEADER ipHeader;
	UDP_HEADER udpHeader;
	ETH_HEADER_ALL  ethHeader;
	uint32_t ethHeaderLen;
	uint32_t lenTotal = 0;
	uint32_t lenRemain = 0;
	uint32_t msgIoSendLen = 0;
	
	if( (sockfd  <  0) || (sockfd >= MAX_SOCKET_FD_NUM) )
	{
		return SOCK_NO_SUCH_FD_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	if(msg == NULL)
	{
		return COMM_BUFFER_NULL_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	if(gSocketInfo.socketFdInfo[sockfd]->validfd && gSocketInfo.socketFdInfo[sockfd]->validBind )
	{

	}
	else
	{
		return SOCK_NO_SUCH_FD_ERROR;
	}

	if(len > gSocketInfo.socketFdInfo[sockfd]->sendLen )
	{
		return COMM_BUFFER_OVER_LEN_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	switch(gSocketInfo.socketFdInfo[sockfd]->type)
	{
		case TSN_SOCK_DGRAM:
			if((gSocketInfo.socketFdInfo[sockfd]->protocol == TSN_IPPROTO_UDP))
			{
				if(sockaddr_local == NULL)
				{
					return COMM_BUFFER_NULL_ERROR;
				}
				ipAddr = sockaddr_local->sin_addr;
				udpPort = sockaddr_local->sin_port;

				if(ipAddr == gTsnSwCfg.appCfgTsn.srcIp)
				{
					dMac = gTsnSwCfg.appCfgTsn.srcMac;
//					printf("self loop ip \n");
				}
				else if(ipAddr  ==  0xE0E00000)
				{
					dMac = 0xFFFFFFFFFFFF;
				}
				else if(((ipAddr>>24) & 0xFF) <=223) //use 10.
				{
					for(i = 0; i <gTsnSwCfg.appCfgTsn.dstIpMacNum ; i++ )
					{
						if(ipAddr == gTsnSwCfg.appCfgTsn.dstIpMac[i].ip)
						{
							dMac = gTsnSwCfg.appCfgTsn.dstIpMac[i].mac;
							break;
						}
					}
				}
				else if( ((ipAddr>>24) & 0xFF)>=224 && ((ipAddr>>24)& 0xFF)<=239 )
				{
					for(i = 0; i <gTsnSwCfg.appCfgTsn.multiIpMacNum ; i++ )
					{
						if(ipAddr == gTsnSwCfg.appCfgTsn.multiIpMac[i].ip)
						{
							dMac = gTsnSwCfg.appCfgTsn.multiIpMac[i].mac;
							break;
						}
					}
				}
				if(dMac == 0  )
				{
					return SOCK_NO_SUCH_IP_ERROR;
				}
//				dMac = 0x03603a0200FD;
				udp_header_pack(gSocketInfo.socketFdInfo[sockfd]->sinPort,udpPort,&udpHeader,len);
				ip_header_pack(gSocketInfo.socketFdInfo[sockfd]->sinIpaddr,ipAddr,&ipHeader ,len+sizeof(UDP_HEADER),gSocketInfo.socketFdInfo[sockfd]->protocol,
						gSocketInfo.socketFdInfo[sockfd]->sockPCP);
//				ethHeaderLen = eth_header_pack(&ethHeader,gTsnSwCfg.appCfgTsn.srcMac,dMac,ETH_TYPE_IP,gSocketInfo.socketFdInfo[sockfd]->sockPCP,
//												gSocketInfo.socketFdInfo[sockfd]->vlanId,gSocketInfo.socketFdInfo[sockfd]->ctagEn,false);
				ethHeaderLen = eth_header_pack(&ethHeader,gTsnSwCfg.appCfgTsn.srcMac,dMac,ETH_TYPE_IP,gSocketInfo.socketFdInfo[sockfd]->sockPCP,
												gSocketInfo.socketFdInfo[sockfd]->vlanId,gSocketInfo.socketFdInfo[sockfd]->ctagEn,true);
				if( (len+sizeof(UDP_HEADER)) > IP_MAX_PAYLOAD_SIZE )
				{
					lenTotal = lenRemain =len;
					len = IP_MAX_PAYLOAD_SIZE-sizeof(UDP_HEADER);
				}
				else
				{
					lenTotal = lenRemain =  len;
					len = len;
				}
				memcpy((uint8_t*)buffMsg,&ethHeader,ethHeaderLen);
				buffMsg = buffMsg+ethHeaderLen;
				memcpy((uint8_t*)(buffMsg) ,&ipHeader,sizeof(IP_HEADER));
				buffMsg = buffMsg + sizeof(IP_HEADER);
				memcpy((uint8_t*)(buffMsg) ,&udpHeader,sizeof(UDP_HEADER));
				buffMsg = buffMsg + sizeof(UDP_HEADER);
				memcpy(buffMsg,(uint8_t*)msg,len);
				msgIoSendLen =len + ethHeaderLen + sizeof(IP_HEADER)+sizeof(UDP_HEADER);

				while(1)
				{
					if(msgIoSendLen < ETH_MIN_SIZE)
					{
						msgIoSendLen =ETH_MIN_SIZE;
					}
					else
					{
						/*无需处理*/
					}
					retval = eth_write_msg_io((uint8_t*)buffer,msgIoSendLen);
					if(retval == 0)
					{
						lenRemain = lenRemain - len; 
						msg = msg +len; 
						if(lenRemain > IP_MAX_PAYLOAD_SIZE)
						{
							len =IP_MAX_PAYLOAD_SIZE;
						}
						else if(lenRemain <= 0)
						{
							break;
						}
						else
						{
							len =lenRemain;
						}
						
						ip_slice_pack(&ipHeader,lenRemain,lenTotal);
						msgIoSendLen =len + ethHeaderLen + sizeof(IP_HEADER);
						buffMsg = buffer;
//						memcpy(buffMsg,&ethHeader,ethHeaderLen);
						buffMsg = buffMsg +ethHeaderLen;
						memcpy(buffMsg,&ipHeader ,sizeof(IP_HEADER));
						buffMsg = buffMsg +sizeof(IP_HEADER);
						memcpy(buffMsg,msg,len);
					}
					else
					{
						OS_DELAY(1);
					}
				}
			}
			else
			{
				return SOCK_UNKOWN_SOCK_TYPE_ERROR;
			}
			break;
		case TSN_SOCK_RAW:
			buffMsg = buffer;
			memcpy(buffMsg ,msg,len);
			if(len < ETH_MIN_SIZE)
			{
				len =ETH_MIN_SIZE;
			}
			else
			{
				/*无需处理*/
			}
			retval = eth_write_msg_io((uint8_t*)buffer,len);
			if(retval != 0)
			{
				return retval;
			}
			break;
		default:
			return SOCK_UNKOWN_SOCK_TYPE_ERROR;
	}
	return len;
}

int32_t TSN_sendto(int32_t sockfd,void *msg,int32_t len,uint32_t flags,const TSN_sockaddr * to,int32_t  tolen)
{
	int32_t retval = 0;
	if(OS_SUCCESS != OS_SEM_TAKE(gSemIdComm[0]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	retval = TSN_sendto_raw(sockfd,msg,len,flags,to,tolen);

	if(OS_SUCCESS != OS_SEM_FREE(gSemIdComm[0]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	return retval;
}

void TSN_recv(void)
{
	int32_t retval = 0;
	uint32_t freeAddr = 0;
	uint32_t freeAddrIndex = 0;
	uint32_t freeAddrtype = 0;
	uint32_t freeAddrLen = 0;
	uint8_t  buffer[ETH_BLK_SIZE];
	ETH_TSMP_HEADER tsmpHeader;
	ETH_HEADER_ALL ethHeader;
	IP_HEADER ipheader;
	UDP_HEADER udpheader;
	int32_t sockfd = 0;
	int32_t i = 0, j = 0;
	uint16_t framelen = 0;
	uint32_t paylaodLen = 0;
	uint32_t srcIpaddr = 0;
	uint32_t dstIpaddr = 0;
	uint16_t  srcUdpPort = 0;
	uint16_t dstUdpPort = 0;
	uint64_t srcmac = 0;
	uint64_t dstmac = 0;
	uint16_t ethType = 0;
	uint8_t udpType = 0;
	int32_t macLen = 0;

	uint16_t ipOffset;
	uint16_t ipseqid;
	uint8_t* pchar;
	while(1)
	{
		freeAddr =0;
		retval = eth_read_msg_io(buffer);
		if(retval != DRIVER_SUCCESS)
		{
			OS_DELAY(5); 
			continue;
		}

		memcpy(&ethHeader,buffer,sizeof(ETH_HEADER_ALL));
		macLen = eth_header_unpack(&ethHeader,&srcmac,&dstmac,&ethType);
//		printf("AAA recved dstmac 0x%llx  srcmac 0x%llx \n",dstmac,srcmac);

		if(ethType == ETH_TYPE_IP)   
		{
			memcpy(&ipheader,buffer+macLen,sizeof(IP_HEADER));

			ip_header_unpack(&srcIpaddr,&dstIpaddr,&framelen,&udpType,&ipOffset,&ipseqid,&ipheader);
			if(udpType ==TSN_IPPROTO_UDP)
			{
				if( ((ipOffset>>13)&0x1) == 0x1  && ((ipOffset&0x1fff) == 0) )  //if first frame
				{
//					printf("AAA\n");
					memcpy(&udpheader,buffer + macLen + sizeof(IP_HEADER),sizeof(UDP_HEADER));
//					printf("AAA0\n");
					udp_header_unpack(&srcUdpPort,&dstUdpPort,&framelen,&udpheader);
					pchar =buffer +macLen+sizeof(IP_HEADER)+sizeof(UDP_HEADER);
									
					for(i = 0; i < gSocketInfo.curMaxFdAdd1 ; i++ )
					{
						if(gSocketInfo.socketFdInfo[i]->validfd && (dstUdpPort == gSocketInfo.socketFdInfo[i]->sinPort)
								&&gSocketInfo.socketFdInfo[i]->validBind  && ( dstIpaddr == gSocketInfo.socketFdInfo[i]->sinIpaddr))
						{
							sockfd = i;
							break;
						}
					}
					if(i >= gSocketInfo.curMaxFdAdd1)
					{
						continue;
					}
					
					
					if(framelen > ETH_ADDR_8K)
					{
						freeAddrtype = MSGQFREEADDR_RX64K;
					}
					else
					{
						freeAddrtype = MSGQFREEADDR_RX8K;
					}
					//find cur known && matched ip  loc the index to be calc
					
					for(i = 0 ; i< COMM_SLICE_SRC_NUM;i++)
					{
						if(gSocketInfo.socketFdInfo[sockfd]->recvSliceIp[i] == srcIpaddr)
						{
							break;
						}
					}
					if(i < COMM_SLICE_SRC_NUM)
					{
						freeAddrIndex = i;
					}
					else
					{
						for(i = 0 ; i< COMM_SLICE_SRC_NUM;i++)
						{
							if(gSocketInfo.socketFdInfo[sockfd]->isSlicing[i] == false)
							{
								break;
							}
						}
						if(i < COMM_SLICE_SRC_NUM)
						{
							freeAddrIndex = i;
						}
						else
						{
							continue;//
						}
					}
					if(freeAddrIndex+1 > gSocketInfo.socketFdInfo[sockfd]->slicingCnt)
					{
						gSocketInfo.socketFdInfo[sockfd]->slicingCnt = freeAddrIndex+1;
					}
					if(!gSocketInfo.socketFdInfo[sockfd]->isSlicing[freeAddrIndex])
					{
						retval = OS_MSGQ_RECV(gMsgQFreeAddr[freeAddrtype],freeAddr,freeAddrLen);
						if(retval != 0)
						{
							continue;
						}
//						printf("AAA0.2 freeAddr 0x%x retval %d\n", freeAddr,retval);

						gSocketInfo.socketFdInfo[sockfd]->freeAddrtype[freeAddrIndex] = freeAddrtype;
						gSocketInfo.socketFdInfo[sockfd]->isSlicing[freeAddrIndex] = true;
						gSocketInfo.socketFdInfo[sockfd]->freeAddr[freeAddrIndex] = freeAddr;
						gSocketInfo.socketFdInfo[sockfd]->ipSeqID[freeAddrIndex] = ipseqid;
						gSocketInfo.socketFdInfo[sockfd]->sliceLenIp[freeAddrIndex] = framelen-sizeof(UDP_HEADER);
						gSocketInfo.socketFdInfo[sockfd]->recvSliceIp[freeAddrIndex] = srcIpaddr;
					}
					else
					{
//						printf("AAA0.1  gSocketInfo.socketFdInfo[sockfd]->freeAddr[freeAddrIndex] 0x%x\n", gSocketInfo.socketFdInfo[sockfd]->freeAddr[freeAddrIndex]);

						freeAddr = gSocketInfo.socketFdInfo[sockfd]->freeAddr[freeAddrIndex];
						if(ipseqid != gSocketInfo.socketFdInfo[sockfd]->ipSeqID[freeAddrIndex])
						{
							gSocketInfo.socketFdInfo[sockfd]->ipSeqID[freeAddrIndex] = ipseqid;
						}
					}
//					printf("AAA1\n");
//					printf("freeAddr 0x%x pchar %p\n",freeAddr,pchar);
					memcpy((uint8_t *)freeAddr,pchar,UDP_MAX_PAYLOAD_SIZE);
//					printf("AAA2\n");

					continue;

				}
				else if((((ipOffset>>13)&0x1) == 0x0) && ((ipOffset&0x1fff) == 0)) 
				{
//					printf("macLen %d buffer 0x%x \n",macLen,buffer);
					memcpy(&udpheader,buffer + macLen + sizeof(IP_HEADER),sizeof(UDP_HEADER));
//					printf("11122221111macLen %d buffer 0x%x \n",macLen,buffer);

					udp_header_unpack(&srcUdpPort,&dstUdpPort,&framelen,&udpheader);
					pchar =buffer +macLen+sizeof(IP_HEADER)+sizeof(UDP_HEADER);
					for(i = 0; i <  gSocketInfo.curMaxFdAdd1  ; i++ )
					{
						if(gSocketInfo.socketFdInfo[i]->validfd && (dstUdpPort == gSocketInfo.socketFdInfo[i]->sinPort)
								&&gSocketInfo.socketFdInfo[i]->validBind&& ( dstIpaddr == gSocketInfo.socketFdInfo[i]->sinIpaddr))
						{
							sockfd = i;
							break;
						}
						else
						{

						}
					}

					if(i >= gSocketInfo.curMaxFdAdd1)
					{
						continue; 
					}
					retval = OS_MSGQ_RECV(gMsgQFreeAddr[freeAddrtype],freeAddr,freeAddrLen);
					if(retval != 0)
					{
						continue;
					}
					paylaodLen = framelen - sizeof(UDP_HEADER);
					memcpy((uint8_t *)freeAddr,pchar,framelen - sizeof(UDP_HEADER)); 
					freeAddrtype = MSGQFREEADDR_RX8K;
				}
				else if(((ipOffset&0x1fff) != 0) && ipOffset>>13 == 0x0)
				{
//					printf("BBB\n");

					pchar =buffer +macLen+sizeof(IP_HEADER);
					for(i = 0; i < gSocketInfo.curMaxFdAdd1  ; i++ )
					{
						for( j = 0; j < gSocketInfo.socketFdInfo[sockfd]->slicingCnt; j++)
						{
							if( (gSocketInfo.socketFdInfo[i]->isSlicing[j]) 
									&& (srcIpaddr == gSocketInfo.socketFdInfo[i]->recvSliceIp[j]) 
									&&(ipseqid == gSocketInfo.socketFdInfo[i]->ipSeqID[j]) 
									&& ( dstIpaddr == gSocketInfo.socketFdInfo[i]->sinIpaddr))
							{
								sockfd = i;
								freeAddrIndex= j;
								break;
							}
						}
						if(j < gSocketInfo.socketFdInfo[sockfd]->slicingCnt)
						{
							break;
						}

					}
					if(i >= gSocketInfo.curMaxFdAdd1)
					{
						continue;
					}
					freeAddr = gSocketInfo.socketFdInfo[i]->freeAddr[freeAddrIndex];

//					printf("ipOffset %d  %d\n",ipOffset,framelen - sizeof(IP_HEADER));
//					printf("freeAddr 0x%x \n",freeAddr);
					memcpy((uint8_t *)freeAddr + ipOffset*8,pchar,framelen - sizeof(IP_HEADER) ); 
					
					freeAddrtype =  gSocketInfo.socketFdInfo[i]->freeAddrtype[freeAddrIndex]; //type
					paylaodLen = gSocketInfo.socketFdInfo[i]->sliceLenIp[freeAddrIndex];
					gSocketInfo.socketFdInfo[i]->isSlicing[freeAddrIndex] = false;
					gSocketInfo.socketFdInfo[i]->freeAddr[freeAddrIndex] = 0;
					gSocketInfo.socketFdInfo[i]->ipSeqID[freeAddrIndex] = 0;
					gSocketInfo.socketFdInfo[i]->freeAddrtype[freeAddrIndex] =0;
					gSocketInfo.socketFdInfo[i]->sliceLenIp[freeAddrIndex] = 0;
				}
				else
				{
//					printf("CCC\n");

					for(i = 0; i < gSocketInfo.curMaxFdAdd1  ; i++ )
					{
						for( j = 0; j < gSocketInfo.socketFdInfo[sockfd]->slicingCnt; j++)
						{
							if( (gSocketInfo.socketFdInfo[i]->isSlicing[j]) 
									&& (srcIpaddr == gSocketInfo.socketFdInfo[i]->recvSliceIp[j]) 
									&&(ipseqid == gSocketInfo.socketFdInfo[i]->ipSeqID[j]) 
									&& ( dstIpaddr == gSocketInfo.socketFdInfo[i]->sinIpaddr))
							{
								sockfd = i;
								freeAddrIndex= j;
								break;
							}
						}
						if(j < COMM_SLICE_SRC_NUM)
						{
							break;
						}

					}
					if(i >= gSocketInfo.curMaxFdAdd1)
					{
						continue;
					}
					freeAddr = gSocketInfo.socketFdInfo[sockfd]->freeAddr[freeAddrIndex];
					pchar =buffer +macLen+sizeof(IP_HEADER);
					memcpy((uint8_t *)freeAddr + (ipOffset&0x1FFF)*8,pchar,framelen - sizeof(IP_HEADER) ); 
					continue;
				}
			}
			else
			{
				continue;
			}
		}
		else if(ethType == ETH_TYPE_EAP)
		{
			for(i = 0; i < gSocketInfo.curMaxFdAdd1  ; i++ )
			{
				if(( ETH_TYPE_EAP == gSocketInfo.socketFdInfo[i]->protocol) && (gSocketInfo.socketFdInfo[sockfd]->validBind != 0))
				{
					sockfd = i;
					break;
				}

			}
			if((i >= gSocketInfo.curMaxFdAdd1))
			{
				continue;
			}
			freeAddrtype = MSGQFREEADDR_RX8K;
			retval = OS_MSGQ_RECV(gMsgQFreeAddr[freeAddrtype],freeAddr,freeAddrLen);
			if(retval != 0)
			{
				continue;  
			}
			paylaodLen = ETH_BLK_SIZE;
			memcpy((uint8_t *)freeAddr,buffer,paylaodLen);
		}
		else
		{
			continue;
		}
		tsmpHeader.srcip =srcIpaddr;
		tsmpHeader.dstip =dstIpaddr;
		tsmpHeader.dstport=srcUdpPort;
		tsmpHeader.srcport =dstUdpPort;
		tsmpHeader.srcmac =srcmac;
		tsmpHeader.bufferaddr = (uint32_t)freeAddr;
		tsmpHeader.bufferLen = paylaodLen;
		if(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx == NULL)
		{
			continue;
		}
		retval = OS_MSGQ_SEND(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx,tsmpHeader,sizeof(tsmpHeader));
		if(retval != OS_SUCCESS)
		{
			OS_MSGQ_SEND(gMsgQFreeAddr[freeAddrtype],freeAddr,sizeof(uint32_t)); //must recycle here if error
		}

	}
	return;
}

int32_t TSN_recv_task_init()
{
	int ret ;
	ret = os_task_spawn((int8_t *)"TSNRECV_615",(osfunction)TSN_recv,2*1024*1024,50);
	if(ret != OS_SUCCESS)
	{
		printf("[TSN_SW_615]:error to create TSN_recv_task\n");
		return COMM_TASK_CREATE_ERROR;
	}
	 return DRIVER_SUCCESS;
}

int32_t TSN_recvfrom_raw(int32_t sockfd,void *buf,int32_t len,uint32_t flags, TSN_sockaddr * from,int32_t  *fromlen)
{
	uint32_t freeAddrtype;
	uint32_t datalen;
	ETH_TSMP_HEADER tsmpHeader;
	int32_t retval = 0;
	switch(gSocketInfo.socketFdInfo[sockfd]->type)
	{
		case TSN_SOCK_DGRAM:
			if((buf == NULL) || (from == NULL))
			{
				retval = COMM_BUFFER_NULL_ERROR;
			}
			break;
		case TSN_SOCK_RAW:
			break;
		default:
			retval = SOCK_NO_ACS_FD_ERROR;
			break;
	}
	if(retval != DRIVER_SUCCESS)
	{
		return retval;
	}
	retval = OS_MSGQ_RECV(gSocketInfo.socketFdInfo[sockfd]->ethMsgQIdRx,tsmpHeader,datalen);
	if(retval != OS_SUCCESS)
	{
		return SOCK_BUFF_EMPTY_ERROR;
	}
	if(from != NULL)
	{
		memcpy(&from->sa_data[0],&tsmpHeader.srcport,sizeof(uint16_t));
		memcpy(&from->sa_data[2],&tsmpHeader.srcip,sizeof(uint32_t));
	}
	memcpy(buf,(void*)tsmpHeader.bufferaddr,tsmpHeader.bufferLen);
	if(tsmpHeader.bufferLen <= ETH_ADDR_8K)
	{
		freeAddrtype = MSGQFREEADDR_RX8K;
	}
	else
	{
		freeAddrtype = MSGQFREEADDR_RX64K;
	}
//	printf("TSN_recvfrom_raw tsmpHeader.bufferaddr  0x %x \n",tsmpHeader.bufferaddr);
	retval = OS_MSGQ_SEND(gMsgQFreeAddr[freeAddrtype],tsmpHeader.bufferaddr,sizeof(uint32_t));
	if(retval != OS_SUCCESS)
	{
		return SOCK_BUFF_FULL_ERROR;
	}
	if(tsmpHeader.bufferLen > gSocketInfo.socketFdInfo[sockfd]->recvLen)
	{
		return COMM_BUFFER_OVER_LEN_ERROR;
	}
	return tsmpHeader.bufferLen;
}

int32_t TSN_recvfrom(int32_t sockfd,void *buf,int32_t len,uint32_t flags, TSN_sockaddr * from,int32_t  *fromlen)
{
	int32_t retval = 0;
	int32_t recvLen = 0;
	if(OS_SUCCESS != OS_SEM_TAKE(gSemIdComm[1]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}

	retval = TSN_recvfrom_raw(sockfd,buf,len,flags,from,fromlen);
	recvLen = retval;
	if(OS_SUCCESS != OS_SEM_FREE(gSemIdComm[1]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	return recvLen;
}


int32_t send_gptp_frame_raw(TsmpMsgTypeTsmp ptpType, uint8_t *buffer, uint32_t length,uint32_t ptpPort)
{
    int32_t bRet = 0;
    PTP_CH_MSG_TYPE ptpChMsgType = PTP_CH_TYPE_PTP;
	uint16_t mac_h = tsn_btol_16( (uint16_t)((gTsnSwCfg.appCfgTsn.srcMac>>32)&0xFFFF) );
	uint32_t mac_l = tsn_btol_32( (uint32_t)(gTsnSwCfg.appCfgTsn.srcMac&0xFFFFFFFF) );
//	mac_l = tsn_btol_32( 0xEDBB9900);
	memcpy(&buffer[6], &mac_h, sizeof(mac_h));
	memcpy(&buffer[8], &mac_l, sizeof(mac_l));

	mac_h = tsn_btol_16(DMAC_PTP_H);
	mac_l = tsn_btol_32(DMAC_PTP_L);
	memcpy(&buffer[0], &mac_h, sizeof(mac_h));
	memcpy(&buffer[2], &mac_l, sizeof(mac_l));
	uint16_t ethType = tsn_btol_16(ETH_TYPE_PTP);
	memcpy(&buffer[12], &ethType, sizeof(ethType));
	
    bRet =  ptp_write_msg_io(buffer,length,ptpPort+1,ptpChMsgType);
    if (bRet) 
    {
        return bRet;
    }
    return DRIVER_SUCCESS;
}
int32_t send_gptp_frame(TsmpMsgTypeTsmp ptpType, uint8_t *buffer, uint32_t length,uint32_t ptpPort)
{
	int32_t ret = 0;
	if(OS_SUCCESS != OS_SEM_TAKE(gSemIdComm[2]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	ret = send_gptp_frame_raw(ptpType,buffer,length,ptpPort);
	
	if(OS_SUCCESS != OS_SEM_FREE(gSemIdComm[2]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	return ret;
}

int32_t TSN_sendto_eap_raw(int32_t sockfd,void *msg,int32_t len,uint32_t dstPort)
{

	uint8_t* buffMsg = NULL;
	int32_t retval = 0;
	if( (sockfd  <  0) || (sockfd >= MAX_SOCKET_FD_NUM) )
	{
		return SOCK_NO_SUCH_FD_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	if(msg == NULL)
	{
		return COMM_BUFFER_NULL_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	if(gSocketInfo.socketFdInfo[sockfd]->validfd && gSocketInfo.socketFdInfo[sockfd]->validBind )
	{

	}
	else
	{
		return SOCK_NO_SUCH_FD_ERROR;
	}

	if(len > gSocketInfo.socketFdInfo[sockfd]->sendLen )
	{
		return COMM_BUFFER_OVER_LEN_ERROR;
	}
	else
	{
		/*无需处理*/
	}
	switch(gSocketInfo.socketFdInfo[sockfd]->type)
	{
		case TSN_SOCK_RAW:
			buffMsg = msg;
			if(len < ETH_MIN_SIZE)
			{
				len =ETH_MIN_SIZE;
			}
			else
			{
				/*无需处理*/
			}
			retval =  ptp_write_msg_io(buffMsg,len,dstPort,PTP_CH_TYPE_EAP);
			if(retval != 0)
			{
				return retval;
			}
			break;
		default:
			return SOCK_UNKOWN_SOCK_TYPE_ERROR;
	}
    return DRIVER_SUCCESS;
}

int32_t TSN_sendto_eap(int32_t sockfd,void *msg,int32_t len,uint32_t dstPort)
{
	int32_t ret = 0;
	if(OS_SUCCESS != OS_SEM_TAKE(gSemIdComm[2]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	ret = TSN_sendto_eap_raw(sockfd,msg,len,dstPort);
	
	if(OS_SUCCESS != OS_SEM_FREE(gSemIdComm[2]) )
	{
		return SOCK_SEM_OBT_REL_ERROR;
	}
	return ret;
}

int32_t TSN_recvfrom_eap(int32_t sockfd,void *msg)  //MAX 1024 LEN
{
    PTP_CH_MSG_TYPE ptpChMsgType = PTP_CH_TYPE_PTP;  // current make no sense
	int32_t retval = 0;
	switch(gSocketInfo.socketFdInfo[sockfd]->type)
	{
		case TSN_SOCK_RAW:
			break;
		default:
			retval = SOCK_NO_ACS_FD_ERROR;
			break;
	}
	if(retval != DRIVER_SUCCESS)
	{
		return retval;
	}
    
    retval = ptp_read_msg_io(msg,&ptpChMsgType);
    if (retval != 0 )
    {
    	return retval;
    }
    else if(ptpChMsgType != PTP_CH_TYPE_EAP)
    {
    	return COMM_WRONG_MSG_TYPE_RECVED;
    }
    return retval;
}

int32_t get_gptp_frame(uint8_t *buff,uint64_t *realTime,uint64_t *sysRealTime, uint16_t *msgType,uint16_t *seqId,uint8_t *msgDir,uint8_t *portId,uint8_t* domainID)  //
{
    int32_t retval = 0;
    TsmpRecvHeader *header =NULL ;
    uint8_t *payload = NULL;
    uint8_t recvBuff[ETH_BLK_SIZE] = {0} ;
    MDPTPMsgHeader_tsmp *  pTsmpPtpHeader =NULL;
    uint64_t macTemp = 0;
    uint32_t i = 0;
    PTP_CH_MSG_TYPE ptpChMsgType = PTP_CH_TYPE_PTP;  // current make no sense
    retval = ptp_read_msg_io(recvBuff,&ptpChMsgType);
    if (retval != 0)
    {
    	return retval;
    }
    header= (TsmpRecvHeader *)recvBuff;
    payload = (uint8_t *)(recvBuff+ sizeof(TsmpRecvHeader));
    memcpy(buff,payload, MAX_PTP_FRAME_SIZE - sizeof(TsmpRecvHeader));//最大不会超过128
    pTsmpPtpHeader = (MDPTPMsgHeader_tsmp *)payload;
    *realTime = ((uint64_t)((header->localClk_s)) * 1000000000 +   (header->localClk_ns));
    *sysRealTime = ((uint64_t)((header->synClk_s)) * 1000000000 +   (header->synClk_ns));
    *msgType = pTsmpPtpHeader->majorSdoId_messageType &0xF;
    *seqId = tsn_btol_16(pTsmpPtpHeader->sequenceId) ;
    *domainID = (pTsmpPtpHeader->domainNumber) ;
    macTemp = pTsmpPtpHeader->smac[5] |  ((uint64_t)pTsmpPtpHeader->smac[4]<<8)|((uint64_t)pTsmpPtpHeader->smac[3]<<16) |((uint64_t)pTsmpPtpHeader->smac[2]<<24) |((uint64_t)pTsmpPtpHeader->smac[1]<<32) |((uint64_t)pTsmpPtpHeader->smac[0]<<40);
    if(macTemp == gTsnSwCfg.appCfgTsn.srcMac)
    {
    	*msgDir = PTP_TX_BACK_MSG_TYPE;
    	if((*msgType == 0xA)  ||(*msgType == 0x8))
    	{
    		return COMM_PTP_TYPE_ERROR;
    	}
    	*portId= (pTsmpPtpHeader->sourcePortIdentity[8]<<8) | (pTsmpPtpHeader->sourcePortIdentity[9]);
    	if(*portId == 0)
    	{
    		return COMM_PTP_PORT_ERROR;
    	}
    	else
    	{
        	*portId = *portId -1;
    	}
    }
    else
    {
    	*msgDir = PTP_RX_MSG_TYPE;
    	for(i = 0 ; i < gTsnSwCfg.unicastNum;i++ )
    	{
    		if(gTsnSwCfg.unicastList[i].mac == macTemp)
    		{
    			if(gTsnSwCfg.unicastList[i].outputport != 0)
    			{
        			*portId =gTsnSwCfg.unicastList[i].outputport - 1;  
        			break;
    			}
    		}
    	}
        if(i == gTsnSwCfg.unicastNum)
        {
        	return COMM_PTP_PORT_ERROR;
        }
    }

    return DRIVER_SUCCESS;
}
/*end of TSN socket pack*/

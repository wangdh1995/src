/*
 * eap_man.c
 *
 *  Created on: 2025��9��19��
 *      Author: wei_yuhang
 */

#include "eap_man.h"
int32_t gSockfdEap = 0;
EAP_CONTROL gEapControl ;
EAP_STATE_INFO  gEapStateInfo [MAX_PORT_NUM + MAX_MPORT_NUM +1 ] = {{0}};  //cpu_virtual port +1

void socktFdEapGet(int32_t *psockfd)
{
	*psockfd= gSockfdEap;
	return;
}

EAP_STATE_RECORD eap_portstate_get(uint32_t portIndex)
{
	return gEapControl.eap_status_control[portIndex];
}

EAP_STATE_RECORD port_link_status_record_get(uint32_t portIndex)
{
	return gEapControl.port_link_status[portIndex];
}
void port_link_status_record_up(uint32_t portIndex)
{
	 gEapControl.port_link_status[portIndex] = eap_success;
	 printf("----port %02d link Up \n ",portIndex);
	 return;
}
void port_link_status_record_down(uint32_t portIndex)
{
	 gEapControl.port_link_status[portIndex] = eap_failue;
	 printf("====port %02d link Down \n ",portIndex);
	 return;
}
//
void eap_portstate_up(uint32_t portIndex)
{
	if(gEapControl.eap_status_control[portIndex] != eap_success)
	{
		gEapControl.eap_status_control[portIndex] = eap_success;
		if( port_eap_success== eap_port_get(portIndex))
		{
			eap_portstate_set(portIndex,port_eap_failure);
		}
		printf("----port %02d eap Pass \n",portIndex);
		gEapStateInfo[portIndex].eap_state_cur = eap_md5_Idle;
#if 0
		if(portIndex > (sizeof(uint32_t)*8))
		{
			gEapControl.port_ctrl_msb  |= 0x1 <<  (portIndex - (sizeof(uint32_t)*8)) ;
		}
		else
		{
			gEapControl.port_ctrl_lsb |=  0x1 <<  portIndex;
		}
#endif
	}
	return ;
}
void eap_portstate_down(uint32_t portIndex)
{
	if(gEapControl.eap_status_control[portIndex] == eap_success  )
	{
		gEapControl.eap_status_control[portIndex] = eap_failue;
		if(port_eap_failure == eap_port_get(portIndex))
		{
			eap_portstate_set(portIndex,port_eap_success);
		}
		gEapStateInfo[portIndex].eap_state_cur = eap_md5_Idle;
		printf("====port %02d eap Fail \n",portIndex);
#if 0
		//port control
		if(portIndex > (sizeof(uint32_t)*8))
		{
			gEapControl.port_ctrl_msb  &= ~(0x1 <<  (portIndex - (sizeof(uint32_t)*8))) ;
		}
		else
		{
			gEapControl.port_ctrl_lsb &=  ~(0x1 <<  portIndex);

		}
#endif
	}
	return ;
}


/************************************************************************/
/*       显示端口的状态                                                 */
/************************************************************************/
void link_status_show(void)
{
	unsigned int i;
	
	printf("\n");
	printf("port     Up/Down |  port     Up/Down\n");
    printf("-----------------------------------\n");
	for(i = 0; i < (port_num_get() + mport_num_get() ) ; i++ )
	{
		printf("%2d      ",i+1);
		if(DRIVER_SUCCESS == is_link_active(i))
		{
			printf(" Up    ");
		}
		else
		{
			printf(" Down  ");
		}
		
		if(1 == (i%2))
		{
			printf("\n");
		}
		else
		{
			printf("|  ");
		}
	}
	printf("\n");
}

void eap_auth_show(void)
{
	unsigned int i;
	
	printf("\n");
	printf("port   Pass/Fail |  port   Pass/Fail\n");
    printf("-----------------------------------\n");
	for(i = 1; i < (port_num_get() + mport_num_get() + 1) ; i++ )
	{
		printf("%2d      ",i);
		if(eap_failue == eap_portstate_get(i))
		{
			printf(" Fail  ");
		}
		else
		{
			printf(" Pass  ");
		}
		
		if(0 == (i%2))
		{
			printf("\n");
		}
		else
		{
			printf("|  ");
		}
	}
	printf("\n");
}

static uint8_t* hash_md5_pwd(  uint8_t *md5Seed, int32_t seedLen)
{
	return ComputeHash(md5Seed, seedLen);
}
//
int32_t builder_build_packet(ETH_EAP_FRAME pEapframeTx,uint8_t* md5Seed,uint32_t seedLen)
{
    int32_t eapolType = pEapframeTx.header->eapol_hdr.type;
    int32_t copiedBytes = sizeof(EAPOL_HEADER);
    uint8_t code = pEapframeTx.header->eap_hdr.code;
    if (eapolType != EAP_PACKET)
    {
    	return PKT_EAP_VAR_LEN_ERROR;
    }
    else
    {
    	int32_t eapType = pEapframeTx.header->eap_hdr.type ;
        if(code == EAP_SUCCESS || code ==EAP_FAILURE  || code ==EAP_SUCCESS_ACK)
		{
			copiedBytes += 4;
			return copiedBytes;
		}
        else  if(code == EAP_REQUEST) //packet
        {

            copiedBytes  +=  4+1;

			if(eapType  == MD5_CHALLENGE)
			{
				if (md5Seed == NULL || seedLen == 0)
				{
					return PKT_EAP_VAR_LEN_ERROR;
				}
				memcpy(pEapframeTx.content + copiedBytes,md5Seed,seedLen);
				copiedBytes += seedLen;
				return copiedBytes;

			}

        }
        else if(code == EAP_RESPONSE)
        {
        	if(eapType  == MD5_CHALLENGE)
			{
				uint8_t challenge[MD5_CHALLENGE_DIGEST_SIZE];

				if (md5Seed == NULL || seedLen == 0)
				{
					return PKT_EAP_VAR_LEN_ERROR;
				}
				memcpy(challenge, hash_md5_pwd( md5Seed,seedLen),MD5_CHALLENGE_DIGEST_SIZE);
				memcpy(pEapframeTx.content + copiedBytes, challenge, MD5_CHALLENGE_DIGEST_SIZE);
				copiedBytes += MD5_CHALLENGE_DIGEST_SIZE;
				return copiedBytes;
			}
        }
        else
        {
        	/*无需处理*/
        }
    }
    return PKT_EAP_VAR_LEN_ERROR;
}

/**
 * function builder_set_eap_fields
 * 
 * var:
 * pEapframeTx:  tx eap buff
 * eapolType: eapol type  is first header type usually use EAP_PACKET=0;
 * CODE:  EAP_PACKET CODE  EAP_REQUEST ..
 * eapType: MD5
 * ID: autH PACKET id
 */
//eap ol   	EAP_PACKET = 0,EAPOL_START  = 1,EAPOL_LOGOFF =2
void builder_set_eap_fields(ETH_EAP_FRAME pEapframeTx,EAPOL_TYPE eapolType, EAP_CODE code,
                       EAP_TYPE eapType, uint8_t* id) {

	pEapframeTx.header->eapol_hdr.ver = ETH_EAP_VERSION;
	pEapframeTx.header->eapol_hdr.type =eapolType;
	pEapframeTx.header->eapol_hdr.len = 0;
	if (eapolType != EAP_PACKET)
	{
		pEapframeTx.header->eapol_hdr.len = 0;
        return;
    }
	else  //is eap pakcet
    {
		uint16_t eapPacketLen = 0;
		pEapframeTx.header->eap_hdr.code = (uint8_t)code;
		pEapframeTx.header->eap_hdr.id = (uint8_t)*id;
		eapPacketLen = 4;
        if(code == EAP_SUCCESS || code ==EAP_FAILURE || code ==EAP_SUCCESS_ACK )
        {
        	return;
        }
        else if(code == EAP_REQUEST)
        {
			(*id)++;
			eapPacketLen += sizeof(EAP_PAYLOAD_REQ)+1; //
        }
        else if(code ==EAP_RESPONSE)
		{
			eapPacketLen += sizeof(EAP_PAYLOAD_RESP)+1; //
		}
        else
        {
        	/*无需处理*/
        }
        pEapframeTx.header->eap_hdr.type = (uint8_t)eapType;
        pEapframeTx.header->eap_hdr.len = tsn_btol_16(eapPacketLen);
        pEapframeTx.header->eapol_hdr.len = tsn_btol_16(eapPacketLen);
    }
	return;
}

void eap_req(int32_t sockFd,uint32_t portIndex)   //index 1-36  index 1
{
	ETH_HEADER 	  ethHeader; 
	FRAME_HEADER  eapframeTx;
	ETH_EAP_FRAME pEapframeTx;
	
	uint8_t  eapFramebuff[ETH_EAP_BUFF_LEN] = {0};
	uint8_t  md5Seed[ETH_EAP_SEED_LEN] = {0};
	int32_t  ethHeaderLen = 0,sendLen = 0;
	uint64_t dstMac = 0;
	uint64_t osTick64 = 0;
	uint32_t i = 0;
	uint64_t RTC64 = get_net_rtc();
	gEapStateInfo[portIndex].RTC = RTC64;
	OS_TICK_GET(osTick64);

	/***********TODO may change mac to multicast***********/
    for(i = 0 ; i < gTsnSwCfg.unicastNum;i++ )
	{
		if( (portIndex) ==  gTsnSwCfg.unicastList[i].outputport )
		{
			dstMac = gTsnSwCfg.unicastList[i].mac;//from 1 with out munius
			break;
		}
	}
    
	if(portIndex == 0)
	{
		dstMac = gTsnSwCfg.appCfgTsn.srcMac;
	}
    else if(i >=  gTsnSwCfg.unicastNum)
	{
		return;
	}
    else
    {
    	/*无需处理*/
    }
	
	if( (osTick64 - gEapStateInfo[portIndex].osTick) < ETH_EAP_PERIOD)  /*period*/
	{
		return ;
	}
	else
	{
		/*无需处理*/
	}
	ethHeaderLen = eth_header_pack_raw((ETH_HEADER*)&ethHeader,gTsnSwCfg.appCfgTsn.srcMac,dstMac,ETH_TYPE_EAP);
	memcpy(eapFramebuff,&ethHeader,sizeof(ETH_HEADER));
	pEapframeTx.header = &eapframeTx;
	builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_REQUEST,MD5_CHALLENGE,&gEapStateInfo[portIndex].ID);
	memcpy(md5Seed,&RTC64 ,sizeof(uint64_t));
	md5Seed[sizeof(uint64_t)] = portIndex;
	sendLen = builder_build_packet(pEapframeTx ,(uint8_t*)(md5Seed),sizeof(EAP_PAYLOAD_REQ));
	if(sendLen > 0)
	{
		memcpy(eapFramebuff+sizeof(ETH_HEADER),&eapframeTx,sendLen);
		TSN_sendto_eap(sockFd,eapFramebuff,sendLen + ethHeaderLen,portIndex);
//		TSN_sendto(sockFd,eapFramebuff,sendLen + ethHeaderLen,0,NULL,0);  //TODO
		gEapStateInfo[portIndex].eap_state_cur = eap_md5_req;
		gEapStateInfo[portIndex].osTick = osTick64;
	}
	return;
}

void eap_process(int32_t sockFd,uint8_t *msg)  
{
	int32_t   retval = 0;
	int32_t   i = 0;
	static uint8_t  eapId = 0;
	uint8_t         buff[ETH_BLK_SIZE] = {0};
	int32_t         recvEthHeadLen = 0;  //recv len
	uint32_t        sendEthHeadLen = 0;
	ETH_HEADER_ALL  EthHeader;
	FRAME_HEADER	eapFrameRx;
	FRAME_HEADER	eapFrameTx;
	ETH_EAP_FRAME   pEapframeRx;  	//指针 rx
	ETH_EAP_FRAME   pEapframeTx;    //指针
	
	uint64_t  srcmac = 0;
	uint64_t  dstmac = 0;
	uint16_t  ethType = 0;
	
	uint16_t  portid;
	uint8_t   md5Seed[ETH_EAP_SEED_LEN] = {0};
	uint16_t  dstMacADDRL16  =0;
	uint8_t * digestCalc;
	uint32_t  sendLen;
	
	memcpy(&EthHeader, msg , sizeof(ETH_HEADER_ALL));
	recvEthHeadLen = eth_header_unpack(&EthHeader,&srcmac,&dstmac,&ethType);
	printf("recvEthHeadLen %d \n",recvEthHeadLen);
	if(recvEthHeadLen < 0)
	{
		return;
	}
	memcpy(&eapFrameRx,msg+recvEthHeadLen,sizeof(FRAME_HEADER));
	pEapframeRx.header=(FRAME_HEADER*) (&eapFrameRx);
#ifdef SW_EAP_SELF_TEST
	sendEthHeadLen = eth_header_pack_raw((ETH_HEADER*)&EthHeader,gTsnSwCfg.appCfgTsn.srcMac,dstmac,ETH_TYPE_EAP);
#else
	sendEthHeadLen = eth_header_pack_raw((ETH_HEADER*)&EthHeader,gTsnSwCfg.appCfgTsn.srcMac,srcmac,ETH_TYPE_EAP);
#endif
	memcpy(buff,&EthHeader,sendEthHeadLen);
	pEapframeTx.header =&eapFrameTx;
    for(i = 0 ; i < gTsnSwCfg.unicastNum;i++ )
	{
#ifdef SW_EAP_SELF_TEST
    	if( (gTsnSwCfg.unicastList[i].mac&0x3ff) == (dstmac&0x3ff))
#else
    	if( (gTsnSwCfg.unicastList[i].mac&0x3ff) == (srcmac&0x3ff))
#endif
		{
			portid = gTsnSwCfg.unicastList[i].outputport;//from 1 with out munius
			printf("portid %d \n",portid);
			break;
		}
		else
		{
			/*无需处理*/
		}
	}
#ifdef SW_EAP_SELF_TEST
#else
    if(gTsnSwCfg.appCfgTsn.srcMac == srcmac) 
    {
    	portid = 0;
    }
    else if(i ==gTsnSwCfg.unicastNum)
    {
    	printf("1 \n");
    	return ;
    }
    else
    {
    	/*无需处理*/
    }
#endif
    
    printf("type 0x%x code 0x%x type 0x%x\n",pEapframeRx.header->eapol_hdr.type,   pEapframeRx.header->eap_hdr.code ,pEapframeRx.header->eap_hdr.type);
    
    if(pEapframeRx.header->eapol_hdr.type == EAP_PACKET)
    {
    	if(pEapframeRx.header->eap_hdr.code == EAP_REQUEST)
    	{
#ifdef SW_EAP_SELF_TEST
			if(pEapframeRx.header->eap_hdr.type == MD5_CHALLENGE)
			{
				builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_RESPONSE,MD5_CHALLENGE,&pEapframeRx.header->eap_hdr.id);
				memcpy ((void*)md5Seed,(void*)&pEapframeRx.header->eap_hdr.req.RTC_64,sizeof(uint64_t)+1);//RTC && port
				dstMacADDRL16 = tsn_btol_16((uint16_t)(dstmac&0xFFFF));
				memcpy ((void*)(md5Seed+sizeof(uint64_t)+1),&dstMacADDRL16,sizeof(uint16_t));//mac
				memcpy ((void*)(md5Seed+sizeof(uint64_t)+1+sizeof(uint16_t)),"603-5s",strlen("603-5s"));//mac
				sendLen = builder_build_packet(pEapframeTx ,(uint8_t*)(md5Seed),sizeof(uint64_t)+1+sizeof(uint16_t)+strlen("603-5s"));
				memcpy(buff + sendEthHeadLen,(void*)pEapframeTx.content,sendLen);
				printf("2222 \n");
				if(sendLen > 0)
				{
//					TSN_sendto(sockFd,buff,sendLen+sendEthHeadLen,0,NULL,0);
					TSN_sendto_eap(sockFd,buff,sendLen + sendEthHeadLen,portid);
					printf("3333 \n");
				}
			}
			else
			{
				/*无需处理*/
			}
#endif
    	}
    	else if(pEapframeRx.header->eap_hdr.code == EAP_RESPONSE)
    	{
    		if(pEapframeRx.header->eap_hdr.type == MD5_CHALLENGE)
    		{
    			memcpy ((void*)md5Seed,(void*)&gEapStateInfo[portid].RTC,sizeof(uint64_t));//RTC && port
    			md5Seed[sizeof(uint64_t)] = portid;
#ifdef SW_EAP_SELF_TEST
    			dstMacADDRL16 =tsn_btol_16( (uint16_t)(dstmac&0xFFFF));
#else
    			dstMacADDRL16 =tsn_btol_16( (uint16_t)(srcmac&0xFFFF));
#endif
				memcpy ((void*)(md5Seed+sizeof(uint64_t)+1),&dstMacADDRL16,sizeof(uint16_t));//mac
				memcpy ((void*)(md5Seed+sizeof(uint64_t)+1+sizeof(uint16_t)),"603-5s",strlen("603-5s"));//mac
    			digestCalc = hash_md5_pwd(md5Seed,sizeof(uint64_t)+1+sizeof(uint16_t)+strlen("603-5s"));
    			if((gEapStateInfo[portid].eap_state_cur == eap_md5_req) && (gEapStateInfo[portid].ID==(pEapframeRx.header->eap_hdr.id+1) ))
    			{
					gEapStateInfo[portid].eap_state_cur = eap_md5_resp;
    				retval = memcmp(digestCalc,pEapframeRx.content+sizeof(EAPOL_HEADER)+5,MD5_CHALLENGE_DIGEST_SIZE);
    				if(retval == 0)
    				{
    					builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_SUCCESS,0,&eapId);
    					sendLen = builder_build_packet(pEapframeTx,NULL,0);
    					memcpy(buff + sendEthHeadLen,(void*)pEapframeTx.content,sendLen);
    					if(sendLen > 0)
    					{
    						printf("4444 \n");
//    						TSN_sendto(sockFd,buff,sendLen+sendEthHeadLen,0,NULL,0);
    						TSN_sendto_eap(sockFd,buff,sendLen + sendEthHeadLen,portid);
    						gEapStateInfo[portid].eap_state_cur = eap_md5_success;
    					}
    					else
    					{
    						/*无需处理*/
    					}
    					printf("check md5 ok digestCalc 0x%llx  srccalc 0x%x \n",*(uint64_t*)digestCalc,*(uint8_t*)(pEapframeRx.content+sizeof(EAPOL_HEADER)+5));
    				}
    				else
    				{
						builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_FAILURE,0,&eapId);
						sendLen = builder_build_packet(pEapframeTx,NULL,0);
						memcpy(buff + sendEthHeadLen,(void*)pEapframeTx.content,sendLen);
						if(sendLen > 0)
						{
							printf("5555 \n");
//							TSN_sendto(sockFd,buff,sendLen+sendEthHeadLen,0,NULL,0);
							TSN_sendto_eap(sockFd,buff,sendLen + sendEthHeadLen,portid);
						}
						else
						{
							/*无需处理*/
						}
						eap_portstate_down(portid);
    					printf("check md5 fail digestCalc 0x%llx  srccalc 0x%x \n",*(uint64_t*)digestCalc,*(uint8_t*)(pEapframeRx.content+sizeof(EAPOL_HEADER)+5));
    				}    				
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
#ifdef SW_EAP_SELF_TEST
    	else if(pEapframeRx.header->eap_hdr.code == EAP_SUCCESS)
    	{
        	builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_SUCCESS_ACK,0,&pEapframeTx.header->eap_hdr.id);
			sendLen = builder_build_packet(pEapframeTx,NULL,0);
			memcpy(buff + sendEthHeadLen,(void*)pEapframeTx.content,sendLen);   //ack
			if(sendLen > 0)
			{
//				TSN_sendto(sockFd,buff,sendLen+sendEthHeadLen,0,NULL,0);
				TSN_sendto_eap(sockFd,buff,sendLen + sendEthHeadLen,portid);
			}
			else
			{
				/*无需处理*/
			}
    		printf("eap authentic OK %d \n",portid);
    	}
    	else if(pEapframeRx.header->eap_hdr.code == EAP_FAILURE)
    	{
    		printf("eap authentic error %d \n",portid);
    	}
#endif
    	else if(pEapframeRx.header->eap_hdr.code == EAP_SUCCESS_ACK)
    	{
    		printf("6666 \n");
    		if(gEapStateInfo[portid].eap_state_cur == eap_md5_Idle)
    		{
        		eap_portstate_up(portid);
    		}
    		else
    		{
				builder_set_eap_fields(pEapframeTx,EAP_PACKET,EAP_FAILURE,0,&eapId);
				sendLen = builder_build_packet(pEapframeTx,NULL,0);
				memcpy(buff + sendEthHeadLen,(void*)pEapframeTx.content,sendLen);
				if(sendLen > 0)
				{
//					TSN_sendto(sockFd,buff,sendLen+sendEthHeadLen,0,NULL,0);
					TSN_sendto_eap(sockFd,buff,sendLen + sendEthHeadLen,portid);
				}
				else
				{
					/*无需处理*/
				}
				eap_portstate_down(portid);
    		}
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
    return;
}

void TSN_eap_process()
{
	uint8_t eapRecvBuff[2048];
	uint32_t i = 0;
	gSockfdEap = TSN_socket(TSN_AF_PACKET,SOCK_RAW,ETH_TYPE_EAP );
	int32_t retval = TSN_bind(gSockfdEap,NULL,0);
	if(retval < 0)
	{
		printf("[TSN_SW_615]:TSN_eap_process TSN_bind error retval %d \n",retval);
		return;
	}

	while(1)
	{
		// if the port down or up  change eap authentic status
		for(i = 1; i < ( port_num_get() + mport_num_get() + 1); i++)
		{
			if( (DRIVER_SUCCESS != is_link_active(i-1)) &&  (eap_success==port_link_status_record_get(i)))
			{
				eap_portstate_down(i);
				port_link_status_record_down(i);
				//change to up
			}
			else if( (DRIVER_SUCCESS == is_link_active(i-1)) &&  (eap_failue==port_link_status_record_get(i)))
			{
				//change to down
				port_link_status_record_up(i);
			}
			else
			{
				/*无需处理*/
			}
			if(eap_portstate_get(i) == eap_failue) 
			{
				eap_req(gSockfdEap,i); 
			}
			else
			{
				/*无需处理*/
			}
		}
		while(1)
		{
			retval = TSN_recvfrom_eap(gSockfdEap,eapRecvBuff);  //MAX 1024 LEN
//			retval = TSN_recvfrom(gSockfdEap,eapRecvBuff,2048,0,NULL,NULL);
//			printf("retval %d \n",retval);

			if(retval >= 0)
			{
				printf("retval 0x%x eapRecvBuff %p\n",retval,eapRecvBuff);

				eap_process(gSockfdEap,eapRecvBuff);
			}
			else if(retval == SW_REG_EMPTY_ERROR )
			{
				break;
			}
			else
			{
				/*无需处理*/
			}
		}
		OS_DELAY(50);
	}
	return;
}

int32_t TSN_eap_task_init()
{
	int32_t ret ;
	
	ret = os_task_spawn((int8_t *)"TSNEAP_615",(osfunction)TSN_eap_process,2*1024*1024,51);
	 if(ret != OS_SUCCESS)
	 {
		 printf("error to create task\n");
		 return -1;
	 }
	 return OS_SUCCESS;
}


/*
 * wyh
 * */
#include <sysTypes.h>
#include <tasks.h>
#include <attribute.h>
#include <stdio.h>
#include <stdlib.h>
#include <printk.h>
#include <mosErrno.h>
#include <config_appcfg.h>
#include "socket.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include "nic_comm.h"
#include "nic_dev.h"
#include "nic_drv.h"
#include "eap_man.h"
#if defined(ACOREMCOS_MCORE)
#include <acSmp.h>
#endif /* ACOREMCOS_MCORE */

#include "tsn_netconf.h"
TSN_HANDLE hdev;
void Init (void)
{

	int32_t retval = 0;
	retval = TSN_Create_Device(0,&hdev);  
	if(retval!= 0)
	{
		printf("[TSN_SW_615]:TSN_Create_Device failed ,retval %d \n",retval);
		return ;
	}
	else
	{
		/*无需处理*/
	}
	printf("[TSN_SW_615]:TSN_Create_Device success \n");
	retval = TSN_Device_initialize(hdev);
	if(retval!= 0)
	{
		printf("[TSN_SW_615]:TSN_Device_initialize failed ,retval %d \n",retval);
		return ;
	}
	else
	{
		/*无需处理*/
	}
	printf("[TSN_SW_615]:TSN_Device_initialize success \n");
	
#if 0
	retval = TSN_NC_Init(NC_CLIENT);
	if(0 != retval)
	{
		printf("[TSN_SW_615]:TSN_NC_Init error, ret = %d\n",retval);
	}
	printf("[TSN_SW_615]:TSN_NC_Init ok\n");
#endif
//	send_msg_test();

//todo  QCI format not match with the cfg
#if 0
	qci_port_enable(0,1);
	qci_str_cfg(0,true,0x0a010001,0,0,0,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,0,1528*2,1,0,0,0);
	qci_str_cfg(0,true,0x0a010001,1,0,1,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,1,1528*2,2,0,0,0);
	qci_str_cfg(0,true,0x0a010001,2,0,2,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,2,1528*2,5,0,0,0);
	qci_str_cfg(0,true,0x0a010001,3,0,3,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,3,1528*2,10,0,0,0);
	
	qci_str_cfg(0,true,0x0a010001,4,0,4,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,4,1528*2,100,0,0,0);
	qci_str_cfg(0,true,0x0a010001,5,0,5,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,5,1528*2,500,0,0,0);
	qci_str_cfg(0,true,0x0a010001,6,0,6,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,6,1528*2,1000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,7,0,7,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,7,1528*2,6000,0,0,0);
	
	qci_str_cfg(0,true,0x0a010001,0,0,0,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,0,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,1,0,1,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,1,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,2,0,2,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,2,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,3,0,3,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,3,1528*2,10000,0,0,0);
	
	qci_str_cfg(0,true,0x0a010001,4,0,4,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,4,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,5,0,5,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,5,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,6,0,6,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,6,1528*2,10000,0,0,0);
	qci_str_cfg(0,true,0x0a010001,7,0,7,1528);  //gateID 0 meterid 0
	qci_meter_cfg(0,7,1528*2,10000,0,0,0);
	
	

	int32_t i =0;
	for(i = 0  ; i < 36 ; i++)
	{
		TSN_DEV_MIB* tsnHandleLocal =  (TSN_DEV_MIB*) tsnHandle;
		ES_CFG_TSN * pTsnCfg= tsnHandleLocal->tsnSwCfg;
		pTsnCfg->portTSNCfg[i].gateList.cycleTime = 1000000;
		pTsnCfg->portTSNCfg[i].gateList.listLen = 1;
		pTsnCfg->portTSNCfg[i].gateList.baseTime_s = 100;
		pTsnCfg->portTSNCfg[i].gateList.baseTime_ns = 0;
		qci_gate_var_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,1, pTsnCfg->portTSNCfg[i].gateList.baseTime_s,pTsnCfg->portTSNCfg[i].gateList.baseTime_ns,pTsnCfg->portTSNCfg[i].gateList.cycleTime,1,pTsnCfg->portTSNCfg[i].gateList.listLen);
		int j = 0 ;
		pTsnCfg->portTSNCfg[i].gateList.gateListEle[0].gateState = 0x1;
		for(j = 0; j< pTsnCfg->portTSNCfg[i].gateList.listLen;j++)
		{
			pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval = 1000000;
			
			qci_gate_tab_cfg((uint32_t)pTsnCfg->portTSNCfg[i].gateList.portIndex,1,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].gateState,j,pTsnCfg->portTSNCfg[i].gateList.gateListEle[j].timeInterval);
	//		pTsnCfg->portTSNCfg[i].gateList.gateListEle[j+1].gateState = 0;
		}

		qci_gate_tab_cfg_change();
	}

	sync_time_set(95,0);
#endif
	
	return;
}


void send_msg_test ()
{
	TSN_sockaddr_in srcSockAddr0;
	TSN_sockaddr_in dstSockAddr0;
	int8_t pcp = 0;
	int32_t bsize = 65527;
	int32_t fd = TSN_socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
	if(fd < 0)
	{
		printf("->sock socket error, ret = %d !\n",fd);
	}
	else
	{
		/*无需处理*/
	}
	srcSockAddr0.sin_family = AF_INET;
	srcSockAddr0.sin_addr =gTsnSwCfg.appCfgTsn.srcIp;
	srcSockAddr0.sin_port = 1024;
	int32_t retval = TSN_bind(fd,(TSN_sockaddr*)&srcSockAddr0,sizeof(srcSockAddr0));
	if(retval != 0)
	{
		printf("->sock bind error, ret = %d!\n",retval);
		return;
	}
	else
	{
		/*无需处理*/
	}
	retval = TSN_setsockopt(fd,(IPPROTO_IP),IP_TOS,(int8_t *)&pcp,sizeof(uint8_t));
	if(retval != 0)
	{
		printf("->sock setsockopt error, ret = %d !\n",retval);
		return;
	}
	else
	{
		/*无需处理*/
	}
	retval = TSN_setsockopt(fd,(TSN_SOL_SOCKET),TSN_SO_RCVBUF,(int8_t *)&bsize,sizeof(uint32_t));
	if(retval != 0)
	{
		printf("->sock setsockopt error, ret = %d !\n",retval);
		return;
	}
	else
	{
		/*无需处理*/
	}
	retval = TSN_setsockopt(fd,(TSN_SOL_SOCKET),TSN_SO_SNDBUF,(int8_t *)&bsize,sizeof(uint32_t));
	if(retval != 0)
	{
		printf("->sock setsockopt error, ret = %d !\n",retval);
		return;
	}
	else
	{
		/*无需处理*/
	}
	int8_t * sendBuffer= malloc (64*1024);
	int8_t *recvBuffer =  malloc (64*1024);
	int32_t sockAddrLen = 0;
	int32_t cmdTestLen = 64*1024*1024;
	srcSockAddr0.sin_addr = gTsnSwCfg.appCfgTsn.srcIp;
	while(1)
	{
			OS_DELAY(1000);
			sendBuffer[0]++;
			retval = TSN_sendto(fd,sendBuffer,65527,0,( TSN_sockaddr *)&srcSockAddr0,sizeof(srcSockAddr0));
			printf(" TSN_sendto retval %d \n",retval);
			retval = TSN_recvfrom(fd,recvBuffer,cmdTestLen,0,(TSN_sockaddr *)&dstSockAddr0,&sockAddrLen);
			printf(" TSN_recvfrom retval %d  0x%x\n",retval,dstSockAddr0.sin_addr);

	}
	
	
}
/*************************sw test main menu ****************************/
typedef struct  _TEST_MENU_
{
	char menuString[64];

}TEST_MENU;

TEST_MENU tsnMainMenuString[] =
{
		{"0 -- print "},
		{"1 -- sw socket "},
		{"2 -- sw es loop "},
		{"3 -- msg send "},
		{"4 -- eap port ctrl test "},
		{"5 -- sw es ptp loop "},
		{"6 -- show routemap "},
		{"7 -- show ip mac "},
		{"8 -- tsn cfg "},
		{"9 -- app&&flow "},
		{"e -- sw menu exit "},
};
void print_menu()
{
	uint32_t i = 0;
	printf("--------sw main menu ---------- \n");
	for(i = 0; i< (sizeof(tsnMainMenuString)/sizeof(TEST_MENU));i++)
	{
		printf("%s \n",tsnMainMenuString[i].menuString);
	}
	return;
}

int32_t retval;
uint8_t cmd[8] ;
uint8_t subcmd[8] ;
uint32_t cmdTestLen = 0;
uint32_t cmdTestSendCnt = 0;
uint8_t cmdPortid = 0;
uint32_t cmdSrcIp;
uint8_t* sendBuffer;
uint8_t* recvBuffer;
uint32_t txCnt =0;
uint32_t rxCntValid =0;
uint32_t rxCnt =0;
uint32_t rxCntpre =0;
uint32_t timeCtrlCnt =0;
uint8_t cmdPCP;
int32_t fd = -1;
int32_t fdEap = -1;
TSN_sockaddr_in srcSockAddr;
TSN_sockaddr_in dstSockAddr;
int32_t sockAddrLen;

//for EAP
ETH_EAP_FRAME pEapframeTx ;
uint32_t ethHeaderLen;
uint32_t sendLen;
void tsn_test_menu()
{
	TSN_DEV_MIB * tsnHandleLocal = (TSN_DEV_MIB *)hdev;
	while(1)
	{
		fd = -1;
		timeCtrlCnt = 0 ;
		rxCnt = 0;
		txCnt = 0;
		rxCntValid = 0;
		cmdTestLen = 10;
		rxCntpre = 0;
		cmdPortid = 0;

		print_menu();
		printf("->cmd index:");
		scanf("%s",cmd);

		switch(cmd[0])
		{
		case '0':
			break;
		case '1':
			printf("------sw sub menu -----\n");
			printf("0 - sock show \n");
			printf("1 - sock close \n");
			printf("2 - sock create \n");
			printf("->subcmd(s):");
			scanf("%s",subcmd);
			if(subcmd[0]=='0')
			{
				TSN_sock_show();
			}
			else if (subcmd[0]=='1' )
			{
				printf("->sock fd(d):");
				scanf("%d",&fd);
				retval = TSN_close(fd);
				if(retval != 0)
				{
					printf("->TSN_close error, ret = %d!\n",retval);
					return;
				}
				else
				{
					/*无需处理*/
				}
				printf("->TSN_close fd, retval = %d!\n",retval);

			}
			else if (subcmd[0]=='2' )
			{
				printf("->sock PCP(d):");
				scanf("%d",&cmdPCP);
				fd = TSN_socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
				if(fd < 0)
				{
					printf("->sock socket error, ret = %d !\n",fd);
				}
				else
				{
					/*无需处理*/
				}
				srcSockAddr.sin_family = AF_INET;
				srcSockAddr.sin_addr =tsnHandleLocal->tsnSwCfg->appCfgTsn.srcIp;
				srcSockAddr.sin_port = 1024;
				retval = TSN_bind(fd,(TSN_sockaddr*)&srcSockAddr,sizeof(srcSockAddr));
				if(retval != 0)
				{
					printf("->sock bind error, ret = %d!\n",retval);
					return;
				}
				else
				{
					/*无需处理*/
				}
				retval = TSN_setsockopt(fd,(IPPROTO_IP),IP_TOS,(int8_t *)&cmdPCP,sizeof(uint8_t));
				if(retval != 0)
				{
					printf("->sock setsockopt error, ret = %d !\n",retval);
					return;
				}
				else
				{
					/*无需处理*/
				}
				printf("->sock bind success !\n");
				printf("->sock index %d !\n",fd);
			}
			else
			{
				/*无需处理*/
			}
			break;
		case '2':
			printf("->sock fd(d):");
			scanf("%d",&fd); 
			cmdTestLen = 1472;
			printf("->msgTestLen:");
			scanf("%d",&cmdTestLen); 
			sendBuffer =malloc(cmdTestLen);
			recvBuffer =malloc(cmdTestLen) ;
			printf("->send frame cnt(d):");
			scanf("%u",&cmdTestSendCnt);
			dstSockAddr.sin_family = AF_INET;
			dstSockAddr.sin_addr =tsnHandleLocal->tsnSwCfg->appCfgTsn.srcIp;
			dstSockAddr.sin_port = 1024;
			if(cmdTestSendCnt > 32) 
			{
				cmdTestSendCnt = 32;
			}
			else
			{
				/*无需处理*/
			}
			while(txCnt < cmdTestSendCnt)
			{
				sendBuffer[0] = (txCnt&0xff)+1;
				retval = TSN_sendto(fd,sendBuffer,cmdTestLen,0,( TSN_sockaddr *)&dstSockAddr,sizeof(dstSockAddr));
				if(retval == 0)
				{
					txCnt++;
					timeCtrlCnt= 0;
				}
				else
				{
					timeCtrlCnt++;
					printf("send msg error retval %d\n",retval);
				}
				if(timeCtrlCnt == 100)
				{
					break;
				}
				else
				{
					/*无需处理*/
				}
			}
			timeCtrlCnt =0;
			while(rxCnt < cmdTestSendCnt)
			{
				retval = TSN_recvfrom(fd,recvBuffer,cmdTestLen,0,(TSN_sockaddr *)&dstSockAddr,&sockAddrLen);
				if(retval > 0)
				{
					if((cmdTestLen == retval)   &&  (recvBuffer[0] == ((rxCnt&0xFF)+1) ))
					{
						rxCntValid++;
					}
					else
					{
						/*无需处理*/
					}
					printf("cmdTestLen %d ,retval %d recvBuffer[0] %d rxCnt %d \n",cmdTestLen,retval,recvBuffer[0],rxCnt);
					rxCnt++;
				}
				if(rxCnt == rxCntpre)
				{
					OS_DELAY(1);
					timeCtrlCnt++;
				}
				else
				{
					/*无需处理*/
				}
				if(timeCtrlCnt == 100)
				{
					printf("->no enough packet tx(%u) rx(%u) recved \n",txCnt,rxCnt);
					break;
				}
				else
				{
					/*无需处理*/
				}
				rxCntpre = rxCnt;
			}
			free(sendBuffer);
			free(recvBuffer);
			printf("->test finish tx(%u) rx(%u)-checked(%u) recved \n",txCnt,rxCnt,rxCntValid);
			break;
		case '3':
			printf("->sock fd(d):");
			scanf("%d",&fd);
			printf("->msg src_ip(x):");
			scanf("%x",&cmdSrcIp);
			printf("->msgTestLen(d):");
			scanf("%d",&cmdTestLen);
			sendBuffer =malloc(cmdTestLen);
			printf("->send frame cnt:");
			scanf("%u",&cmdTestSendCnt);
			dstSockAddr.sin_family = AF_INET;
			dstSockAddr.sin_addr =cmdSrcIp;
			dstSockAddr.sin_port = 1024;
			while(txCnt < cmdTestSendCnt)
			{
				retval = TSN_sendto(fd,sendBuffer,cmdTestLen,0,(TSN_sockaddr *)&dstSockAddr,sizeof(dstSockAddr));
				if(retval == 0)
				{
					sendBuffer[0] = (txCnt&0xff)+1;
					recvBuffer[cmdTestLen-1] = (txCnt&0xff)+1;
					txCnt++;
				}
				else
				{
					printf("retval %d \n",retval);
				}
			}
			free(sendBuffer);

			break;
		case '4':
			printf("------sw sub menu -----\n");
			printf("0 - check port state \n");
			printf("1 - eap start \n");
			printf("->subcmd(s):");
			scanf("%s",subcmd);
			if(subcmd[0] == '0')
			{
				printf("port ctrl Lsb 0x%x\n",gEapControl.port_ctrl_lsb);
				printf("port ctrl Msb 0x%x\n",gEapControl.port_ctrl_msb);

			}
			else if(subcmd[0] == '1')
			{
				sendBuffer =malloc(1024);
				ethHeaderLen = eth_header_pack((ETH_HEADER_ALL*)sendBuffer,tsnHandleLocal->tsnSwCfg->appCfgTsn.srcMac,tsnHandleLocal->tsnSwCfg->appCfgTsn.srcMac,ETH_TYPE_EAP,0,
												0,false,false);
				pEapframeTx.content=sendBuffer+ethHeaderLen;
	        	builder_set_eap_fields(pEapframeTx,EAPOL_START,0,0,NULL,NULL);
				sendLen = builder_build_packet(pEapframeTx,NULL,NULL,0);
				socktFdEapGet(&fdEap);
				retval = TSN_sendto(fdEap,sendBuffer,sendLen+ethHeaderLen,0,NULL,0);
				if(retval != 0)
				{
					printf("send eap error retval %d \n",retval);
				}
				else
				{
					printf("send eap ok retval %d \n",retval);

				}
				free(sendBuffer);
			}
			else
			{
				/*无需处理*/
			}
			OS_DELAY(2000);
			break;
		case '5':
			sendBuffer =malloc(2048);
			recvBuffer =malloc(2048) ;
			cmdTestLen =128;
			printf("ptp loop send frame cnt -> ");
			scanf("%u",&cmdTestSendCnt);
			printf("ptp loop port(from 0) -> ");
			scanf("%u",&cmdPortid);
			while(txCnt < cmdTestSendCnt)
			{
				retval =send_gptp_frame(0,sendBuffer, cmdTestLen, cmdPortid); 

				if(retval == 0)
				{
					sendBuffer[0+6+6+2] = txCnt&0xff;
					recvBuffer[cmdTestLen-1] = txCnt&0xff;
					txCnt++;
				}
				else
				{
					/*无需处理*/
				}
			}
			while(rxCnt < cmdTestSendCnt)
			{
				PTP_CH_MSG_TYPE  msgtype = 0;
				retval = ptp_read_msg_io(recvBuffer,&msgtype);
				if(retval == 0)
				{
					printf("recv ok \n");
					if((recvBuffer[0+6+6+2+8+8] == (rxCnt&0xFF) )&&(recvBuffer[8+8+cmdTestLen-1] == (rxCnt&0xFF)))
					{
						rxCntValid++;
					}
					else
					{
						/*无需处理*/
					}
					rxCnt++;
				}
				else
				{
					/*无需处理*/
				}
				if(rxCnt == rxCntpre)
				{
					timeCtrlCnt++;
				}
				else
				{
					/*无需处理*/
				}
				if(timeCtrlCnt == 0x1000)
				{
					printf("no enough packet tx(%ud) rx(%ud) recved \n",txCnt,rxCnt);
					break;
				}
				else
				{
					/*无需处理*/
				}
				rxCntpre = rxCnt ;
			}
			printf("test over tx(%ud) rx(%ud)-checked(%ud) recved \n",txCnt,rxCnt,rxCntValid);
			free(sendBuffer);
			free(recvBuffer);
			break;

		case '6':
			broadcast_show();
			multicast_show();
			unitcast_show();
			break;
		case '7':
			ipmac_table_show();
			break;
		case '8':
			printf("port(from 0) -> ");
			scanf("%u",&cmdPortid);
			tsn_qav_show(cmdPortid);
			tsn_qbv_show(cmdPortid);
			break;
		case '9':
			tsn_appcfg_show();
			tsn_flow_show();
			break;
		case 'p':
			break;
		case 'e':
			return;
		default:
			break;
		}
	}
	return;
}
#if 0
void test_main_menu_task()
{
	ACoreOs_task_wake_after(2000);
	int ret ;
	ACoreOs_Task_Param taskCreateParam;
	ACoreOs_id task_id_h;


	taskCreateParam.affinity = ACOREOS_TASK_NO_AFFINITY;
	taskCreateParam.attribute_set =  ACOREOS_PREEMPT|ACOREOS_TIMESLICE;
	taskCreateParam.domain = (void *)ACOREOS_KERNEL_ID; //
	taskCreateParam.stack_size = 1024*1024;
	taskCreateParam.initial_priority = 200;
	 ret =  ACoreOs_task_create((unsigned char *)"sock_send_t",&taskCreateParam,&task_id_h);
	 if(ret != ACOREOS_SUCCESSFUL)
	 {
		 printf("error to create task\n");
	 }

	 ret =  ACoreOs_task_start(task_id_h,(ACoreOs_task_entry)tsn_test_menu,0); 
	 if(ret != ACOREOS_SUCCESSFUL)
	 {
		 printf("error to start  period task\n");
	 }
	return;
}
#endif

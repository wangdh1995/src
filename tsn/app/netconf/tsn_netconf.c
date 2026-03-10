/*
 * tsn_netconf.c
 *
 *  Created on: 2025��11��28��
 *      Author: admin
 *      netconf use port 0x3000
 */

#include "tsn_netconf.h"

ST_NC_SESSION nc_session = {0};

extern ES_CFG_TSN  nicTsnCfg;

NC_status_code nc_receive(ST_NC_SESSION *session,char *rpc,ST_NC_RPC_CTX *ctx)
{
	int32_t ret = 0;
	int32_t recvRpcLen = 0;
	ret = TSN_recvfrom(session->sock_fd,rpc,NC_RPC_MAX_LEN,0,&session->rt_addr,&session->client_len);
	if(ret > 0 && ret < NC_RPC_MAX_LEN)
	{
		rpc[ret] = 0;
		recvRpcLen = ret;
	}
	else if(SOCK_BUFF_EMPTY_ERROR == ret)
	{
		return NC_MSG_EMPTY;
	}
	else
	{
		printf("[TSN_SW_615]:nc_accept TSN_recvfrom error %d\n",ret);
		return NC_ACCEPT_ERROR;
	}
	memset(ctx,0,sizeof(ST_NC_RPC_CTX));
	return nc_parse_rpc(rpc,recvRpcLen,ctx);   //parse and cllection
}

NC_status_code nc_send(ST_NC_SESSION *session,char *rpc,int32_t len)
{
	int32_t ret = 0;
	ret = TSN_sendto(session->sock_fd,rpc,len,0,&(session->rt_addr),session->client_len);
	if(0 < ret)
	{
#if NC_DBG
		printf("[TSN_SW_615]:nc_send success,len = %d\n",ret);
#endif
		return NC_SUCCESSFUL;
	}
	else
	{
		printf("[TSN_SW_615]:nc_send TSN_sendto error %d\n",ret);
		return NC_SEND_ERROR;
	}
}

void nc_task(void)
{
	char rpc[NC_RPC_MAX_LEN+1] = {0};
	char rpc_reply[NC_RPC_MAX_LEN+1] = {0};
	int32_t rpc_reply_len = NC_RPC_MAX_LEN +1;
	NC_status_code ret = 0;
	ST_NC_RPC_CTX rpc_ctx = {0};

	while(1)
	{
		OS_DELAY(NC_TASK_DELAY);
		rpc_reply_len = NC_RPC_MAX_LEN;
		ret = nc_receive(&nc_session,rpc,&rpc_ctx);
		if(NC_SUCCESSFUL != ret)
		{
			continue;
		}
		memset(rpc,0,NC_RPC_MAX_LEN);
		switch(rpc_ctx.rpc_type)
		{
			case RPC_TYPE_RPC:
				ret = nc_server_handle_rpc(rpc_reply,&rpc_reply_len,&rpc_ctx);
				if(NC_SUCCESSFUL != ret)
				{
					printf("[TSN_SW_615]:nc_handle_rpc_get error,ret =%d\n",ret);
				}
				else
				{
					nc_send(&nc_session,rpc_reply,rpc_reply_len);
				}
				break;

			case RPC_TYPE_REPLY:
				ret = nc_client_handle_rpc_reply(rpc_ctx);
				if(NC_SUCCESSFUL != ret)
				{
					printf("[TSN_SW_615]:nc_client_hancle_rpc_reply error\n");
				}
				break;
			default:
				printf("[TSN_SW_615]:unknown rpc_type %d\n",rpc_ctx.rpc_type);
				break;
		}
	}
}


int32_t TSN_NC_task_init()
{
	int32_t retval ;
	retval = os_task_spawn((int8_t *)"TSN_nc",(osfunction)nc_task,2*1024*1024,50);
	if(retval != OS_SUCCESS)
	{
		printf("[TSN_SW_615]:TSN_NC_task_init error to start  period task\n");
		return COMM_TASK_CREATE_ERROR;
	}
	return COMM_SUCCESS;
}

int32_t TSN_NC_Init(EN_NC_ROLE role)
{
	NC_status_code ret = 0;
	ret = nc_server_init(&nc_session);
	if(NC_SUCCESSFUL != ret)
	{
		printf("[TSN_SW_615]:nc_server_init ERROR,ret = %d\n",ret);
	}
	if( (NC_CLIENT == role) && (ret == NC_SUCCESSFUL))
	{
		ret = nc_client_init(&nc_session);
		if(NC_SUCCESSFUL != ret)
		{
			printf("[TSN_SW_615]:nc_client_init ERROR,ret = %d\n",ret);
		}
	}
	if(ret == NC_SUCCESSFUL)
	{
		TSN_NC_task_init();
	}
	
	return ret;
}



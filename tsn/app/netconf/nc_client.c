/*
 * nc_client.c
 *
 *  Created on: 2025��12��4��
 *      Author: NST
 */

#include "nic_platform.h"
#include "tsn_netconf.h"
#include "ram_xml.h"
#include "tsn_eth.h"
#include "nic_ret.h"

#define NC_UNIT_TEST (1)
#define NC_CLIENT_RECV_REPLY_CTX_TOV (200)

extern ST_NC_SESSION nc_session;
extern NC_status_code nc_send(ST_NC_SESSION *session,char *rpc,int32_t len);
extern NC_status_code nc_xml_get_sw_soft_ver(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id);
NC_status_code nc_client_init(ST_NC_SESSION *session)
{
	int32_t ret = 0;
	if(NULL == session)
	{
		return NC_INVALID_PARAM;
	}
	if(session->sock_fd < 0)
	{
		printf("[TSN_SW_615]:please init netconf server \n");
		return NC_INVALID_PARAM;
	}

	OS_MSGQ_CREATE((uint8_t*)"nc_msgQ",NC_MSGQ_DEPTH,sizeof(ST_NC_RPC_CTX),session->msgQ_id);
	if(session->msgQ_id == NULL)
	{
		printf("[TSN_SW_615]:nc_client_init msgQ create error, ret %d\n",ret);
		return NC_MSGQ_CREAT_ERROR;
	}
	else
	{
		printf("[TSN_SW_615]:nc_client_init msgQ create ok, ret 0x%x\n",session->msgQ_id);
	}

	return NC_SUCCESSFUL;
}

NC_status_code nc_client_handle_rpc_reply(ST_NC_RPC_CTX ctx)
{
	int32_t ret = 0;
	ret = OS_MSGQ_SEND(nc_session.msgQ_id, ctx,sizeof(ST_NC_RPC_CTX)); // OS crushed when "ACoreOs_msgqueue_send" is called
	if(OS_SUCCESS != ret)
	{
		printf("[TSN_SW_615]:OS_MSGQ_SEND nc_session.msgQ_id error,ret %d\n",ret);
		return NC_MSGQ_SEND_ERROR;
	}
	return NC_SUCCESSFUL;
}


static NC_status_code _nc_client_session_prepare(const char * rt_ip)
{
	struct sockaddr_in *p_rt_addr = NULL;
	uint32_t ip_addr = 0;
	nc_session.message_id++;
	nc_session.message_id %= 10000;

	ip_addr = inet_addr(rt_ip);
	if(INADDR_NONE == ip_addr)
	{
		printf("[TSN_SW_615]:%s is not a ip address\n",rt_ip);
		return NC_INVALID_PARAM;
	}
	p_rt_addr = (struct sockaddr_in *) &nc_session.rt_addr;
	p_rt_addr->sin_family =  AF_INET;
	p_rt_addr->sin_addr.s_addr =  tsn_btol_32(ip_addr);
	p_rt_addr->sin_port = (NC_USER_PORT);
	return NC_SUCCESSFUL;
}

static NC_status_code _nc_client_recv_reply_ctx(ST_NC_RPC_CTX *ctx,uint16_t expect_msgid)
{
	int ret = 0;
	uint32_t recv_size = 0;
	uint32_t msgQ_cnt = NC_MSGQ_DEPTH;

	OS_MSGQ_FLUSH(nc_session.msgQ_id,&msgQ_cnt);
	ret = OS_MSGQ_RECV_WAIT(nc_session.msgQ_id,ctx,recv_size,NC_CLIENT_RECV_REPLY_CTX_TOV);
	if(OS_SUCCESS != ret)
	{
		return NC_MSGQ_RECV_ERROR;
	}
	if(expect_msgid != ctx->msg_id)
	{
		printf("[TSN_SW_615]:message id no match recv:%04d expect:%04d\n",ctx->msg_id,expect_msgid);
		return NC_NO_MATCH;
	}
	if(RPC_TYPE_REPLY != ctx->rpc_type)
	{
		printf("[TSN_SW_615]:rpc_type no match recv:%0d expect: RPC_TYPE_REPLY\n",ctx->rpc_type,expect_msgid);
		return NC_NO_MATCH;
	}
	return NC_SUCCESSFUL;
}

NC_status_code nc_get_sw_soft_ver(char * rt_ip, char *soft_ver,int *len)
{
	int ret = 0;
	char xml[NC_RPC_MAX_LEN] = {0};
	int xml_size = 1024;
	ST_NC_RPC_CTX ctx;
	ret = _nc_client_session_prepare(rt_ip);
	if(NC_SUCCESSFUL != ret)
	{
		return ret;
	}
	uint16_t msg_id = nc_session.message_id;
	ret = nc_xml_get_sw_soft_ver(xml,&xml_size,msg_id);
	if(NC_SUCCESSFUL != ret)
	{
		return ret;
	}

	ret = nc_send(&nc_session,xml,xml_size);
	if(NC_SUCCESSFUL != ret)
	{
		return ret;
	}
	ret = _nc_client_recv_reply_ctx(&ctx,msg_id);
	if(NC_SUCCESSFUL != ret )
	{
		return ret;
	}
	if(RPC_OP_REPLY_ERROR == ctx.op_type)
	{
		printf("[TSN_SW_615]:NC_RPC_ERROR recved \n");
		return NC_RPC_ERROR;
	}
	if(0 != strcmp("SWSoftVer",ctx.root.tag_name))
	{
		return NC_NO_SUCH_NAME;
	}

	int tag_val_len = 0;
	tag_val_len = strlen(ctx.root.tag_value);
	*len = (tag_val_len > *len)?*len:tag_val_len;
	memcpy(soft_ver,ctx.root.tag_value,*len);
	return NC_SUCCESSFUL;
}

void nc_get_sw_soft_ver_test(char * rt_ip)
{
	NC_status_code ret = 0;
	int len = 128;
	char soft_ver[128] = {0};
	ret = nc_get_sw_soft_ver(rt_ip,soft_ver,&len);
	if(NC_SUCCESSFUL == ret)
	{
		printf("[TSN_SW_615]:get soft ver %s = %s,len = %d\n",rt_ip,soft_ver,len);
	}
	else
	{
		printf("[TSN_SW_615]:nc_get_es_soft_ver_test error,ret = %d\n",ret);
	}
	return;
}

void nc_get_sw_cfg_ver_test(char * rt_ip)
{
	NC_status_code ret = 0;
	int len = 128;
	char soft_ver[128] = {0};
	ret = nc_get_sw_soft_ver(rt_ip,soft_ver,&len);
	if(NC_SUCCESSFUL == ret)
	{
		printf("[TSN_SW_615]:get soft ver %s = %s,len = %d\n",rt_ip,soft_ver,len);
	}
	else
	{
		printf("[TSN_SW_615]:nc_get_es_soft_ver_test error,ret = %d\n",ret);
	}
	return;
}

void nc_get_sw_fpga_ver_test(char * rt_ip)
{
	NC_status_code ret = 0;
	int len = 128;
	char soft_ver[128] = {0};
	ret = nc_get_sw_soft_ver(rt_ip,soft_ver,&len);
	if(NC_SUCCESSFUL == ret)
	{
		printf("[TSN_SW_615]:get soft ver %s = %s,len = %d\n",rt_ip,soft_ver,len);
	}
	else
	{
		printf("[TSN_SW_615]:nc_get_es_soft_ver_test error,ret = %d\n",ret);
	}
	return;
}
void nc_get_swid_ver_test(char * rt_ip)
{
	NC_status_code ret = 0;
	int len = 128;
	char soft_ver[128] = {0};
	ret = nc_get_sw_soft_ver(rt_ip,soft_ver,&len);
	if(NC_SUCCESSFUL == ret)
	{
		printf("[TSN_SW_615]:get soft ver %s = %s,len = %d\n",rt_ip,soft_ver,len);
	}
	else
	{
		printf("[TSN_SW_615]:nc_get_es_soft_ver_test error,ret = %d\n",ret);
	}
	return;
}

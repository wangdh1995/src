/*
 * nc_server.c

 *
 *  Created on: 2025��12��5��
 *      Author: admin
 */
#include "tsn_netconf.h"
#include "nic_platform.h"
#include "ram_xml.h"
#include "nic_cfg.h"
#include "nic_dev.h"
#include "nic_tsn.h"
extern ES_CFG_TSN  gTsnSwCfg;

/** SW **/
extern NC_status_code nc_xml_get_data_swid(char * rpc,int32_t * xml_buf_size, char *sw_id,uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_soft_ver(char * rpc,int32_t * xml_buf_size,char *sft_ver, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_cfg_ver(char * rpc,int32_t * xml_buf_size,char *cfg_ver, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_fpga_ver(char * rpc,int32_t * xml_buf_size, char *fpga_ver, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_link_status(char * rpc,int32_t * xml_buf_size,char *link_status, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_port_stat(char * rpc,int32_t * xml_buf_size,char *port_sta, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_work_mode(char * rpc,int32_t * xml_buf_size,char *sw_mode,uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_up_time(char * rpc,int32_t * xml_buf_size,char *sw_up_time,uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_port_status(char * rpc,int32_t * xml_buf_size,char *port_status, uint16_t msg_id);
extern NC_status_code nc_xml_get_data_sw_temprature(char * rpc,int32_t * xml_buf_size,char *sw_tem,uint16_t msg_id);

typedef NC_status_code (*NC_CALLBACK)(char * rpc,int32_t *rpc_xml_size,ST_NC_RPC_CTX *ctx);

typedef struct _NC_RPC_GET_CB_
{
	char tag_name[64];
	uint32_t tag_name_len;
	NC_CALLBACK func_cb;
}NC_RPC_GET_CB;


NC_status_code nc_server_init(ST_NC_SESSION *session)
{
	int32_t  ret = 0;
	int8_t   PCP = 6;
	uint32_t buffer_size = NC_RPC_MAX_LEN;
	int32_t  local_ip32 = 0;
	session->sock_fd = TSN_socket(AF_INET,SOCK_DGRAM,0);
	if(0 > session->sock_fd )
	{
		printf("[TSN_SW_615]:nc_server_init TSN_socket error: %d\n",session->sock_fd);
		return NC_SOCK_ERR;
	}
	printf("[TSN_SW_615]:nc sock_fd %d\n",session->sock_fd);

	session->local_addr.sin_family = AF_INET;
	local_ip32 = gTsnSwCfg.appCfgTsn.srcIp;
	session->local_addr.sin_addr = local_ip32;
	session->local_addr.sin_port = NC_USER_PORT;
	ret = TSN_setsockopt(session->sock_fd,(SOL_SOCKET),SO_SNDBUF,(int8_t *)&buffer_size,sizeof(int32_t));
	if(ret < 0)
	{
		printf("[TSN_SW_615]:nc_server_init TSN_setsockopt SO_SNDBUF retval %d\n",ret);
		return NC_SOCK_ERR;
	}
	ret = TSN_setsockopt(session->sock_fd,(IPPROTO_IP),IP_TOS,(int8_t *)&PCP,sizeof(int8_t));
	if(ret < 0)
	{
		printf("[TSN_SW_615]:nc_server_init TSN_setsockopt IP_TOS retval %d\n",ret);
		return NC_SOCK_ERR;
	}
	ret = TSN_setsockopt(session->sock_fd,(SOL_SOCKET),SO_RCVBUF,(int8_t *)&buffer_size,sizeof(int32_t));
	if(ret < 0)
	{
		printf("[TSN_SW_615]:nc_server_init TSN_setsockopt SO_RCVBUF retval %d\n",ret);
		return NC_SOCK_ERR;
	}

	ret = TSN_bind(session->sock_fd,(TSN_sockaddr*)&session->local_addr,sizeof(session->local_addr));
	if(ret < 0)
	{
		printf("[TSN_SW_615]:nc_server_init TSN_bind retval %d\n",ret);
		return NC_SOCK_ERR;
	}
	return NC_SUCCESSFUL;
}

NC_status_code nc_reply_sw_id(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char id_str[64] = {0};
	uint32_t swId = 0;
	TSN_sw_id_get(&swId);
	sprintf(id_str,"SW-%d",swId);
	return nc_xml_get_data_swid(rpc_reply,rpc_size,id_str,ctx->msg_id);
}

NC_status_code nc_reply_sw_soft_ver(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char ver_str[64] = {0};
	T_DEV_SOFT_VER ver;
	TSN_Soft_Ver_Get(&ver);
	sprintf(ver_str,"V%d.%02d.%02d",ver.versionA,ver.versionB,ver.versionC);
	return nc_xml_get_data_sw_soft_ver(rpc_reply,rpc_size,ver_str,ctx->msg_id);
}

NC_status_code nc_reply_sw_cfg_ver(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char ver_str[64] = {0};
	
	T_DEV_CFG_VER ver;
	
	TSN_Cfg_Ver_Get(&ver);
	
	sprintf(ver_str,"V%d.%02d.%02d",ver.versionA,ver.versionB,ver.versionC);
	return nc_xml_get_data_sw_cfg_ver(rpc_reply,rpc_size,ver_str,ctx->msg_id);
}

NC_status_code nc_reply_sw_fpga_ver(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char ver_str[32] = {0};
	T_DEV_LOGIC_VER ver;
	TSN_Logic_Ver_Get( &ver);
	sprintf(ver_str,"V%d.%02d.%02d",ver.versionA,ver.versionB,ver.versionC);
	return nc_xml_get_data_sw_fpga_ver(rpc_reply,rpc_size,ver_str,ctx->msg_id);
}

NC_status_code nc_reply_sw_link_status(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char ver_str[64] = {0};
	int32_t ret = 0;
	int32_t i = 0;
	for(i = 0; i < port_num_get()  ; i++)
	{
		ret = is_link_active(i);
		if(ret == DRIVER_SUCCESS)
		{
			sprintf(ver_str+strlen(ver_str),"%1d",1);
		}
		else
		{
			sprintf(ver_str+strlen(ver_str),"%1d",0);
		}

	}
	return nc_xml_get_data_sw_link_status(rpc_reply,rpc_size,ver_str,ctx->msg_id);
}

char * SW_WORK_MODE_STR[4] = {"INIT","DL","OPS","FAIL"};

NC_status_code nc_reply_sw_work_mode(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char mode_str[64] = {0};
	memcpy(mode_str,SW_WORK_MODE_STR[0],strlen(SW_WORK_MODE_STR[0]));
	return nc_xml_get_data_work_mode(rpc_reply,rpc_size,mode_str,ctx->msg_id);
}


NC_status_code nc_reply_sw_port_sts(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	NIC_PORT_STATISTIC portSta= {0};
	get_port_statistic(0,&portSta);

	return nc_xml_get_data_sw_port_stat(rpc_reply,rpc_size,(char*)&portSta,ctx->msg_id);
}


NC_status_code nc_reply_sw_up_time(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char up_time_str[64] = {0};
	
	sprintf(up_time_str+strlen(up_time_str),"UP-TIME%d",100);

	return nc_xml_get_data_sw_up_time(rpc_reply,rpc_size,up_time_str,ctx->msg_id);
}

NC_status_code nc_reply_sw_port_status(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char ver_str[64] = {0};
	int32_t ret = 0;
	int32_t i = 0;
	for(i = 0; i < port_num_get()  ; i++)
	{
		ret = is_link_active(i);
		if(ret == DRIVER_SUCCESS)
		{
			sprintf(ver_str+strlen(ver_str),"%1d",1);
		}
		else
		{
			sprintf(ver_str+strlen(ver_str),"%1d",0);
		}

	}
	return nc_xml_get_data_sw_link_status(rpc_reply,rpc_size,ver_str,ctx->msg_id);
}


NC_status_code nc_reply_sw_temprature(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	char tem_str[64] = {0};
	int32_t sw_tem= 0;
	sw_tem = get_coretem();
	sprintf(tem_str,"%d",sw_tem);
	
	return nc_xml_get_data_sw_temprature(rpc_reply,rpc_size,tem_str,ctx->msg_id);
}

#if 1

#endif



NC_status_code nc_reply_undefined(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	return nc_build_rpc_reply_error(rpc_reply,rpc_size,ctx->msg_id,"noSuchName");//TODO
}
NC_status_code nc_reply_len_error(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	return nc_build_rpc_reply_error(rpc_reply,rpc_size,ctx->msg_id,"nameLengthError");//TODO
}
NC_status_code nc_reply_type_error(char * rpc_reply,int32_t *rpc_size,ST_NC_RPC_CTX *ctx)
{
	return nc_build_rpc_reply_error(rpc_reply,rpc_size,ctx->msg_id,"nameTypeError");//TODO
}
NC_RPC_GET_CB nc_rpc_get_cb_list[] =
{
	/** sw **/
	{"SWID",			1,				&nc_reply_sw_id				},
	{"SWSftVer",		1,				&nc_reply_sw_soft_ver		},
	{"SWCfgTableVer",	1,				&nc_reply_sw_cfg_ver		},
	{"SWFpgaVer",		1,				&nc_reply_sw_fpga_ver		},
	{"SWLinkStatus",	1,				&nc_reply_sw_fpga_ver		},
	{"SWMode",			1,				&nc_reply_sw_fpga_ver		},
	{"SWPortSts",		1,				&nc_reply_sw_fpga_ver		},
	{"SWUpTime",		1,				&nc_reply_sw_fpga_ver		},
	{"SWIBit",			1,				&nc_reply_sw_fpga_ver		},
	{"SWPeriodBit",		1,				&nc_reply_sw_fpga_ver		},
	{"SWMbit",			1,				&nc_reply_sw_fpga_ver		},
	{"SWPortStatus",	1,				&nc_reply_sw_fpga_ver		},
	{"SWtemprature",	1,				&nc_reply_sw_fpga_ver		},
	{"SWPortPower",		1,				&nc_reply_sw_fpga_ver		},

	/** ## add >>>>before<<<< this ## **/
	{"",				0,				NULL						},
};


NC_status_code nc_server_handle_rpc(char * rpc_reply,int32_t *rpc_reply_size,ST_NC_RPC_CTX *ctx)
{
	NC_RPC_GET_CB * p_cb= NULL;
	switch (ctx->op_type)
	{
		case RPC_OP_GET:
			for(p_cb = nc_rpc_get_cb_list; (p_cb->tag_name_len > 0) && (NULL != p_cb->func_cb); p_cb++)
			{
				if(0 == strcmp(p_cb->tag_name,ctx->root.tag_name))
				{
					return (* p_cb->func_cb)(rpc_reply,rpc_reply_size,ctx);
				}
			}
			return nc_reply_undefined(rpc_reply,rpc_reply_size,ctx);
		case RPC_OP_SET:
			return nc_build_rpc_reply_ok(rpc_reply,rpc_reply_size,ctx->msg_id);
		default:
			return nc_build_rpc_reply_error(rpc_reply,rpc_reply_size,ctx->msg_id,"rpc reply with wrong operation type");//TODO
	}
}

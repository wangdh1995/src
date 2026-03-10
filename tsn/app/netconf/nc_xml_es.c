/*
 * nc_xml_es.c
 *
 *  Created on: 2025��11��27��
 *      Author: NST
 */

#include "tsn_netconf.h"
#include "ram_xml.h"



/************************
 * endsystem YANG RPC
 *  **/
NC_status_code nc_xml_get_es_id(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESID",strlen("ESID"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_soft_ver(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESSoftVer",strlen("ESSoftVer"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_cfg_ver(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESCfgTableVer",strlen("ESCfgTableVer"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_fpga_ver(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESFpgaVer",strlen("ESFpgaVer"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_port_sts(char * rpc,int32_t * xml_buf_size,int32_t port,uint16_t msg_id)
{
	char port_str[] = "0";
	if(port > 2 || port < 1)
	{
		printf("nc_xml_get_es_port_sts port= %d\n",port);
		return NC_TOO_MANY;
	}
	port_str[0] += port;
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ESPortSts");
	nc_ram_xml_add_child(&root,"PortNum",port_str,"","");
	nc_ram_xml_add_child(&root,"RxFrameCnt","","","");
	nc_ram_xml_add_child(&root,"TxFrameCnt","","","");
	nc_ram_xml_add_child(&root,"CRCErrCnt","","","");
	nc_ram_xml_add_child(&root,"MinFrameErrCnt","","","");
	nc_ram_xml_add_child(&root,"MaxFrameErrCnt","","","");
	nc_ram_xml_add_child(&root,"MACErrCnt","","","");
	nc_ram_xml_add_child(&root,"IPErrCnt","","","");
	nc_ram_xml_add_child(&root,"UDPErrCnt","","","");
	nc_ram_xml_add_child(&root,"UndefinedErrCnt","","","");
	nc_ram_xml_add_child(&root,"BuffAbordCnt","","","");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_set_es_reset(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESReset",strlen("ESReset"));

	return nc_build_rpc_set(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_up_time(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESUpTime",strlen("ESUpTime"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_online(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESOnline",strlen("ESOnline"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_ibit(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESIBit",strlen("ESIBit"));
	nc_ram_xml_add_child(&root,"RTC","","","");
	nc_ram_xml_add_child(&root,"FPGA","","","");
	nc_ram_xml_add_child(&root,"PortSts","","","");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_pbit(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESPBit",strlen("ESPBit"));
	nc_ram_xml_add_child(&root,"RTC","","","");
	nc_ram_xml_add_child(&root,"FPGA","","","");
	nc_ram_xml_add_child(&root,"PortSts","","","");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_mbit(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESMBit",strlen("ESMBit"));
	nc_ram_xml_add_child(&root,"RTC","","","");
	nc_ram_xml_add_child(&root,"FPGA","","","");
	nc_ram_xml_add_child(&root,"PortSts","","","");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_set_es_mbit(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESMBit",strlen("ESMBit"));
	nc_ram_xml_add_child(&root,"StartESMBIT","Start","","");

	return nc_build_rpc_set(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_temp(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESTemperature",strlen("ESTemperature"));

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_es_port_power(char * rpc,int32_t * xml_buf_size,int32_t port,uint16_t msg_id)
{
	char port_str[] = "0";
	if(port > 2 || port < 1)
	{
		printf("nc_xml_get_es_port_power port= %d\n",port);
		return NC_TOO_MANY;
	}
	port_str[0] += port;
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ESPortPower");
	nc_ram_xml_add_child(&root,"portNum",port_str,"","");
	nc_ram_xml_add_child(&root,"RxPower","","","");
	nc_ram_xml_add_child(&root,"TxPower","","","");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

#if NC_DBG
NC_status_code nc_xml_get_es_undefined(char * rpc,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ES_UNDEFINED_NAME");
	strcpy(root.tag_value,"ES_UNDEFINED_VALUE");

	return nc_build_rpc_get(rpc,xml_buf_size,msg_id,root);
}

#endif

/************************
 * endsystem YANG RPC-REPLY
 *  **/
NC_status_code nc_xml_get_data_esid(char * rpc,int32_t * xml_buf_size, char *es_id,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESID",strlen("ESID"));
	memcpy(root.tag_value,es_id,strlen(es_id));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_es_soft_ver(char * rpc,int32_t * xml_buf_size,char *sft_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESSoftVer",strlen("ESSoftVer"));
	memcpy(root.tag_value,sft_ver,strlen(sft_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_es_cfg_ver(char * rpc,int32_t * xml_buf_size,char *cfg_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };

	memcpy(root.tag_name,"ESCfgTableVer",strlen("ESCfgTableVer"));
	memcpy(root.tag_value,cfg_ver,strlen(cfg_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_es_fpga_ver(char * rpc,int32_t * xml_buf_size, char *fpga_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESFpgaVer",strlen("ESFpgaVer"));
	memcpy(root.tag_value,fpga_ver,strlen(fpga_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}



NC_status_code nc_xml_get_data_es_port_sts(char * rpc,int32_t * xml_buf_size,ST_NC_PORT_STS pt_sts,uint16_t msg_id)
{
	char temp_str[16] = {0};
	if(pt_sts.port > 2 || pt_sts.port < 1)
	{
		printf("nc_xml_get_data_es_port_sts port= %d\n",pt_sts.port);
		return NC_TOO_MANY;
	}
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ESPortSts");
	sprintf(temp_str,"%d",pt_sts.port);
	nc_ram_xml_add_child(&root,"PortNum",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.rx_frame_cnt);
	nc_ram_xml_add_child(&root,"RxFrameCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.tx_frame_cnt);
	nc_ram_xml_add_child(&root,"TxFrameCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.crc_err_cnt);
	nc_ram_xml_add_child(&root,"CRCErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.min_frame_err_cnt);
	nc_ram_xml_add_child(&root,"MinFrameErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.max_frame_err_cnt);
	nc_ram_xml_add_child(&root,"MaxFrameErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.mac_err_cnt);
	nc_ram_xml_add_child(&root,"MACErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.ip_err_cnt);
	nc_ram_xml_add_child(&root,"IPErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.udp_err_cnt);
	nc_ram_xml_add_child(&root,"UDPErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.undefined_err_cnt);
	nc_ram_xml_add_child(&root,"UndefinedErrCnt",temp_str,"","");
	memset(temp_str,0,16);
	sprintf(temp_str,"%d",pt_sts.buff_abord_cnt);
	nc_ram_xml_add_child(&root,"BuffAbordCnt",temp_str,"","");

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_es_up_time(char * rpc,int32_t * xml_buf_size,int32_t seconds, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char tem_str[16] = {0};
	memcpy(root.tag_name,"ESUpTime",strlen("ESUpTime"));
	sprintf(tem_str,"%d",seconds);
	memcpy(root.tag_value,tem_str,16);

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

//TODO
NC_status_code nc_xml_get_data_es_online(char * rpc,int32_t * xml_buf_size,BOOL is_online, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ESOnline");
	if(TRUE == is_online)
	{
		strcpy(root.tag_value,"on");
	}
	else
	{
		strcpy(root.tag_value,"off");
	}

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_es_ibit(char * rpc,int32_t * xml_buf_size,ST_NC_ES_BIT bit, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char ok_str[8] = "OK";
	char error_str[8] = "ERROR";
	strcpy(root.tag_name,"ESIBit");
	if(0 == bit.rtc)
	{
		nc_ram_xml_add_child(&root,"RTC",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"RTC",error_str,"","");
	}

	if(0 == bit.fpga)
	{
		nc_ram_xml_add_child(&root,"FPGA",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"FPGA",error_str,"","");
	}

	if(0 == bit.port_sts)
	{
		nc_ram_xml_add_child(&root,"PortSts",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"PortSts",error_str,"","");
	}


	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_es_pbit(char * rpc,int32_t * xml_buf_size,ST_NC_ES_BIT bit, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char ok_str[8] = "OK";
	char error_str[8] = "ERROR";

	strcpy(root.tag_name,"ESPBit");
	if(0 == bit.rtc)
	{
		nc_ram_xml_add_child(&root,"RTC",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"RTC",error_str,"","");
	}

	if(0 == bit.fpga)
	{
		nc_ram_xml_add_child(&root,"FPGA",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"FPGA",error_str,"","");
	}

	if(0 == bit.port_sts)
	{
		nc_ram_xml_add_child(&root,"PortSts",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"PortSts",error_str,"","");
	}

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_es_mbit(char * rpc,int32_t * xml_buf_size,ST_NC_ES_BIT bit, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char ok_str[8] = "OK";
	char error_str[8] = "ERROR";

	memcpy(root.tag_name,"ESMBit",strlen("ESMBit"));
	if(0 == bit.rtc)
	{
		nc_ram_xml_add_child(&root,"RTC",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"RTC",error_str,"","");
	}

	if(0 == bit.fpga)
	{
		nc_ram_xml_add_child(&root,"FPGA",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"FPGA",error_str,"","");
	}

	if(0 == bit.port_sts)
	{
		nc_ram_xml_add_child(&root,"PortSts",ok_str,"","");
	}
	else
	{
		nc_ram_xml_add_child(&root,"PortSts",error_str,"","");
	}

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_es_temp(char * rpc,int32_t * xml_buf_size,int32_t temp, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char tem_str[16] = {0};
	memcpy(root.tag_name,"ESTemperature",strlen("ESTemperature"));
	sprintf(tem_str,"%d",temp);
	memcpy(root.tag_value,tem_str,16);

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_es_port_power(char * rpc,int32_t * xml_buf_size,ST_NC_ES_PORT_POWER pw, uint16_t msg_id)
{
	char port_str[] = "0";
	char rx_str[16] = {0};
	char tx_str[16] = {0};

	if(pw.port > 2 || pw.port < 1)
	{
		printf("nc_xml_get_es_port_power port= %d\n",pw.port);
		return NC_TOO_MANY;
	}
	port_str[0] += pw.port;
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	strcpy(root.tag_name,"ESPortPower");
	nc_ram_xml_add_child(&root,"portNum",port_str,"","");

	sprintf(rx_str,"%d",pw.rx_power);
	nc_ram_xml_add_child(&root,"RxPower",rx_str,"","");
	sprintf(tx_str,"%d",pw.tx_power);
	nc_ram_xml_add_child(&root,"TxPower",tx_str,"","");

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

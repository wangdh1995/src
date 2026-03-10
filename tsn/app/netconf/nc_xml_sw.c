/*
 * nc_xml_sw.c
 *
 *  Created on: 2025��11��27��
 *      Author: NST
 */
#include "tsn_netconf.h"
#include "ram_xml.h"


#if 1
/************************
 * switch YANG
 *  **/
NC_status_code nc_xml_get_swid(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWID",strlen("SWID"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_soft_ver(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWSftVer",strlen("SWSftVer"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_cfg_ver(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWCfgTableVer",strlen("SWCfgTableVer"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_fpga_ver(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWFpgaVer",strlen("SWFpgaVer"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_link_status(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWLinkStatus",strlen("SWLinkStatus"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_mode(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWMode",strlen("SWMode"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_port_sts(char * xml_buf,int32_t * xml_buf_size,int32_t port,uint16_t msg_id)
{
	char port_str[] = "00";
	if(port > 36 || port < 1) //TODO
	{
		printf("nc_xml_get_es_port_power port= %d\n",port);
		return NC_TOO_MANY;
	}
	port_str[0] += port%10;
	port_str[0] += port/10;
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESPortSts",strlen("ESPortSts"));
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

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_sw_up_time(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWUpTime",strlen("SWUpTime"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_sw_ibit(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"ESIBit",strlen("ESIBit"));
	nc_ram_xml_add_child(&root,"Position","","","");
	nc_ram_xml_add_child(&root,"APPCFG","","","");
	nc_ram_xml_add_child(&root,"RTC","","","");
	nc_ram_xml_add_child(&root,"PortSts","","","");
	nc_ram_xml_add_child(&root,"Flash","","","");
	nc_ram_xml_add_child(&root,"CPU","","","");
	nc_ram_xml_add_child(&root,"MEM","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_pbit(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWPeriodBit",strlen("SWPeriodBit"));
	nc_ram_xml_add_child(&root,"FPGA","","","");
	nc_ram_xml_add_child(&root,"CPU","","","");
	nc_ram_xml_add_child(&root,"MEM","","","");
	nc_ram_xml_add_child(&root,"RTC","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_mbit(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWMBit",strlen("SWMBit"));
	nc_ram_xml_add_child(&root,"Position","","","");
	nc_ram_xml_add_child(&root,"APPCFG","","","");
	nc_ram_xml_add_child(&root,"RTC","","","");
	nc_ram_xml_add_child(&root,"PortSts","","","");
	nc_ram_xml_add_child(&root,"Flash","","","");
	nc_ram_xml_add_child(&root,"CPU","","","");
	nc_ram_xml_add_child(&root,"MEM","","","");
	nc_ram_xml_add_child(&root,"FPGA","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_set_sw_mbit(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWMBit",strlen("SWMBit"));
	nc_ram_xml_add_child(&root,"StartSWMBIT","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_port_stauts(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWPortStatus",strlen("SWPortStatus"));

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_temp(char * xml_buf,int32_t * xml_buf_size,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWTemperature",strlen("SWTemperature"));
	nc_ram_xml_add_child(&root,"StartESMBIT","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_sw_port_power(char * xml_buf,int32_t * xml_buf_size, int32_t port,uint16_t msg_id)
{
	char port_str[] = "00";
	if(port > 36 || port < 1) //TODO
	{
		printf("nc_xml_get_es_port_power port= %d\n",port);
		return NC_TOO_MANY;
	}
	port_str[1] += port%10;
	port_str[0] += port/10;
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWPortPower",strlen("SWPortPower"));
	nc_ram_xml_add_child(&root,"portNum",port_str,"","");
	nc_ram_xml_add_child(&root,"RxPower","","","");
	nc_ram_xml_add_child(&root,"TxPower","","","");

	return nc_build_rpc_get(xml_buf,xml_buf_size,msg_id,root);
}
#endif

/************************
 * switch YANG RPC-REPLY
 *  **/
NC_status_code nc_xml_get_data_swid(char * rpc,int32_t * xml_buf_size, char *sw_id,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWID",strlen("SWID"));
	memcpy(root.tag_value,sw_id,strlen(sw_id));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_soft_ver(char * rpc,int32_t * xml_buf_size,char *sft_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWSoftVer",strlen("SWSoftVer"));
	memcpy(root.tag_value,sft_ver,strlen(sft_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_cfg_ver(char * rpc,int32_t * xml_buf_size,char *cfg_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWCfgTableVer",strlen("SWCfgTableVer"));
	memcpy(root.tag_value,cfg_ver,strlen(cfg_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_fpga_ver(char * rpc,int32_t * xml_buf_size, char *fpga_ver, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWFpgaVer",strlen("SWFpgaVer"));
	memcpy(root.tag_value,fpga_ver,strlen(fpga_ver));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_link_status(char * rpc,int32_t * xml_buf_size,char *link_status, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWLinkStatus",strlen("SWLinkStatus"));
	memcpy(root.tag_value,link_status,strlen(link_status));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_port_stat(char * rpc,int32_t * xml_buf_size,char *port_sta, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char tmp_str[64] = {0};
	NIC_PORT_STATISTIC* port_sta_str = (NIC_PORT_STATISTIC*)port_sta;
	
	bzero(tmp_str,sizeof(tmp_str));	
	sprintf(tmp_str,"%d",port_sta_str->portIndex);
	nc_ram_xml_add_child(&root,"portNum",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->RxRrameCnt);
	nc_ram_xml_add_child(&root,"RxRrameCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->TxRrameCnt);
	nc_ram_xml_add_child(&root,"TxRrameCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->CRCErrCnt);
	nc_ram_xml_add_child(&root,"CRCErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->MinFrameErrCnt);
	nc_ram_xml_add_child(&root,"MinFrameErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->MaxFrameErrCnt);
	nc_ram_xml_add_child(&root,"MaxFrameErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->gateErrCnt);
	nc_ram_xml_add_child(&root,"gateErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->meterErrCnt);
	nc_ram_xml_add_child(&root,"meterErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_sta_str->overBufErrCnt);
	nc_ram_xml_add_child(&root,"overBufErrCnt",tmp_str,"","");

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_work_mode(char * rpc,int32_t * xml_buf_size,char *sw_mode,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWMode",strlen("SWMode"));
	memcpy(root.tag_value,sw_mode,strlen(sw_mode));
	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

NC_status_code nc_xml_get_data_sw_up_time(char * rpc,int32_t * xml_buf_size,char *sw_up_time,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWUpTime",strlen("SWUpTime"));
	memcpy(root.tag_value,sw_up_time,strlen(sw_up_time));
	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_sw_port_status(char * rpc,int32_t * xml_buf_size,char *port_status, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWPortStatus",strlen("SWPortStatus"));
	memcpy(root.tag_value,port_status,strlen(port_status));

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_sw_temprature(char * rpc,int32_t * xml_buf_size,char *sw_tem,uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	memcpy(root.tag_name,"SWtemprature",strlen("SWtemprature"));
	memcpy(root.tag_value,sw_tem,strlen(sw_tem));
	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}


NC_status_code nc_xml_get_data_sw_port_power(char * rpc,int32_t * xml_buf_size,char *port_power, uint16_t msg_id)
{
	ST_NC_ROOT_NODE root = {{0},{0},{0},{0},0,{{{0},{0},{0},{0}}} };
	char tmp_str[64] = {0};
	NIC_PORT_STATISTIC* port_power_str = (NIC_PORT_STATISTIC*)port_power;
	
	bzero(tmp_str,sizeof(tmp_str));	
	sprintf(tmp_str,"%d",port_power_str->portIndex);
	nc_ram_xml_add_child(&root,"portNum",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->RxRrameCnt);
	nc_ram_xml_add_child(&root,"RxRrameCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->TxRrameCnt);
	nc_ram_xml_add_child(&root,"TxRrameCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->CRCErrCnt);
	nc_ram_xml_add_child(&root,"CRCErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->MinFrameErrCnt);
	nc_ram_xml_add_child(&root,"MinFrameErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->MaxFrameErrCnt);
	nc_ram_xml_add_child(&root,"MaxFrameErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->gateErrCnt);
	nc_ram_xml_add_child(&root,"gateErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->meterErrCnt);
	nc_ram_xml_add_child(&root,"meterErrCnt",tmp_str,"","");
	
	bzero(tmp_str,sizeof(tmp_str));		
	sprintf(tmp_str,"%d",port_power_str->overBufErrCnt);
	nc_ram_xml_add_child(&root,"overBufErrCnt",tmp_str,"","");

	return nc_build_rpc_reply_get_data(rpc,xml_buf_size,msg_id,root);
}

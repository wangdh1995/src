/*
 * ram_xml.c
 *
 *  Created on: 2025��11��27��
 *      Author: NST
 */

#include <string.h>
#include "ram_xml.h"
#include "tsn_netconf.h"

NC_status_code nc_ram_xml_add_child(ST_NC_ROOT_NODE * root,char *tag_name,char *tag_value,char *attr_name,char *attr_value)
{
	if((NULL == root) || (NULL == tag_name) || (NULL == tag_value) ||
			(NULL == attr_name) || (NULL == attr_value))
	{
		return  NC_INVALID_PARAM;
	}

	int i = root->children_cnt;
	if(i+1 > XML_CHILDREN_MAX)
	{
		return NC_TOO_MANY;
	}
	strcpy(root->children[i].tag_name,tag_name);
	strcpy(root->children[i].tag_value,tag_value);
	strcpy(root->children[i].attr_name,attr_name);
	strcpy(root->children[i].attr_value,attr_value);
	root->children_cnt ++;
	return NC_SUCCESSFUL;
}

NC_status_code nc_build_rpc_get(char *xml_buf,int32_t *buf_size,uint16_t msg_id,ST_NC_ROOT_NODE root)
{
	int i = 0;
	int used_index = 0;
	char get_xml[NC_XML_MAX_LEN] = {0}; // <get>[get_xml]</get>

	if(NULL == buf_size || NULL == xml_buf)
	{
		return NC_INVALID_PARAM;
	}
	if(*buf_size > NC_RPC_MAX_LEN)
	{
		printf("[TSN_SW_615]:xml file too large :buf_size=%d\n",*buf_size);
		return NC_INVALID_PARAM;
	}
	memset(xml_buf,0,*buf_size);

	if('\0' == root.attr_name[0]) // without attribute
	{
		sprintf(get_xml + used_index,"  <%s>",
				root.tag_name);
	}
	else
	{
		sprintf(get_xml + used_index,"  <%s %s=%s>",
				root.tag_name,root.attr_name,root.attr_value);
	}

	if(0 == root.children_cnt)
	{
		used_index = strlen(get_xml);
		sprintf(get_xml + used_index,"%s</%s>\n",
				root.tag_value,root.tag_name);
	}
	else
	{
		used_index = strlen(get_xml);
		sprintf(get_xml + used_index,"\n");
		for(i = 0; i < root.children_cnt;i++)
		{
			used_index = strlen(get_xml);
			sprintf(get_xml + used_index,"   <%s>%s</%s>\n",root.children[i].tag_name,root.children[i].tag_value,root.children[i].tag_name);

			if(used_index + 128 >= * buf_size) //128 = endocing-xmlns(0x70) + <set></set> + <rpc ..> + </rpc.>
			{
				printf("[TSN_SW_615]:overflow\n");
				return NC_BUFF_TOO_SMALL;
			}
		}

		used_index = strlen(get_xml);
		sprintf(get_xml + used_index," </%s>\n",
				root.tag_name);
	}

	snprintf(xml_buf,*buf_size,
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
			"<rpc message-id=\"%04d\" xmlns=\"urn:ietf:params:xml:nsnetconf:base:1.0\">\n"
			" <get>\n"
			"%s"
			" </get>\n"
			"</rpc>",msg_id,get_xml);
	*buf_size = strlen(xml_buf);
#if NC_DBG
		printf("[TSN_SW_615]:\n\nnc_build_rpc_get xml: \n%s\n",xml_buf);
		printf("[TSN_SW_615]:size: %d\n\n",*buf_size);
#endif
	return NC_SUCCESSFUL;
}

NC_status_code nc_build_rpc_reply_get_data(char *xml_buf,int32_t *buf_size,uint16_t msg_id,ST_NC_ROOT_NODE root)
{
	int i = 0;
	int used_index = 0;
	char data_xml[NC_XML_MAX_LEN] = {0}; // <get-data>[data_xml]</get-data>

	if(NULL == buf_size || NULL == xml_buf)
	{
		return NC_INVALID_PARAM;
	}
	if(*buf_size > NC_RPC_MAX_LEN)
	{
		printf("xml file too large :buf_size=%d\n",*buf_size);
		return NC_INVALID_PARAM;
	}
	memset(xml_buf,0,*buf_size);

	if('\0' == root.attr_name[0]) // without attribute
	{
		sprintf(data_xml + used_index,"  <%s>",
				root.tag_name);
	}
	else
	{
		sprintf(data_xml + used_index,"  <%s %s=%s>",
				root.tag_name,root.attr_name,root.attr_value);
	}
	used_index = strlen(data_xml);
	if('\0' != root.tag_value[0])//if value is not null,then has no child
	{
		sprintf(data_xml + used_index,"%s</%s>\n",
						root.tag_value,root.tag_name);
	}
	else
	{
		sprintf(data_xml + used_index,"\n");
		used_index = strlen(data_xml);
		for(i = 0; i < root.children_cnt;i++)
		{
			sprintf(data_xml + used_index,"   <%s>%s</%s>\n",
					root.children[i].tag_name, root.children[i].tag_value, root.children[i].tag_name);
			used_index = strlen(data_xml);
			if(used_index + 128  >=  *buf_size) //128 =  <set></set> + <rpc ..> + </rpc.>
			{
				printf("[TSN_SW_615]:overflow \n");
				return NC_BUFF_TOO_SMALL;
			}
		}
		sprintf(data_xml + used_index,"  </%s>\n",root.tag_name);
	}

	snprintf(xml_buf,*buf_size,
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
			"<rpc-reply message-id=\"%04d\" xmlns=\"urn:ietf:params:xml:nsnetconf:base:1.0\">\n"
			" <get-data>\n"
			"%s"
			" </get-data>\n"
			"</rpc-reply>",msg_id,data_xml);
	
	*buf_size = strlen(xml_buf);
#if NC_DBG
		printf("[TSN_SW_615]:\n\nnc_build_rpc_reply_get_data xml: \n%s\n",xml_buf);
		printf("[TSN_SW_615]:size: %d\n\n",*buf_size);
#endif
	return NC_SUCCESSFUL;
}

NC_status_code nc_build_rpc_set(char *xml_buf,int32_t *buf_size,uint16_t msg_id,ST_NC_ROOT_NODE node)
{
	int i = 0;
	int used_index = 0;
	char set_xml[NC_XML_MAX_LEN] = {0}; // <set>[set_xml]</set>

	if(NULL == buf_size || NULL == xml_buf)
	{
		return NC_INVALID_PARAM;
	}
	if(*buf_size > NC_RPC_MAX_LEN)
	{
		printf("[TSN_SW_615]:xml file too large :buf_size=%d\n",*buf_size);
		return NC_INVALID_PARAM;
	}
	memset(xml_buf,0,* buf_size);

	sprintf(set_xml + used_index,"  <%s>\n",
				node.tag_name);
	used_index = strlen(set_xml);
	for(i = 0; i < node.children_cnt;i++)
	{
		sprintf(set_xml + used_index,"   <%s>%s</%s>\n",
				node.children[i].tag_name, node.children[i].tag_value, node.children[i].tag_name);
		used_index = strlen(set_xml);
		if(used_index + 128 >= *buf_size) //128 = endocing-xmlns(0x70) + <set></set> + <rpc ..> + </rpc.>
		{
			printf("[TSN_SW_615]:overflow\n");
			return NC_BUFF_TOO_SMALL;
		}
	}
	sprintf(set_xml + used_index,"  </%s>\n",
			node.tag_name);

	snprintf(xml_buf,*buf_size,
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
			"<rpc message-id=\"%04d\" xmlns=\"urn:ietf:params:xml:nsnetconf:base:1.0\">\n"
			" <set>\n"
			"%s"
			" </set>\n"
			"</rpc>",msg_id,set_xml);
	*buf_size = strlen(xml_buf);
#if NC_DBG
		printf("[TSN_SW_615]:\n\nnc_build_rpc_set xml: \n%s\n",xml_buf);
		printf("[TSN_SW_615]:size: %d\n\n",*buf_size);
#endif
	return NC_SUCCESSFUL;
}

NC_status_code nc_build_rpc_reply_ok(char *xml_buf,int32_t *buf_size,uint16_t msg_id)
{

	if(NULL == buf_size || NULL == xml_buf)
	{
		return NC_INVALID_PARAM;
	}
	if(*buf_size > NC_RPC_MAX_LEN)
	{
		printf("[TSN_SW_615]:xml file too large :buf_size=%d\n",*buf_size);
		return NC_INVALID_PARAM;
	}
	memset(xml_buf,0,* buf_size);

	snprintf(xml_buf,*buf_size,
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
			"<rpc-reply message-id=\"%04d\" xmlns=\"urn:ietf:params:xml:nsnetconf:base:1.0\">\n"
			" <ok/>\n"
			"</rpc-reply>",msg_id);
	*buf_size = strlen(xml_buf);
#if NC_DBG
		printf("[TSN_SW_615]:\n\nnc_build_rpc_reply_ok xml: \n%s\n",xml_buf);
		printf("[TSN_SW_615]:size: %d\n\n",*buf_size);
#endif
	return NC_SUCCESSFUL;
}

NC_status_code nc_build_rpc_reply_error(char *xml_buf,int32_t *buf_size,uint16_t msg_id,char * error_msg)
{
	if(NULL == buf_size || NULL == xml_buf)
	{
		return NC_INVALID_PARAM;
	}
	if(*buf_size > NC_RPC_MAX_LEN)
	{
		printf("[TSN_SW_615]:xml file too large :buf_size=%d\n",*buf_size);
		return NC_INVALID_PARAM;
	}

	memset(xml_buf,0,* buf_size);

	snprintf(xml_buf,*buf_size,
			"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
			"<rpc-reply message-id=\"%04d\" xmlns=\"urn:ietf:params:xml:nsnetconf:base:1.0\">\n"
			" <rpc-error>\n"
			"  <error-info>\n"
			"   <error-message>%s</error-message>\n"
			"  </error-info>\n"
			" /rpc-error>\n"
			"</rpc-reply>",msg_id,error_msg);
	*buf_size = strlen(xml_buf);
#if NC_DBG
		printf("[TSN_SW_615]:\n\nnc_build_rpc_reply_error xml: \n%s\n",xml_buf);
		printf("[TSN_SW_615]:size: %d\n\n",*buf_size);
#endif
	return NC_SUCCESSFUL;
}

NC_status_code nc_parse_rpc(char * xml_buf,int32_t xml_size,ST_NC_RPC_CTX *ctx)
{
	char *pos = NULL;
	char temp_type[128] = {0};
	char temp_op_type[128] = {0};
	char *end_op_type_pos = NULL;
	char * endOfFile =xml_buf + xml_size;
	int i = 0;
	if( (NULL == xml_buf) || (NULL == ctx) )
	{
		printf("[TSN_SW_615]:nc_parse_rpc para NULL \n");
		return NC_INVALID_PARAM;
	}

	if(ctx->root.children_cnt > XML_CHILDREN_MAX)
	{
		printf("[TSN_SW_615]:root->children_cnt too much\n");
		return NC_TOO_MANY;
	}

	pos = strstr(xml_buf,"encoding=\"UTF-8\"?>\n");
	if(NULL == pos  || endOfFile <=pos )
	{
		printf("[TSN_SW_615]:nc_parse_rpc_request no encoding\n");
		return NC_OBJ_MISS;
	}

	pos = strstr(pos,"<");
	sscanf(pos,"<%16s ",temp_type);
	if(0 == strcmp("rpc-reply",temp_type) )
	{
		ctx->rpc_type = RPC_TYPE_REPLY;
	}
	else if(0 == strcmp("rpc",temp_type))
	{
		ctx->rpc_type = RPC_TYPE_RPC;
	}
	else
	{
		printf("[TSN_SW_615]:unknown rpc type : %s\n",temp_type);
		return NC_OBJ_UNKNOWN;
	}
	pos = strstr(pos,"message-id=");
	if(NULL == pos || endOfFile <=pos)
	{
		printf("[TSN_SW_615]:nc_parse_rpc_request no message-id\n");
		return NC_OBJ_MISS;
	}
	sscanf(pos,"message-id=\"%d",&(ctx->msg_id));
	pos = strstr(pos,"<");
	if(NULL == pos || endOfFile <=pos)
	{ 
		printf("[TSN_SW_615]:nc_parse_rpc_request no <get> <get-data> <set> <set-data> <reply-error> or <ok/>\n");
		return NC_OBJ_MISS;
	}
	sscanf(pos+1,"%[^>]",temp_op_type);
	if(0 == strcmp("get-data",temp_op_type))
	{
		ctx->op_type = RPC_OP_SET;
	}
	else if(0 == strcmp("get",temp_op_type))
	{
		ctx->op_type = RPC_OP_GET;
	}
	else if(0 == strcmp("set",temp_op_type))
	{
		ctx->op_type = RPC_OP_SET;
	}
	else if(0 == strcmp("rpc-error",temp_op_type))
	{
		ctx->op_type = RPC_OP_REPLY_ERROR;
	}
	else if(0 == strcmp("ok/",temp_op_type)) 
	{
		ctx->op_type = RPC_OP_OK;
		return NC_SUCCESSFUL;
	}
	else
	{
		printf("[TSN_SW_615]:unknown rpc op type : %s\n",temp_op_type);
		return NC_OBJ_UNKNOWN;
	}
	pos = strstr(pos+1,"<");
	if(NULL == pos || endOfFile <=pos)
	{
		printf("[TSN_SW_615]:nc_parse_rpc_request no root.tag\n");
		return NC_OBJ_MISS;
	}
	sscanf(pos+1,"%[^>]",ctx->root.tag_name); 
	pos = strstr(pos,">");
	if(NULL == pos || endOfFile <=pos)
	{
		printf("[TSN_SW_615]:nc_parse_rpc_request no <root_tag_name{>}root_tag_value</root_tag_name>\n");
		return NC_OBJ_MISS;
	}
	sscanf(pos+1,"%[^<]",ctx->root.tag_value);
	end_op_type_pos = strstr(pos,ctx->root.tag_name);

	i = 0;
	while(1) 
	{
		if(i >= XML_CHILDREN_MAX)
		{
			return NC_TOO_MANY; 
		}
		pos = strstr(pos,"<");
		if(NULL == pos || endOfFile <=pos || (pos +2 >=end_op_type_pos))
		{
			break;
		}
		sscanf(pos+1,"%[^>]",ctx->root.children[i].tag_name);

		pos = strstr(pos+1,">"); 
		if(NULL == pos || endOfFile <=pos)
		{
			break;
		}
		sscanf(pos+1,"%[^<]",ctx->root.children[i].tag_value);
		pos = strstr(pos+1,">");
		if(NULL == pos || endOfFile <=pos)
		{
			break;
		}
		i++;
		ctx->root.children_cnt = i;
		pos += 1;
	}
	return NC_SUCCESSFUL;
}



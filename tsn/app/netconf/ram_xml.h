/*
 * ram_xml.h
 *
 *  Created on: 2025��12��1��
 *      Author: admin
 */

#ifndef RAM_XML_H_
#define RAM_XML_H_

//#include "tsn_netconf.h"

#include "nic_platform.h"
#include "tsn_eth.h"
#include "nic_ret.h"


#define NC_XML_MAX_LEN	(1024)
/**
 * simplify the xml mode to feed the defined SRS, ST_NC_ROOT_NODE is child of <set> <get> <get-data>
 * a ST_NC_ROOT_NODE contains only one root tag and many children
 * **/
typedef struct _st_nc_ram_xml_node_
{
	char tag_name[64];
	char tag_value[128];
	char attr_name[64];
	char attr_value[128];
}ST_NC_RAM_XML_NODE;

#define XML_CHILDREN_MAX	(16)
typedef struct _st_nc_root_node_ // only two level
{
	char tag_name[64];
	char tag_value[128];
	char attr_name[64];
	char attr_value[128];
	int children_cnt;
	ST_NC_RAM_XML_NODE children[XML_CHILDREN_MAX];
}ST_NC_ROOT_NODE;


typedef enum
{
	RPC_TYPE_RPC 		= 0,
	RPC_TYPE_REPLY		= 1,
}EN_RPC_TYPE;

typedef enum
{
	RPC_OP_GET		 	= 0, // <get>
	RPC_OP_GET_DATA  	= 1, // <get-data>
	RPC_OP_SET		 	= 2, // <set>
	RPC_OP_SET_DATA	 	= 3, // <set-data>
	RPC_OP_OK		 	= 4, // <ok/>
	RPC_OP_REPLY_ERROR	= 5, // <rpc-error>
	RPC_OP_NOTIFICATION	= 6, // <nitification>
}EN_RPC_OP_TYPE;

typedef struct _ST_NC_RPC_CTX_
{
	EN_RPC_TYPE rpc_type;
	EN_RPC_OP_TYPE op_type;
	uint16_t msg_id;
	ST_NC_ROOT_NODE root;
}ST_NC_RPC_CTX;



extern NC_status_code nc_build_rpc_get(char * xml_buf,int32_t * buf_size,uint16_t msg_id,ST_NC_ROOT_NODE root);
extern NC_status_code nc_build_rpc_reply_get_data(char * xml_buf,int32_t * buf_size,uint16_t msg_id,ST_NC_ROOT_NODE root);
extern NC_status_code nc_build_rpc_set(char * xml_buf,int32_t * buf_size,uint16_t msg_id,ST_NC_ROOT_NODE node);
extern NC_status_code nc_build_rpc_reply_ok(char * xml_buf,int32_t * buf_size,uint16_t msg_id);
extern NC_status_code nc_build_rpc_reply_error(char * xml_buf,int32_t * buf_size,uint16_t msg_id,char * error_msg);
extern NC_status_code nc_parse_rpc(char * xml_buf,int32_t xml_size,ST_NC_RPC_CTX *ctx);
extern NC_status_code nc_ram_xml_add_child(ST_NC_ROOT_NODE * root,char *tag_name,char *tag_value,char *attr_name,char *attr_value);

#endif /* RAM_XML_H_ */

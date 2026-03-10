/*
 * nic_ret.h
 *
 *  Created on: 2025年12月26日
 *      Author: wei_yuhang
 */

#ifndef TSN_NIC_DRIVER_NIC_RET_H_
#define TSN_NIC_DRIVER_NIC_RET_H_


#define DRIVER_SUCCESS   		0



#define COMM_SUCCESS    				0
#define SOCK_VAR_ERROR  				-1001 //
#define SOCK_NO_ACS_FD_ERROR  			-1002 //
#define SOCK_UDP_PORT_REPEAT_ERROR  	-1003
#define SOCK_FD_REPEAT_ERROR  			-1004
#define SOCK_NO_SUCH_FD_ERROR  			-1005
#define SOCK_SEND_TO_LONG_ERROR  		-1006
#define SOCK_RECV_TO_LONG_ERROR  		-1007
#define SOCK_BUFF_SIZE_TYPE_ERROR   	-1008
#define SOCK_NIC_TIMEOUT_ERROR  		-1009
#define SOCK_NO_SUCH_PORT_ERROR  		-1010
#define SOCK_BUFF_FULL_ERROR  			-1011
#define SOCK_RECV_BUFF_OOR_ERROR  		-1012
#define SOCK_BUFF_EMPTY_ERROR  			-1013
#define SOCK_OPTION_ERROR  				-1014
#define SOCK_SEM_CREATE_ERROR  			-1015
#define SOCK_SEM_OBT_REL_ERROR  		-1016
#define SOCK_NO_SUCH_IP_ERROR  			-1017
#define SOCK_STREAM_MAP_ERROR  			-1018
#define SOCK_MSGQ_CREATE_ERROR  		-1019
#define SOCK_MSGQ_DELETE_ERROR  		-1020
#define SOCK_ADDR_NULL_ERROR   			-1021
#define SOCK_UNKOWN_SOCK_TYPE_ERROR  	-1022
#define BUFF_DMA_MALLOC_ERROR   		-1023
#define BUFF_MSGQ_SEND_ERROR   			-1024
#define BUFF_DMA_BAD_ADR_MEET_ERROR 	-1025
#define BUFF_DMA_NO_ROOM_RECYCLE_ERROR  -1026
#define PKT_UNKOWN_ETH_MAC_ERROR   		-1027
#define PKT_UNKOWN_ETH_TYPE_ERROR   	-1028
#define PKT_EAP_VAR_LEN_ERROR     		-1029
#define COMM_TASK_CREATE_ERROR     		-1050
#define COMM_PTP_PORT_ERROR     		-1051
#define COMM_PTP_TYPE_ERROR     		-1052
#define COMM_BUFFER_NULL_ERROR     		-1053
#define COMM_BUFFER_OVER_LEN_ERROR		-1054
#define COMM_WRONG_MSG_TYPE_RECVED		-1055
#define NIC_EAP_NOT_PASSED				-1056

#define  TSN_DEV_FIND_ERROR   	-3001
#define  TSN_DEV_HANDLE_ERROR   -3002
#define  TSN_DEV_GET_BAR_ERROR  -3003

#define SW_REG_FULL_ERROR  		 -4001
#define SW_REG_TO_ERROR  		 -4002   //time out
#define SW_REG_BUFF_NULL_ERROR   -4004
#define SW_REG_MALLOC_ERROR  	 -4005
#define SW_REG_EMPTY_ERROR  	 -4006
#define SW_REG_OVERSIZE_ERROR  	 -4007
#define SW_PTP_DST_PORT_ERROR  	 -4008
#define SW_DST_PORT_ERROR  		 -4009
#define SW_DST_PORT_LINK_ERROR   -4010

#define CFG_PVAR_NULL_ERROR  	 -5001
#define CFG_READ_ERROR  	 	 -5002
#define CFG_FIND_INDEX_ERROR  	 -5003
#define CFG_CFG_VAR_ERR0R 		 -5004




typedef enum
{
	NC_SUCCESSFUL 		=  0, 	/** success **/
	NC_INVALID_PARAM	= -1,	/** parameter null **/
	NC_TOO_MANY			= -2,	/**  **/
	NC_BUFF_TOO_SMALL	= -3,	/** a risk of memory overflow **/
	NC_OBJ_MISS			= -4,	/** no specific object **/
	NC_OBJ_UNKNOWN		= -5,	/** object cannot match  **/
	NC_SOCK_ERR			= -6,
	NC_NO_RPC_REQ		= -7,
	NC_ACCEPT_ERROR		= -8,
	NC_NO_MATCH			= -9,
	NC_SEND_ERROR		= -10,
	NC_MSGQ_CREAT_ERROR	= -11,
//	NC_RECV_TIME_OUT	= -12,
	NC_MSGQ_RECV_ERROR	= -13,
	NC_MSG_EMPTY		= -14,
	NC_MSGQ_SEND_ERROR	= -15,
	NC_MSGQ_FLUSH_ERROR	= -16,
	NC_RECV_WRONG_CTX	= -17,
	NC_RPC_ERROR		= -18,
	NC_NO_SUCH_NAME		= -19,
} NC_status_code;


typedef enum
{
	NIC_DRV_SUCCESS = 0,
	
}NIC_DRV_RETCODE;
#endif /* TSN_NIC_DRIVER_NIC_RET_H_ */

/*
 * netconf.h
 *
 *  Created on: 2025��11��28��
 *      Author: NST
 */

#ifndef NETCONF_H_
#define NETCONF_H_

#include "nic_platform.h"
#include "nic_comm.h"
#include "../nic_driver/nic_comm.h"
#include "ram_xml.h"
#include "nic_ret.h"
#define NC_DBG (1)

//typedef ACoreOs_id OS_MSG_ID ;

#define NC_USER_PORT	(0x7100)
#define NC_RPC_MAX_LEN	(1024)
#define NC_TASK_DELAY	(5)

#define NC_MSGQ_DEPTH	(8)
#define NC_MSGQ_SIZE	(2048)
typedef struct _ST_NC_SESSION_
{
	uint32_t sock_fd;
	TSN_sockaddr_in local_addr;
	TSN_sockaddr rt_addr;
	char rpc[NC_RPC_MAX_LEN]; // rpc msg buff(xml file)
	int32_t client_len;
	uint16_t message_id; // client maintain the global index
	OS_MSG_ID msgQ_id;

}ST_NC_SESSION;

typedef enum _EN_NC_ROLE_
{
	NC_SERVER 	= 0,
	NC_CLIENT	= 1
}EN_NC_ROLE;

typedef enum _EN_NC_ES_ONLINE_STS_
{
	NC_ES_ONLINE = 0,
	NC_ES_OFFLINE = 1,
}EN_NC_ES_ONLINE_STS;

typedef enum _EN_NC_ES_BIT_RESULT_
{
	NC_ES_BIT_OK = 0,
	NC_ES_BIT_ERROR =	1,
}EN_NC_ES_BIT_RESULT;

typedef struct _ST_NC_ES_IBIT_
{
	int rtc;
	int fpga;
	int port_sts;
}ST_NC_ES_BIT;

typedef struct _ST_NC_SW_PORT_STS_
{
	uint8_t  portIndex;
	uint32_t RxRrameCnt;
	uint32_t TxRrameCnt;
	uint32_t CRCErrCnt;
	uint32_t MinFrameErrCnt;
	uint32_t MaxFrameErrCnt;
	uint32_t gateErrCnt;
	uint32_t meterErrCnt;
	uint32_t overBufErrCnt;
}ST_NC_PORT_STS;

typedef struct _ST_NC_SW_PORT_POWER_
{
	int port;
	int rx_power;
	int tx_power;
}ST_NC_SW_PORT_POWER;

extern int32_t TSN_NC_Init(EN_NC_ROLE role);
extern NC_status_code nc_client_init(ST_NC_SESSION *session);
extern NC_status_code nc_server_init(ST_NC_SESSION *session);
extern NC_status_code nc_client_handle_rpc_reply(ST_NC_RPC_CTX ctx);
extern NC_status_code nc_server_handle_rpc(char * rpc_reply,int32_t *rpc_reply_size,ST_NC_RPC_CTX *ctx);

#endif /* NETCONF_H_ */

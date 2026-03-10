/*
 * eap_man.h
 *
 *  Created on: 2025��9��19��
 *      Author: wei_yuhang
 */

#ifndef EAP_MAN_H_
#define EAP_MAN_H_
#include "nic_platform.h"
#include "nic_comm.h"
#include "nic_drv.h"
#include "tsn/drivers/md5_cha/md5.h"
#include "nic_ret.h"
extern void socktFdEapGet(int32_t *psockfd);
extern int32_t TSN_eap_task_init();

typedef struct {
	uint64_t RTC_64;
	uint8_t portIndex;   //from 1
	uint8_t resv[2];   //from 1
}__attribute__((packed))EAP_PAYLOAD_REQ;
typedef struct {
	uint8_t md5Challenge[16];   //from 1
}__attribute__((packed))EAP_PAYLOAD_RESP;
typedef struct _eap_header {
	uint8_t code;
	uint8_t id;
	uint16_t len;
	//left is data
	uint8_t type;
	union{
		EAP_PAYLOAD_REQ  req;
		EAP_PAYLOAD_RESP resp;
	};
} __attribute__((packed))EAP_HEADER;


typedef enum _eapol_packet_type {
	EAP_PACKET = 0,
	EAPOL_START = 1,
	EAPOL_LOGOFF =2
} EAPOL_TYPE;

typedef enum _eap_type {
	IDENTITY = 1,
	MD5_CHALLENGE = 4
} EAP_TYPE;

typedef enum _eap_code {
	EAP_REQUEST = 1,
	EAP_RESPONSE = 2,
	EAP_SUCCESS =3,
	EAP_FAILURE = 4,
	EAP_SUCCESS_ACK = 5
} EAP_CODE;

typedef enum __EAP_STATE_MACHINE__
{
	eap_md5_req,
	eap_md5_resp,
	eap_md5_success,
	eap_md5_Idle
}EAP_STATE_MACHINE;
typedef struct _eapol_header {
	uint8_t ver;
	uint8_t type;
	uint16_t len; // 802.1Q will be preserved
} __attribute__((packed))EAPOL_HEADER;

typedef struct _frame_header {
	EAPOL_HEADER eapol_hdr;
	EAP_HEADER eap_hdr; // Absent in EAPOL-Start and Logoff
} __attribute__((packed))FRAME_HEADER; // Skip the 8021x header manually!

typedef union  _eth_eap_frame {
        uint8_t* content;
        FRAME_HEADER* header; // Easier to use without a cast.
                              // But is this "best practice"?
} __attribute__((packed))ETH_EAP_FRAME;

typedef enum{
	eap_success = 1,
	eap_failue =0
}EAP_STATE_RECORD;

typedef struct __EAP_STATE_INFO__
{
	uint8_t  ID;
	EAP_STATE_MACHINE  eap_state_cur;
	uint64_t RTC;
	uint64_t osTick;
}EAP_STATE_INFO;

typedef struct __EAP_CONTROL__
{
	EAP_STATE_RECORD   eap_status_control[TSN_SW_PORT_MAX_NUM + MAX_MPORT_NUM + 1];
	EAP_STATE_RECORD   port_link_status[TSN_SW_PORT_MAX_NUM + MAX_MPORT_NUM + 1];
	uint32_t    port_ctrl_lsb;
	uint32_t    port_ctrl_msb;
}EAP_CONTROL;

#define ETH_EAP_VERSION   	0x2
#define ETH_EAP_PERIOD		(2000)  /*ms*/
#define ETH_EAP_BUFF_LEN		(1024)  /*ms*/
#define ETH_EAP_SEED_LEN		(32)  /*ms*/
extern EAP_CONTROL gEapControl ;

#endif /* EAP_MAN_H_ */

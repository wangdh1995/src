/*
 * gptp_msg.h
 *
 *  Created on: 2025��4��17��
 *      Author: wei_yuhang
 */

#ifndef GPTP_MSG_H_
#define GPTP_MSG_H_
#include "nic_platform.h"
#include "gptp_struct.h"
void md_header_compose(uint8_t *sendbuff, uint8_t domainIndex, PTPMsgType msgtype,
			uint16_t ssize, ClockIdentity thisClock, uint16_t thisPort,
			uint16_t seqid, int8_t logMessageInterval);
void md_header_template(PTPMsgHeader *head, PTPMsgType msgtype, uint16_t len,
			PortIdentity *portId, uint16_t seqid, int8_t logMessageInterval,uint8_t domainIndex);

#endif /* GPTP_MSG_H_ */

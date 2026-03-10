/*
 * gptp_msg_compose.c
 *
 *  Created on: 2025��4��17��
 *      Author: wei_yuhang
 */
#include "gptp_msg_compose.h"

void md_compose_head(PTPMsgHeader *head, MDPTPMsgHeader *phead)
{
	phead->majorSdoId_messageType = (head->majorSdoId << 4) | head->messageType;
	phead->minorVersionPTP_versionPTP = (head->minorVersionPTP << 4) |
		head->versionPTP;
	phead->messageLength = (head->messageLength);
	phead->domainNumber = head->domainNumber;
	phead->minorSdoId = head->minorSdoId;
	memcpy(phead->flags, head->flags, 2);
	phead->correctionField = ((uint64_t)head->correctionField);
	memcpy(phead->messageTypeSpecific, head->messageTypeSpecific, 4);
	memcpy(phead->sourcePortIdentity.clockIdentity, head->sourcePortIdentity.clockIdentity,sizeof(ClockIdentity));
	phead->sourcePortIdentity.portNumber = (head->sourcePortIdentity.portNumber);
	phead->sequenceId = (head->sequenceId);
	phead->control = head->control;
	phead->logMessageInterval = head->logMessageInterval;
	return;
}

void md_header_template(PTPMsgHeader *head, PTPMsgType msgtype, uint16_t len,
			PortIdentity *portId, uint16_t seqid, int8_t logMessageInterval,uint8_t domainIndex)
{
	head->majorSdoId=1;
	head->messageType=msgtype;
	head->minorVersionPTP=0x1;
	head->versionPTP=2;
	head->messageLength=  tsn_btol_16(len - sizeof(ETH_HEADER));
	head->domainNumber=domainIndex;
	head->minorSdoId=0;
	switch(msgtype){
		case SYNC:
		case PDELAY_RESP:
			head->flags[0]=0x2;
			break;
		default:
			head->flags[0]=0x0;
			break;
	}
	head->flags[1]=0;
	head->correctionField=0;
	memset(head->messageTypeSpecific,0,4);
	memcpy(&head->sourcePortIdentity, portId, sizeof(PortIdentity));
	head->sequenceId=tsn_btol_16(seqid);
	head->sourcePortIdentity.portNumber = tsn_btol_16(head->sourcePortIdentity.portNumber);
	switch(msgtype){
	case SYNC:
		head->control=0x0;
		break;
	case FOLLOW_UP:
		head->control=0x2;
		break;
	default:
		head->control=0x5;
		break;
	}
	head->logMessageInterval=logMessageInterval;
	return;
}

void md_header_compose(uint8_t *sendbuff, uint8_t domainIndex, PTPMsgType msgtype,
			uint16_t ssize, ClockIdentity thisClock, uint16_t thisPort,
			uint16_t seqid, int8_t logMessageInterval)
{
	PortIdentity portId;
	PTPMsgHeader head;
	memset(sendbuff, 0, ssize);
	memcpy(portId.clockIdentity, thisClock, sizeof(ClockIdentity));
	portId.portNumber = (thisPort);
	md_header_template(&head, msgtype, ssize,&portId,seqid,logMessageInterval,domainIndex);
	md_compose_head(&head, (MDPTPMsgHeader *)sendbuff);
	return;
}

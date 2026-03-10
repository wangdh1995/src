/*
 * gptp_struct.h
 *
 *  Created on: 2025��4��17��
 *      Author: wei_yuhang
 */

#ifndef GPTP_STRUCT_H_
#define GPTP_STRUCT_H_
#include "nic_platform.h"
#include "gptp_basetypes.h"
#include "nic_comm.h"

#define LOG_TO_SEC(x)     pow(2,x)
#define MAX_PORT_NUMBER_LIMIT 48
// 10.2.3 Per-time-aware-system global variables
typedef struct _PTAS_DATA_ {
	UScaledNs clockMasterSyncInterval;
	double    clockSourceFreqOffset;
	ScaledNs  clockSourcePhaseOffset;
	uint16_t  clockSourceTimeBaseIndicator;
	uint16_t  clockSourceTimeBaseIndicatorOld;
	ScaledNs  clockSourceLastGmPhaseChange;
	double    clockSourceLastGmFreqChange;
	uint16_t  gmTimeBaseIndicator;
	ScaledNs  lastGmPhaseChange;
	double    lastGmFreqChange;
	double    gmRateRatio;
	Enumeration2  selectedState[MAX_PORT_NUMBER_LIMIT];
	ClockIdentity thisClock;
	uint8_t   domainNumber; // ��ID�Ƕ���
	int8_t    clockMasterLogSyncInterval;
	BOOL      asCapableOrAll;
	uint16_t  lastSyncSeqID;
	ClockIdentity gmIdentity;
	uint8_t   gPtpDevRole;
	BOOL      MasterDetermined;
	BOOL      MOrBkMAliveState;
	uint32_t  syncSendTimeoutTime; //ms
	int8_t    syncReceiptTimeout;  /*ͬ����ʱ�����ڵĴ���*/
	uint32_t  syncReceiptTimeoutTimeInterval;//�ĳ�ms
	BOOL      syncStableStates;
	uint64_t  syncTimeStamp64;
	uint64_t  syncTimeStamp64_master;
	uint32_t  sendSyncSeqID;
//	double 	  rate_curmulate;
	double 	  rateCurmulate;
	BOOL      syncSequenceValid;
	uint64_t  upstreamTxTime;
	uint8_t   bufferFollowUp[MAX_PTP_FRAME_SIZE];
} PTAS_DATA;

typedef struct _GPTP_SYNC_DATA_ {
	BOOL      asCapable; // for domain!=0
	int8_t    currentLogSyncInterval;
	UScaledNs syncInterval;
	uint16_t  thisPort;
	uint16_t  thisPortIndex;
	uint16_t  lastSyncSeqId;
	uint16_t  syncSeqId;
	uint64_t  syncTimeStamp64;
	uint64_t  syncTimeStamp64_master;
	uint64_t  localTimeStamp64_in;
	uint64_t  localTimeStamp64_out;
	BOOL      syncSequenceValid;
}GPTP_SYNC_DATA;


typedef struct _GPTP_PDELAY_DATA_All_DO_{
	int8_t    currentLogPdelayReqInterval;
	UScaledNs pdelayReqInterval; /**/
	double    neiborRateRatio;
	uint32_t  neighborPropDelay;
	uint16_t  allowedLostResponses;
	uint16_t  allowedFaults;
	UScaledNs neighborPropDelayThresh;
	UScaledNs neighborPropDelayMinLimit; //���������һ����Сֵ���о�ûɶ��
}GPTP_PDELAY_DATA_All_DO;

typedef struct _GPTP_PDELAY_DATA_{
	uint16_t reqSeqIdInit;
	uint16_t reqSeqIdInitPre;
	BOOL     respSeqIdValid;
	uint16_t reqSeqIdResp;
	uint32_t pdelayReqTimeoutTime; /*���ڿ���*/
//	GPTP_PDELAY_DATA_All_DO *forAllDomain;

	int8_t    currentLogPdelayReqInterval;
	UScaledNs pdelayReqInterval; /**/
	double    neiborRateRatio;
	uint32_t  neighborPropDelay;
	uint16_t  allowedLostResponses;
	uint16_t  allowedFaults;
	UScaledNs neighborPropDelayThresh;
	UScaledNs neighborPropDelayMinLimit; //���������һ����Сֵ���о�ûɶ��

	uint64_t t1TsInit;
	uint64_t t2TsInit;
	uint64_t t3TsInit;
	uint64_t t4TsInit;
	uint64_t t1TsInitPre;
	uint64_t t2TsInitPre;
	uint64_t t3TsInitPre;
	uint64_t t4TsInitPre;
	uint64_t t1TsResp;
	uint64_t t2TsResp;
	uint64_t t3TsResp;
	uint64_t t4TsResp;

} GPTP_PDELAY_DATA;

// 11.4 Message formats
typedef enum {
	SYNC = 0,
	DELAY_REQ,
	PDELAY_REQ = 2,
	PDELAY_RESP = 3,
	RESERVED_04,
	RESERVED_05,
	RESERVED_06,
	RESERVED_07,
	FOLLOW_UP = 8,
	DELAY_RESP,
	PDELAY_RESP_FOLLOW_UP = 10,
	ANNOUNCE,
	SIGNALING,
	MANAGEMENT,
	RESERVED_14,
	RESERVED_15,
} PTPMsgType;

typedef struct MDPortIdentity {
	ClockIdentity clockIdentity;
	uint16_t portNumber;
} __attribute__((packed)) MDPortIdentity;
// 11.4.2 Header
typedef struct MDPTPMsgHeader {
	uint8_t  dmac[6];
	uint8_t  smac[6];
	uint16_t ethType;
	uint8_t  majorSdoId_messageType;
	uint8_t  minorVersionPTP_versionPTP;
	uint16_t messageLength;
	uint8_t  domainNumber;
	uint8_t  minorSdoId;
	uint8_t  flags[2];
	int64_t  correctionField;
	uint8_t  messageTypeSpecific[4];
	MDPortIdentity sourcePortIdentity;
	uint16_t sequenceId;
	uint8_t  control;
	int8_t   logMessageInterval;
} __attribute__((packed)) MDPTPMsgHeader;
// 11.4.3.1 General Sync message specifications
typedef struct MDPTPMsgSync {
	MDPTPMsgHeader head;
	uint8_t reserved[10];
} __attribute__((packed)) MDPTPMsgSync;

// 10.6.2 Message formats - Header   no align packed
typedef struct PTPMsgHeader {
	uint8_t  dmac[6];
	uint8_t  smac[6];
	uint16_t ethType;
	Nibble   majorSdoId;
	Enumeration4 messageType;
	UInteger4    minorVersionPTP;
	UInteger4    versionPTP;
	uint16_t     messageLength;
	uint8_t  domainNumber;
	uint8_t  minorSdoId;
	Octet2   flags;
	int64_t  correctionField;
	Octet4   messageTypeSpecific;
	PortIdentity sourcePortIdentity;
	uint16_t sequenceId;
	uint8_t  control;
	int8_t   logMessageInterval;
} PTPMsgHeader;

// 11.4.5 Pdelay_Req message
typedef struct MDPTPMsgPdelayReq {
	MDPTPMsgHeader head;
	uint8_t reserved0[10];
	uint8_t reserved1[10];
} __attribute__((packed)) MDPTPMsgPdelayReq;

typedef struct MDScaledNs {
	int16_t  nsecMsb;
	int64_t  nsecLsb;
	uint16_t subns;
} __attribute__((packed)) MDScaledNs;
// 11.4.4.3 Follow_Up information TLV
typedef struct MDFollowUpInformationTLV {
	uint16_t tlvType_ns;
	uint16_t lengthField_ns;
	uint8_t  organizationId[3];
	uint8_t  organizationSubType[3];
	int32_t  cumulativeScaledRateOffset;
	uint16_t gmTimeBaseIndicator;
	MDScaledNs lastGmPhaseChange;
	int32_t  scaledLastGmFreqChange;
} __attribute__((packed)) MDFollowUpInformationTLV;

typedef struct MDTimestamp {
	uint16_t secondMsb;
	uint32_t secondLsb;
	uint32_t nanoseconds;
} __attribute__((packed)) MDTimestamp;

// 11.4.4 Follow_Up
// 11.4.4.1 General Follow_Up message specifications
typedef struct MDPTPMsgFollowUp {
	MDPTPMsgHeader head;
	MDTimestamp    preciseOriginTimestamp;
	MDFollowUpInformationTLV FUpInfoTLV;
} __attribute__((packed)) MDPTPMsgFollowUp;

// 11.4.6 Pdelay_Resp message
typedef struct MDPTPMsgPdelayResp {
	MDPTPMsgHeader head;
	MDTimestamp    requestReceiptTimestamp;
	MDPortIdentity requestingPortIdentity;
} __attribute__((packed)) MDPTPMsgPdelayResp;

// 11.4.7 Pdelay_Resp_Follow_Up message
typedef struct MDPTPMsgPdelayRespFollowUp {
	MDPTPMsgHeader head;
	MDTimestamp    requestOriginTimestamp;
	MDPortIdentity requestingPortIdentity;
} __attribute__((packed)) MDPTPMsgPdelayRespFollowUp;

#endif /* GPTP_STRUCT_H_ */

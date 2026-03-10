/*
 * qci_test_struct.h
 *
 *  Created on: 2026年1月23日
 *      Author: wei_yuhang
 */

#ifndef QCI_TEST_STRUCT_H_
#define QCI_TEST_STRUCT_H_

#include "nic_cfg.h"


typedef struct QCI_TEST_CFG__
{
	uint32_t portid;
	uint32_t qci_en;
	uint32_t qci_str_num;
	QCI_TEST_STREAM stream[8];
	uint32_t qci_meter_num;
	QCI_TEST_METER  meter[8];
	GATE_LIST	  gateList;
}QCI_TEST_CFG;



typedef struct QCI_TEST_STREAM_
{
	uint32_t IP;
	uint32_t PCP;
	uint32_t maxSdu;
	uint32_t gateid;
	uint32_t meterid;

}QCI_TEST_STREAM;

typedef struct QCI_TEST_METER__
{
	uint32_t meterId;
	uint32_t CBS;
	uint32_t CIR;
	uint32_t CF;
}QCI_TEST_METER;



#endif /* QCI_TEST_STRUCT_H_ */

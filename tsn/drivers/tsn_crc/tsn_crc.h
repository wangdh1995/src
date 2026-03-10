/*
 * FcCrc.h
 *
 *  Created on: 2022年4月27日
 *      Author: Administrator
 */

#ifndef TSNCRC_H_
#define TSNCRC_H_
/*
 *一口Linux
 *2021.6.21
 *version: 1.0.0
*/

#define TSN_CRC_SUCCESS  0

#define TSN_CRC_ERROR   -1
#include <stdio.h>

typedef struct {
	uint8_t width;
	uint32_t poly;
	uint32_t init;
	BOOL refIn;
	BOOL refOut;
	uint32_t xorOut;
}CRC_Type;

typedef enum {
	REF_4BIT = 4,
	REF_5BIT = 5,
	REF_6BIT = 6,
	REF_7BIT = 7,
	REF_8BIT = 8,
	REF_16BIT = 16,
	REF_32BIT = 32
}REFLECTED_MODE;

extern uint32_t CrcCheck(CRC_Type crcType, const uint8_t *buffer, uint32_t length);
extern int32_t  calculate_CRC32 (void *pStart, uint32_t uSize,uint32_t crcCheck);
#endif /* FCCRC_H_ */

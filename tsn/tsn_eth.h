/*
 * tsn_eth.c
 *
 *  Created on: 2024��8��30��
 *      Author: wei_yuhang
 */

#ifndef __tsn_eth_h__
#define __tsn_eth_h__
#include "nic_platform.h"

//#define EAP
//#define GPTP

#define  tsn_btol_16(x)    (uint16_t)(((((uint16_t)x) & 0xff ) << 8) | (( ((uint16_t)x) & 0xff00) >> 8))
#define  tsn_btol_32(x)    (uint32_t)(((((uint32_t)x) & 0xff ) <<24) | (( ((uint32_t)x) & 0xff00) << 8) | (( ((uint32_t)x) & 0xff0000) >> 8)|(( ((uint32_t)x) & 0xff000000) >> 24))

#define tsn_btol_64(x) \
    ((((uint64_t)(x) & 0xff00000000000000ull) >> 56) | \
     (((uint64_t)(x) & 0x00ff000000000000ull) >> 40) | \
     (((uint64_t)(x) & 0x0000ff0000000000ull) >> 24) | \
     (((uint64_t)(x) & 0x000000ff00000000ull) >> 8) | \
     (((uint64_t)(x) & 0x00000000ff000000ull) << 8) | \
     (((uint64_t)(x) & 0x0000000000ff0000ull) << 24) | \
     (((uint64_t)(x) & 0x000000000000ff00ull) << 40) | \
     (((uint64_t)(x) & 0x00000000000000ffull) << 56))




#endif

/*
 * tsn_opInfo.h
 *
 *  Created on: 2025��5��9��
 *      Author: wei_yuhang
 */

#ifndef TSN_OPINFO_H_
#define TSN_OPINFO_H_

#include "nic_platform.h"
#include "tsn_i2c.h"


#define OP8515_TXREG   0x80
#define OP8515_RXREG   0xB0
#define OP8515_VOLREG   0x14
#define OP8515_TEMREG   0x12

#define OP8515_VOLLEN       0x2 //byte
#define OP8515_TEMLEN       0x2 //byte

#define OP8515_OPLEN_PERCH  0x2 //byte
#define OP8515_CHNUM   12  //tx RX == 24


#define  OP0_PCIE_BAR_OFFSET   0x30000
#define  OP1_PCIE_BAR_OFFSET   0x40000

#define OP_SLAVE_ADDR     (0xA0>>1)
#endif /* TSN_OPINFO_H_ */

/*
 * tsn_bit.c
 *
 *  Created on: 2025Äê1ÔÂ3ÈÕ
 *      Author: 13723
 */

#include "bspBit.h"
#include "bspFlashDrv.h"
#include "bspNvramDrv.h"
#include"bspPcieDrv.h"

int32_t	tsn_cpu_bit()
{
	return bspCpuBit();
}

int32_t	tsn_ram_bit()
{
	return bspRamBit();
}

int32_t	tsn_flash_bit()
{
	return bspFlashBit(0);
}
int32_t	tsn_nvram_bit()
{
	return bspNvramBit(0);
}

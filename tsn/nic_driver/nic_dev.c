
#include "nic_dev.h"

extern int32_t TSN_para_cfg(void);
extern int32_t TSN_routemap_cfg(void);

TSN_DEV_MIB*  tsnHandle = NULL;
int32_t TSN_find_dev(int32_t vendorId,int32_t deviceId,int32_t* BusNo,int32_t *DeviceNo,int32_t* FuncNo,uint32_t *bar0Addr)
{
	int32_t retval = 0;
	retval = TsnPciFindDevice(0,0xA615,0xFD00,0,BusNo,DeviceNo,FuncNo);
	if(retval != 0)
	{
		return TSN_DEV_FIND_ERROR;
	}
	retval = TsnPciConfigInLong(0,*BusNo,*DeviceNo,*FuncNo,0x10,bar0Addr);
	if(retval != 0)
	{
		return TSN_DEV_GET_BAR_ERROR;
	}
	set_pci_bar0(*bar0Addr);
	return DRIVER_SUCCESS;
}

int32_t TSN_Create_Device(uint32_t uiDeviceId,TSN_HANDLE  *hDev)
{
	int32_t vendorId = 0xA615;
	int32_t deviceId = 0xFD00;
	int32_t BusNo = 0;
	int32_t DeviceNo = 0;
	int32_t FuncNo = 0;
	uint32_t bar0Addr = 0;
	int32_t retVal = 0;
	retVal = TSN_find_dev(vendorId,deviceId,&BusNo,&DeviceNo,&FuncNo,&bar0Addr);
	if(retVal != 0)
	{
		return retVal;
	}
	*(TSN_HANDLE*)hDev =  (TSN_HANDLE) malloc(sizeof(TSN_DEV_MIB));
	if(hDev == NULL)
	{
		return TSN_DEV_HANDLE_ERROR;
	}
	tsnHandle = (TSN_DEV_MIB*)(*hDev);
	tsnHandle->tsnDevInfo.vendorId = 0x615A;
	tsnHandle->tsnDevInfo.devId = 0xFD00;
	tsnHandle->tsnDevInfo.busNo = BusNo;
	tsnHandle->tsnDevInfo.devId = DeviceNo;
	tsnHandle->tsnDevInfo.funcNo = FuncNo;
	tsnHandle->tsnDevInfo.pcieBar0 = bar0Addr;
	return DRIVER_SUCCESS;
}

int32_t TSN_Device_initialize(TSN_HANDLE hDev)
{
	TSN_DEV_MIB *tsnHandle;
	int32_t retval = 0;
	if(hDev ==NULL)
	{
		return TSN_DEV_HANDLE_ERROR;
	}
	tsnHandle = (TSN_DEV_MIB *)hDev;
	tsnHandle->tsnSwCfg = &gTsnSwCfg;

	retval = nic_drv_init(&tsnHandle->tsnDevInfo.nicDrvHd);
	if(retval != 0)
	{
		printf("[TSN_SW_615]:nic_drv_init init error \n");
		return retval;
	}
	printf("[TSN_SW_615]:nic_drv_init init ok \n");
	
	retval = TSN_comm_init();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:TSN_comm_init  error \n");
		return retval;
	}
	printf("[TSN_SW_615]:TSN_comm_init  ok \n");
	
	retval = TSN_sw_cfgparse();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:TSN_sw_cfgparse init error \n");
		return retval;
	}
	printf("[TSN_SW_615]:TSN_sw_cfgparse  ok \n");
	
	retval = TSN_routemap_cfg();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:TSN_routemap_cfg init error \n");
		return retval;
	}
	printf("[TSN_SW_615]:TSN_routemap_cfg init ok \n");

	retval = TSN_para_cfg();
	if(retval != 0)
	{
		printf("[TSN_SW_615]:TSN_para_cfg init  error \n");
		return retval;
	}
	printf("[TSN_SW_615]:TSN_para_cfg init ok \n");
	retval = TSN_recv_task_init();
	if(retval!= 0)
	{
		printf("[TSN_SW_615]:TSN_recv_task_init failed ,retval %d \n",retval);
		return retval;
	}
	printf("[TSN_SW_615]:TSN_recv_task_init success \n");
#if 0
	retval = TSN_gptp_init(tsnHandle->tsnSwCfg);
	if(retval!= 0)
	{
		printf("[TSN_SW_615]:TSN_gptp_init failed ,retval %d \n",retval);
		return retval;
	}
	printf("[TSN_SW_615]:TSN_gptp_init success \n");
#endif
#if 1
	retval = TSN_eap_task_init();
	if(retval!= 0)
	{
		printf("[TSN_SW_615]:TSN_eap_task_init failed ,retval %d \n",retval);
		return retval;
	}
	printf("[TSN_SW_615]:TSN_eap_task_init success \n");
#endif

	
	return DRIVER_SUCCESS;
}


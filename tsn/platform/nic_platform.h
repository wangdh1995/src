

#ifndef NIC_PLATFORM_H_
#define NIC_PLATFORM_H_


#include <sys/socket.h>
#include <netinet/in.h>
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include <semaphore.h>
#include "math.h"


#define TSN_AVIC615_TM3



#ifdef TSN_AVIC615_TM3
	#include "sysTypes.h"
	#include "tasks.h"
	#include "mosTypes.h"
	#include "attribute.h"
	#include "acClock.h"
	#include "cache.h"
	#include "acClock.h"
	#include "msgLib.h"
	#include "time.h"
	#include "timetypes.h"
	#include "msgLib.h"
	
	#include <socket.h>
	#include <inet/netinet/in.h>
	#include "arpa/inet.h"
	typedef ACoreOs_id OS_SEM_ID ;
	typedef ACoreOs_id OS_MSG_ID ;
#else
	#define  POINTER   			(void*)
	typedef unsigned int 		BOOL;       /* Boolean value   */
	typedef unsigned int 		uint32_t;
	typedef unsigned long long  uint64_t;
	typedef unsigned short  	uint16_t;
	typedef unsigned char  		uint8_t;
	typedef signed 	 int 		int32_t;
	typedef signed 	 long long  int64_t;
	typedef signed   short  	int16_t;
	typedef signed   char  		int8_t;
	typedef void 				(*osfunction )();
#endif

	#define  POINTER   (void*)
	typedef unsigned int BOOL;       /* Boolean value   */
	typedef void (*osfunction )();
typedef struct {
	uint8_t *pcie_bar_0;  /*�Ĵ����������ַ*/
	int32_t fdNic;
	uint64_t memorySpaceBaseAddr; 
	uint32_t memorySpaceBaseAddr_phy;  
}NIC_DEV_INFO;


#if  defined (TSN_AVIC615_TM3)

extern int32_t bspPciFindDevice  (int32_t dev, uint16_t vendorID, uint16_t deviceId, int32_t index, int32_t* pBusNo, int32_t* pDevNo, int32_t* pFuncNo);
extern int32_t bspPciConfigInLong(int32_t dev, int32_t busNo, int32_t deviceNo, int32_t funcNo, int32_t address, uint32_t * pData);
#define TsnPciFindDevice(dev, vendorID, deviceId, index, pBusNo, pDevNo,pFuncNo) 	bspPciFindDevice  (dev, vendorID, deviceId, index, pBusNo, pDevNo, pFuncNo)
#define TsnPciConfigInLong(dev, busNo, deviceNo, funcNo, address, pData)   			bspPciConfigInLong(dev, busNo, deviceNo, funcNo, address, pData)
#define  OS_SEM_CREATE(SEM_NAME,SEM_ID)  					ACoreOs_semaphore_create(SEM_NAME,1,ACOREOS_PRIORITY|ACOREOS_BINARY_SEMAPHORE|ACOREOS_INHERIT_PRIORITY,0,&SEM_ID)
#define  OS_SEM_TAKE(ID)  									ACoreOs_semaphore_obtain(ID,ACOREOS_WAIT,0xFFFFFFFF)
#define  OS_SEM_FREE(ID)  									ACoreOs_semaphore_release(ID)
#define  OS_TICK_GET(CTS64)  								ACoreOs_clock_get(ACOREOS_CLOCK_GET_TICKS_SINCE_BOOT,&CTS64)
#define  OS_DELAY(TICK_MS)    								ACoreOs_task_wake_after(TICK_MS)
#define  OS_MSGQ_DEL(MSGQ_ID)  								ACoreOs_msgqueue_delete(MSGQ_ID)
#define  OS_MSGQ_CREATE(MSGQ_NAME,DEPTH,SIZE,MSGQ_ID)		ACoreOs_msgqueue_create(MSGQ_NAME,DEPTH,SIZE, ACOREOS_FIFO,&MSGQ_ID)
#define  OS_MSGQ_SEND(MSGQ_ID,QBUFF,SIZE)					ACoreOs_msgqueue_send(MSGQ_ID,&QBUFF,SIZE,ACOREOS_NO_WAIT, 0)
#define  OS_MSGQ_RECV(MSGQ_ID,QBUFF,SIZE)	    			ACoreOs_msgqueue_receive(MSGQ_ID,(void *)&QBUFF,&SIZE,ACOREOS_NO_WAIT,0)
#define  OS_MSGQ_RECV_WAIT(MSGQ_ID,QBUFF,SIZE,WAIT)			ACoreOs_msgqueue_receive(MSGQ_ID,(void *)QBUFF,&SIZE,ACOREOS_WAIT,WAIT)
#define  OS_MSGQ_FLUSH(MSGQ_ID,PCOUNT)  					ACoreOs_msgqueue_flush(MSGQ_ID,(UINT32 *)PCOUNT)
#define  OS_MSGQ_GET(NAME,DEPTH,LEN)						ACoreOsMP_msgqueue_create((OS_MSG_ID)NAME,DEPTH,LEN,ACOREOS_FIFO);


#define  OS_TASK_CREATE(TASK_NAME,TASK_PARA,TASK_ID)		ACoreOs_task_create((uint8_t*)TASK_NAME,&TASK_PARA,&TASK_ID)
#define  OS_TASK_START(TASK_ID,TASK_MAIN)	 				ACoreOs_task_start(TASK_ID,TASK_MAIN,0)  
#define  OS_DMA_MALLOC(SIZE)  						 		ACoreOs_cache_dmamalloc(SIZE)
#define  OS_SUCCESS	  										ACOREOS_SUCCESSFUL

#endif

extern int32_t os_task_spawn(int8_t * taskName,osfunction taskEntry,uint32_t stacSize,uint8_t prioty);


#define SW_EAP_SELF_TEST  1



extern NIC_DEV_INFO nicDevInfo;

#endif /* NIC_PLATFORM_H_ */

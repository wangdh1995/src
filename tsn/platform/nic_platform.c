/*�豸������أ������豸����ʼ�����ر��豸��*/



//#include "../tsn_type.h"
#include "nic_platform.h"

NIC_DEV_INFO nicDevInfo = {0};

int32_t os_task_spawn(int8_t * taskName,osfunction taskEntry,uint32_t stacSize,uint8_t prioty)
{

	ACoreOs_Task_Param taskCreateParam;
	ACoreOs_id task_id;
	taskCreateParam.affinity = -1;
	taskCreateParam.attribute_set =  ACOREOS_PREEMPT;
	taskCreateParam.domain = ACOREOS_KERNEL_ID;   //
	taskCreateParam.initial_priority = prioty;
	taskCreateParam.stack_size = stacSize;
	int32_t ret = 0;
	ret =  ACoreOs_task_create((ACoreOs_name)taskName,&taskCreateParam,&task_id);
	if(ret != 0)
	{
		printf("[TSN_SW_615]:Error to create task\n");
	}
	ret =  ACoreOs_task_start(task_id,(ACoreOs_task_entry)taskEntry,0);  //�������
	if(ret != 0)
	{
		printf("[TSN_SW_615]:error to start  period task\n");
	}
	printf("[TSN_SW_615]:success to start  period task\n");
	return ret;
}
/*file end*/

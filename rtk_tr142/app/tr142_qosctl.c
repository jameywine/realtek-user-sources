#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <rtk/rtk_tr142.h>

#define TR142_DEV_FILE "/dev/rtk_tr142"

#ifndef DBPRINT
#define DBPRINT(L, F, ARGS...) fprintf(stderr, F, ##ARGS)
#endif

static int setup_pon_queues(unsigned char policy)
{
	int qEntryNum, i, fd, ret=0;
	rtk_tr142_qos_queues_t queues = {0};
	unsigned char queue_num=8;
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	unsigned char qosEnable=1;
#endif

	fd = open(TR142_DEV_FILE, O_WRONLY);
	if(fd < 0)
	{
		fprintf(stderr, "ERROR: failed to open %s\n", TR142_DEV_FILE);
		return -1;
	}
	
	memset(&queues, 0, sizeof(rtk_tr142_qos_queues_t));
	for(i = 0; i < queue_num; i++)
	{
		queues.queue[i].enable = 1;
		queues.queue[i].type = policy;

		if(policy==WFQ_WRR_PRIORITY)
		{
			switch(i)
			{
			case 0:
				queues.queue[i].weight = 40;
				break;
			case 1:
				queues.queue[i].weight = 30;
				break;
			case 2:
				queues.queue[i].weight = 20;
				break;
			case 3:
				queues.queue[i].weight = 10;
				break;
			default:
				queues.queue[i].weight = 0;
				break;
			}
		}

#if defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
		if (policy== STRICT_PRIORITY)
		{
			queues.queue[i].priority = (i + 1);
		}
		else
			queues.queue[i].priority = 0;
#endif
	}
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	queues.qos_Enable = qosEnable;
	queues.qos_user_QueueNum = queue_num;
#endif
	if((ret=ioctl(fd, RTK_TR142_IOCTL_SET_QOS_QUEUES, &queues)) != 0)
	{
		fprintf(stderr, "ERROR: set PON QoS queues failed\n");
	}
	close(fd);
	
	return ret;
}

static int clear_pon_queues(void)
{
	int qEntryNum, i, fd, ret=0;
	rtk_tr142_qos_queues_t queues = {0};

	fd = open(TR142_DEV_FILE, O_WRONLY);
	if(fd < 0)
	{
		DBPRINT(1, "ERROR: failed to open %s\n", TR142_DEV_FILE);
		return -1;
	}
	
	memset(&queues, 0, sizeof(rtk_tr142_qos_queues_t));
	if((ret=ioctl(fd, RTK_TR142_IOCTL_SET_QOS_QUEUES, &queues)) != 0)
	{
		DBPRINT(1, "ERROR: set PON QoS queues failed\n");
	}
	close(fd);
	
	return ret;
}


int main(int argc, char *argv[])
{
	int ret = -1;
	if(argc != 2){
		fprintf(stderr, "Usage: %s [sp|wrr]\n", argv[0]);
		return -1;
	}

	if(strcmp(argv[1], "sp") == 0)
		ret = setup_pon_queues(STRICT_PRIORITY);
	else if(strcmp(argv[1], "wrr") == 0)
		ret = setup_pon_queues(WFQ_WRR_PRIORITY);
	else if(strcmp(argv[1], "disable") == 0)
		ret = clear_pon_queues();
	else
		fprintf(stderr, "Usage: %s [sp|wrr]\n", argv[0]);
		
	return ret;
}


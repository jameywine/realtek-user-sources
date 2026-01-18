#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <time.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <stdlib.h>
#include <linux/wireless.h>
#include <sys/sysinfo.h>

#include "mib.h"
#include "sysconfig.h"
#include "utility.h"

static char *tmp_file = "/tmp/tmp.txt";
static int wlan_schl=0;
static int wlan_schkmulti[NUM_WLAN_INTERFACE]={0};
unsigned int SCHEDULE_MODE[NUM_WLAN_INTERFACE]={0};

#define WLAN_SCHEDULE_FILE "/var/wlsch.conf"
extern int wlan_idx;

const char HOSTAPD_CLI[] = "/bin/hostapd_cli";
#define MAX_VWLAN_INT_NUM 4
#define WLSCH_TIMER_COUNT 3

#define SLEEP_TIME	3
#define MAX_WLAN_INT_NUM 2 /*we assume Max 2 WLAN interface */
static int pre_enable_state = -1;
static int pre_enable_state_new[MAX_WLAN_INT_NUM] = {-1,-1};

#if 1
static char enable_dbg;
#define DEBUG_PRINT(fmt, arg...)    do{if(enable_dbg)printf(fmt, ##arg);}while(0)
#endif

typedef struct ps_info {
	unsigned int fTime;
	unsigned int tTime;
	unsigned int action;
	unsigned int date;
}ps_info_T,*ps_info_Tp;

#if defined(TIMER_TASK_SUPPORT)
#include <getopt.h>
#include <signal.h>

#define MAX_TASK_ACTION_LEN  		20
#define TIMER_TASK_STR_REBOOT 		"ToReboot"
#define TIMER_TASK_STR_HEALTHMODE   "ToSetHealthMode"
#define WRITE_FLASH_PROG			("flash")
#define PARAM_TEMP_FILE				("/tmp/task_timer_file")
#define MAX_TASK_SCHEDULE_NUM 		(10*7) 
#define SECONDS_OF_A_DAY    86400

typedef struct task_info {
	unsigned int fTime;	//unit:second
	unsigned int taskid;
	unsigned int date;  //0:Sun, 1:Mon, 2:Tue, ..., 6:Sat, 7:everyday
	unsigned char action[MAX_TASK_ACTION_LEN];
	unsigned int tTime;
	unsigned int index;
	unsigned char loop;
	unsigned char done;
	unsigned int mib_tbl_idx;
}task_info_T, *task_info_Tp;

static char sigusr1_set;

static void handle_sigusr1(int sig)
{
	printf("[%s:%s]\n", __FILE__, __FUNCTION__);
	if(sigusr1_set==0)
	{
		sigusr1_set = 1;
	}
}

static void handle_sigterm(int sig)
{
	printf("[%s:%s]\n", __FILE__, __FUNCTION__);
	while(isFileExist(WLAN_SCHEDULE_PID_FNAME))
		unlink(WLAN_SCHEDULE_PID_FNAME);
	
	_exit(0);
}

static void log_pid()
{
	FILE *fp = NULL;

	fp = fopen(WLAN_SCHEDULE_PID_FNAME, "w+");
	if(fp==NULL)
		perror("wlan_schedule log_pid");
	else{
		char buf[64] = {0};

		snprintf(buf, sizeof(buf), "%d\n", getpid());
		fputs(buf, fp);
		fclose(fp);
	}
}

#endif

static int get_ax_flag(char *wlan_if, unsigned int *is_ax_support)
{
	unsigned int intVal=0;
	char filename_ax[64] = {0};
	DIR *dir=NULL;

	snprintf(filename_ax, sizeof(filename_ax), "/proc/net/rtk_wifi6/%s", wlan_if);
	dir = opendir(filename_ax);
	if(dir){
		intVal = 1;
		closedir(dir);
	}

	*is_ax_support = intVal;
	return 0;
}

static int write_line_to_file(char *filename, int mode, char *line_data)
{
	unsigned char tmpbuf[512];
	int fh=0;

	if(mode == 1) {/* write line datato file */
		
		fh = open(filename, O_RDWR|O_CREAT|O_TRUNC);
		
	}else if(mode == 2){/*append line data to file*/
		
		fh = open(filename, O_RDWR|O_APPEND);	
	}
	
	if (fh < 0) {
		fprintf(stderr, "Create %s error!\n", filename);
		return 0;
	}
	sprintf((char *)tmpbuf, "%s", line_data);
	write(fh, tmpbuf, strlen((char *)tmpbuf));

	close(fh);
	return 1;
}
extern int set_wlan_idx_by_wlanIf(unsigned char * ifname,int *vwlan_idx);
static int rtk_wlan_set_wlan_enable(unsigned char *ifname, unsigned int enable)
{
	int ret = -1;
	int vwlan_idx;
	unsigned int intValue;
	char mibChar;
	MIB_CE_MBSSIB_T WlanEnable_Entry;
	if(ifname==NULL)
		return (-1);
	memset(&WlanEnable_Entry,0,sizeof(MIB_CE_MBSSIB_T));
	
	mib_save_wlanIdx();
	if((set_wlan_idx_by_wlanIf(ifname,&vwlan_idx))==(-1)){
		goto exit;
	}
	
	if(!mib_chain_get(MIB_MBSSIB_TBL, vwlan_idx, (void *)&WlanEnable_Entry))
		goto exit;
	
	if(enable==0){
		WlanEnable_Entry.wlanDisabled = 1;
		intValue = 1;
	}else if(enable==1){
		WlanEnable_Entry.wlanDisabled = 0;
		intValue = 0;
	}
	
	mib_chain_update(MIB_MBSSIB_TBL, (void *)&WlanEnable_Entry, vwlan_idx);		

	ret=0;

	// just for root
	if(vwlan_idx==0)
	{
		mibChar=(char)((unsigned int)intValue);
		if(!mib_set(MIB_WLAN_DISABLED,(void *)&mibChar))
			ret = (-1);
	}

	// for vxd
	intValue = 1;
	mibChar=(char)((unsigned int)intValue);	
	if(vwlan_idx==WLAN_REPEATER_ITF_INDEX)
	{
#ifdef WLAN_UNIVERSAL_REPEATER
		mib_set(MIB_REPEATER_ENABLED1, (void *)&mibChar);
#endif
	}
exit:
	mib_recov_wlanIdx();

	return ret; 
}

static int is_wlan_exist(int index)
{
	char tmpbuf[100], *ptr;
	char wlanIntname[10];
	FILE *fp;
	
	sprintf(tmpbuf, "ifconfig > %s", tmp_file);
	system(tmpbuf);
	
	fp = fopen(tmp_file, "r");
	if (fp == NULL)
		return 0;
	sprintf(wlanIntname,WLAN_IF,index);
	while (fgets(tmpbuf, 100, fp)) {
		ptr = strstr(tmpbuf, wlanIntname);	
		if (ptr) {
			if (strlen(ptr) <= 5)
				break;
			if (*(ptr+5) != '-')
				break;
		}
	}
	fclose(fp);

#if IS_AX_SUPPORT
	if(ptr)
	{
		if (!is_interface_run(wlanIntname))
		{
			ptr = NULL;
		}
	}
#endif

	return (ptr ? 1 : 0);
}

static void enable_wlan(int index) 
{
	int wlan_enabled;
	int i;
	char cmdBuffer[128];
	char wlan_ifname[32];
#ifdef CONFIG_RTL8186_KB
	int guest_enabled;
#else
	int repeader_enabled;
	int guest0_enabled;
	int guest1_enabled;
	int guest2_enabled;
	int guest3_enabled;
	int guest_enabled=0;
#endif
	unsigned int is_ax=0;
	unsigned char vChar;
	int vap_num;
//	DEBUG_PRINT("Enable wlan!\n");
	mib_get_s(MIB_WIFI_MODULE_DISABLED, (void *)&vChar, sizeof(vChar));
	if(vChar)
		return;


	sprintf(cmdBuffer,WLAN_IF,index);
	rtk_wlan_get_wlan_enable(cmdBuffer, &wlan_enabled);
	
	
#ifdef CONFIG_RTL8186_KB
	sprintf(cmdBuffer,VAP_IF,index,vap_num=0);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest_enabled);
#else
	sprintf(cmdBuffer,VAP_IF,index,vap_num=0);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest0_enabled);

	sprintf(cmdBuffer,VAP_IF,index,vap_num=1);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest1_enabled);
	
	sprintf(cmdBuffer,VAP_IF,index,vap_num=2);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest2_enabled);
	
	sprintf(cmdBuffer,VAP_IF,index,vap_num=3);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest3_enabled);
	
	sprintf(cmdBuffer,VXD_IF,index);
	rtk_wlan_get_wlan_enable(cmdBuffer, &repeader_enabled);
#endif

	if (wlan_enabled){
		snprintf(wlan_ifname, sizeof(wlan_ifname), WLAN_IF, index);
#ifdef IS_AX_SUPPORT
		get_ax_flag(wlan_ifname, &is_ax);
		if(is_ax){
			va_niced_cmd(HOSTAPD_CLI, 3 , 1 , "enable", "-i", wlan_ifname);
			if (repeader_enabled)
			{
				snprintf(wlan_ifname, sizeof(wlan_ifname), VXD_IF, index);
				va_cmd(IFCONFIG, 2, 1, wlan_ifname, "up");
			}
			return;
		}
		else
#endif
		{
			va_cmd(IFCONFIG, 2, 1, wlan_ifname, "up");
		}
	}
#ifdef CONFIG_RTL8186_KB
	if (guest_enabled) 
	{
		sprintf(wlan_ifname,VAP_IF,index,vap_num=0);
		sprintf(cmdBuffer,"ifconfig %s up",wlan_ifname);
		system(cmdBuffer);
	}
#else
	if (repeader_enabled) 
	{
		snprintf(wlan_ifname, sizeof(wlan_ifname), VXD_IF, index);
		va_cmd(IFCONFIG, 2, 1, wlan_ifname, "up"); 
	}
	for(i=0; i<MAX_VWLAN_INT_NUM; ++i){
		if(i==0)
			guest_enabled = guest0_enabled;
		else if(i==1)
			guest_enabled = guest1_enabled;
		else if(i==2)
			guest_enabled = guest2_enabled;
		else if(i==3)
			guest_enabled = guest3_enabled;
		if(guest_enabled){
			snprintf(wlan_ifname, sizeof(wlan_ifname), VAP_IF, index, i);
			va_cmd(IFCONFIG, 2, 1, wlan_ifname, "up");
		}
	}
#endif
}

static void disable_wlan(int index)
{
	int wlan_enabled;
	int i;
	char cmdBuffer[128];
	char wlan_ifname[32], ifname_root[32]={0};
#ifdef CONFIG_RTL8186_KB
	int guest_enabled;
#else
	int guest0_enabled;
	int guest1_enabled;
	int guest2_enabled;
	int guest3_enabled;
	int guest_enabled=0, vap_run_cnt=0;
	int repeader_enabled;
#endif
	int vap_num;
	unsigned int is_ax = 0;

	sprintf(cmdBuffer,WLAN_IF,index);
	rtk_wlan_get_wlan_enable(cmdBuffer, &wlan_enabled);

#ifdef CONFIG_RTL8186_KB
	sprintf(cmdBuffer,VAP_IF,index,vap_num=0);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest_enabled);
#else
	sprintf(cmdBuffer,VAP_IF,index,vap_num=0);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest0_enabled);

	sprintf(cmdBuffer,VAP_IF,index,vap_num=1);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest1_enabled);
	
	sprintf(cmdBuffer,VAP_IF,index,vap_num=2);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest2_enabled);
	
	sprintf(cmdBuffer,VAP_IF,index,vap_num=3);
	rtk_wlan_get_wlan_enable(cmdBuffer, &guest3_enabled);
	
	sprintf(cmdBuffer,VXD_IF,index);
	rtk_wlan_get_wlan_enable(cmdBuffer, &repeader_enabled);
#endif

#ifdef CONFIG_RTL8186_KB
	if (guest_enabled) {
		sprintf(wlan_ifname,VAP_IF,index,vap_num=0);
		sprintf(cmdBuffer,"iwpriv %s set_mib keep_rsnie=1",wlan_ifname);
		system(cmdBuffer);

		sprintf(cmdBuffer,"ifconfig %s down",wlan_ifname);
		system(cmdBuffer);
	}
#else
	if (repeader_enabled) {
		snprintf(wlan_ifname, sizeof(wlan_ifname), VXD_IF, index);
		va_cmd(IFCONFIG, 2, 1, wlan_ifname, "down");
	}
#ifdef IS_AX_SUPPORT
	snprintf(ifname_root, sizeof(ifname_root), WLAN_IF, index);
	get_ax_flag(ifname_root, &is_ax);
	if(is_ax){
		/* now, hostapd_cli -i %s disable/enable just suitalble for wifi6 */;
		va_niced_cmd(HOSTAPD_CLI, 3 , 1 , "disable", "-i", ifname_root);
		return;
	}
#endif
	//wait all vap(which enabled) is running state to avoid hostapd fail when startup or reinit
	for(i=0; i<MAX_VWLAN_INT_NUM; ++i){
		if(i==0)
			guest_enabled = guest0_enabled;
		else if(i==1)
			guest_enabled = guest1_enabled;
		else if(i==2)
			guest_enabled = guest2_enabled;
		else if(i==3)
			guest_enabled = guest3_enabled;
		if(guest_enabled){
			snprintf(wlan_ifname, sizeof(wlan_ifname), VAP_IF, index, i);
			/* down vap during hostapd set vap will cause hostapd disbaled. (just for wifi5)
			   because wifi6 is controlled by hostapd_cli -i %s disable/enable.
			*/
			if(rtk_get_interface_flag(wlan_ifname, TIMER_COUNT, IS_RUN) == 1){
				vap_run_cnt++;
			}
		}
	}
	if(vap_run_cnt){
		for(i=0; i<MAX_VWLAN_INT_NUM; ++i){
			if(i==0)
				guest_enabled = guest0_enabled;
			else if(i==1)
				guest_enabled = guest1_enabled;
			else if(i==2)
				guest_enabled = guest2_enabled;
			else if(i==3)
				guest_enabled = guest3_enabled;
			if(guest_enabled){
				snprintf(wlan_ifname, sizeof(wlan_ifname), VAP_IF, index, i);
				va_cmd(IFCONFIG, 2, 1, wlan_ifname, "down");
			}
		}
	}
#endif
	if (wlan_enabled) {
		snprintf(wlan_ifname, sizeof(wlan_ifname), WLAN_IF,index);
		va_cmd(IFCONFIG, 2, 1, wlan_ifname, "down");
	}
}
//andlink start
#if ((defined(CONFIG_ANDLINK_IF5_SUPPORT)||defined(CONFIG_USER_ANDLINK_PLUGIN))&&(defined(TIMER_TASK_SUPPORT)))
enum BSS_ACTION_ENUM {
	BSS_ACTION_NONE,
	BSS_ACTION_DISABLE,
	BSS_ACTION_ENABLE
};

static int get_schedule_tasks(task_info_Tp pTasks, int max)
{
	task_info_Tp pCur = NULL;
	MIB_CE_WLAN_TIMER_TASK_ENTRY_T entry, *pEntry = &entry;
	int total, i=0, j=0;
	
	total = mib_chain_total(MIB_TIMER_TASK_TBL);
	for(i = 0; i < total; i++) {
		pCur = &pTasks[j];
		memset(pEntry, 0x0, sizeof(*pEntry));
	
		mib_chain_get(MIB_TIMER_TASK_TBL, i, (void *)pEntry);

		if(pEntry->enable!=1)
			continue; //not enabled
		
		if(strcmp(pEntry->action, TIMER_TASK_STR_HEALTHMODE)!=0)
			continue; //not schedule task
		
		/*
		 * mibtbl week value is bitwised, e.g, week=7(0111B) = SUN/MON/Tue
		 *   0 = do once
		 *   BIT(0):Sun, BIT(1):Mon, BIT(2):Tue, BIT(3):Wen, BIT(4):Thu, BIT(5):Fri, BIT(6):Sat
		 * 
		 */
		pCur->date = pEntry->week;
		pCur->fTime = pEntry->timeoffset;
		pCur->tTime = pEntry->timeoffset2;
		snprintf(pCur->action, sizeof(pCur->action), "%s", pEntry->action);
		pCur->index = pEntry->idxnum;
		pCur->taskid = atoi(pEntry->taskid);
		pCur->mib_tbl_idx = i;
		
		j++;
		if(j==max)
			break;
	}

	return j;
}

static int get_reboot_tasks(task_info_Tp pTasks, int max)
{
	task_info_Tp pCur = NULL;
	MIB_CE_WLAN_TIMER_TASK_ENTRY_T entry, *pEntry = &entry;
	int total, i=0, j=0;
	
	total = mib_chain_total(MIB_TIMER_TASK_TBL);
	for(i = 0; i < total; i++) {
		pCur = &pTasks[j];
		memset(pEntry, 0x0, sizeof(*pEntry));
	
		mib_chain_get(MIB_TIMER_TASK_TBL, i, (void *)pEntry);

		if(pEntry->enable!=1)
			continue; //not enabled
		
		if(strcmp(pEntry->action, TIMER_TASK_STR_REBOOT)!=0)
			continue; //not reboot task
		
		/*
		 * mibtbl week value is bitwised, e.g, week=7(0111B) = SUN/MON/Tue
		 *   0 = do once
		 *   BIT(0):Sun, BIT(1):Mon, BIT(2):Tue, BIT(3):Wen, BIT(4):Thu, BIT(5):Fri, BIT(6):Sat
		 * 
		 */
		pCur->date = pEntry->week;
		pCur->fTime = pEntry->timeoffset;
		snprintf(pCur->action, sizeof(pCur->action), "%s", pEntry->action);
		pCur->taskid = atoi(pEntry->taskid);
		pCur->mib_tbl_idx = i;
		
		j++;
		if(j==max)
			break;
	}

	return j;
}


static void set_flash_schedule_tbl(task_info_Tp pTask)
{
	MIB_CE_WLAN_TIMER_TASK_ENTRY_T entry, *pEntry = &entry;

	memset(pEntry, 0x0, sizeof(*pEntry));
	snprintf(pEntry->taskid, sizeof(pEntry->taskid), "%d", pTask->taskid);
	pEntry->timeoffset = pTask->fTime;
	pEntry->timeoffset2 = pTask->tTime;
	pEntry->week = pTask->date;
	if(pTask->done==2)
		pEntry->enable = 0;
	else
		pEntry->enable = 1;
	snprintf(pEntry->action, sizeof(pEntry->action), "%s", pTask->action);
	pEntry->idxnum = pTask->index;

	mib_chain_update(MIB_TIMER_TASK_TBL, (void *)pEntry, pTask->mib_tbl_idx);
	mib_update(CURRENT_SETTING, CONFIG_MIB_CHAIN);
	DEBUG_PRINT("[%s:%d] update entry %d, set enable to %d\n", __func__, __LINE__, pTask->mib_tbl_idx, pEntry->enable);
}


static int _chk_mib_enabled_for_onebss(int wlanIdx, int vwlanIdx)
{
	MIB_CE_MBSSIB_T entry;
	int ret = -1;

	if(wlanIdx==0) {
		if(mib_chain_get(MIB_MBSSIB_TBL, vwlanIdx, &entry)) {
			ret = (entry.wlanDisabled)?0:1;
		}
	}else if(wlanIdx==1) {
		if(mib_chain_get(MIB_WLAN1_MBSSIB_TBL, vwlanIdx, &entry)) {
			ret = (entry.wlanDisabled)?0:1;
		}
	}

	return ret;
}

/* 
 * tm.tm_wday: The number of days since Sunday, in the range 0 to 6. 
 * The order is the same as bitwise in ps->date 
 */

static int thisday_set(int dates, int thisday)
{
	return ((1<<(thisday))&(dates)) ? 1 : 0 ;
}

static int lastday_set(int dates, int thisday)
{
	int lastday;

	if(thisday==0)
		lastday = 6;
	else
		lastday = thisday-1;
	
	return ((1<<(lastday))&(dates)) ? 1 : 0 ;
}

static int index_set(int index, int wlanIdx, int vwlanIdx)
{
	int this_index = 0;

	if(index==0) //all
		return 1;

	/* ssid 1~4: 2G (wlanidx==0), ssid 5~8: 5G (wlanidx==1), for CMCC 2G_ON_WLAN0 */
	if(wlanIdx==0) {
		if(vwlanIdx==0)
			this_index = 1; //wlan0
		else if(vwlanIdx==1)
			this_index = 2; //wlan0-vap0
		else if(vwlanIdx==2)
			this_index = 3; //wlan0-vap1
		else if(vwlanIdx==3)
			this_index = 4; //wlan0-vap2
	}else if(wlanIdx==1) {
		if(vwlanIdx==0)
			this_index = 5; //wlan1
		else if(vwlanIdx==1)
			this_index = 6; //wlan1-vap0
		else if(vwlanIdx==2)
			this_index = 7; //wlan1-vap1
		else if(vwlanIdx==3)
			this_index = 8; //wlan1-vap2
	}

	return (index==this_index)?1:0;
}

static int _chk_rule_hit_for_onebss(struct task_info *ks, int ks_nr, int wlanIdx, int vwlanIdx)
{
	int hit=0, hit_date=0, hit_time=0, hit_wlanIdx=0, hit_vwlanIdx=0;
	int i = 0;
	struct task_info *ps;
	time_t tm;
	struct tm tm_time;

	time(&tm);
	memcpy(&tm_time, localtime(&tm), sizeof(tm_time));

	/* tm.tm_wday: The number of days since Sunday, in the range 0 to 6. The same as bitwise in ps->date */
	DEBUG_PRINT("[%s:%d] wlan_idx:%d, vwlan_idx:%d\n", __FUNCTION__,__LINE__, wlanIdx, vwlanIdx);

	//FIXME: across zero-clock scenario wrong!!!
	for(i=0; i<ks_nr; i++)
	{
		ps = &ks[i];

		if(ps->date == 0 && ps->done != 2 ) { //date==0:do once, ignore date, just match time
			hit_date = 1; 
		} else if( thisday_set(ps->date, tm_time.tm_wday) || lastday_set(ps->date, tm_time.tm_wday) ) { //date is bitwise set
			hit_date = 1;
		} else
			continue;

		int start = ps->fTime;
		int end = ps->tTime;
		int current = tm_time.tm_hour*60*60 + tm_time.tm_min*60 + tm_time.tm_sec;

		DEBUG_PRINT("[%s:%d] rule[%d]: date=%d, index:%d, start=%d, end=%d. now: %d\n", __FUNCTION__,__LINE__, i, ps->date, ps->index, start, end, current);

		if (ps->date==0) {
			// do once case
			if(ps->done==0) {
				if( current >= start )
					hit_time = 1;
			}else if(ps->done==1) {
				if( current <= end || current>=start )
					hit_time = 1;
			}
		}else {
			if (end > start) {
				//this-day case
				if ( thisday_set(ps->date, tm_time.tm_wday) && ((current >= start) && (current < end)) )
					hit_time = 1;
			} else {
				//cross-day case, shall check today-nextday.
				if ( thisday_set(ps->date, tm_time.tm_wday) ) {
					// today to tomorrow
					if(current >= start)
						hit_time = 1;
				}else if( lastday_set(ps->date, tm_time.tm_wday) ) {
					// lastday to today
					if(current <= end)
						hit_time = 1;
				}
			}
		}

		if(index_set(ps->index, wlanIdx, vwlanIdx))
			hit_wlanIdx = hit_vwlanIdx = 1;
		
		DEBUG_PRINT("[%s:%d] \thit_date:%d, hit_time=%d, hit_idx:%d\n", __FUNCTION__,__LINE__, hit_date, hit_time, hit_wlanIdx);
		if(hit_date && hit_time && hit_wlanIdx && hit_vwlanIdx) {
			hit = 1;
			
			if( ps->date==0 && ps->done==0 )
				ps->done = 1; //indicating doing
			break;
		}else{
			hit_date = hit_time = hit_wlanIdx = hit_vwlanIdx = 0;

			if( ps->date==0 && ps->done==1 ) {
				ps->done = 2; //indicating done
				set_flash_schedule_tbl(ps);
			}
		}
	}
	DEBUG_PRINT("[%s:%d] end \n", __FUNCTION__,__LINE__);

	return hit;
}

static void _handle_one_bss(int wlanIdx, int vwlanIdx, enum BSS_ACTION_ENUM action)
{
	int is_up = 0;
	int i;
	char ifname[IFNAMSIZ] = {0}, cmd[256] = {0};

	if(vwlanIdx==0)
		snprintf(ifname, sizeof(ifname), WLAN_IF, wlanIdx);
	else if(vwlanIdx==(MAX_WLAN_VAP+1))
		snprintf(ifname, sizeof(ifname), VXD_IF, wlanIdx);
	else
		snprintf(ifname, sizeof(ifname), VAP_IF, wlanIdx, vwlanIdx-1);
		
	is_up = is_interface_up(ifname);
	if( (action==BSS_ACTION_DISABLE && !is_up) || (action==BSS_ACTION_ENABLE && is_up))
		return;
	else{
		if(vwlanIdx==0){
			//root
			if(action==BSS_ACTION_DISABLE)
			{
				snprintf(cmd, sizeof(cmd), "%s -i %s disable", HOSTAPD_CLI, ifname);
				printf("[%s:%d] %s\n", __func__, __LINE__, cmd);
				RUN_SYS_CMD(cmd);
				//guarantee hostapd_cli finish
				sleep(WLSCH_TIMER_COUNT);
			}else{
				snprintf(cmd, sizeof(cmd), "%s -i %s enable", HOSTAPD_CLI, ifname);
				printf("[%s:%d] %s\n", __func__, __LINE__, cmd);
				RUN_SYS_CMD(cmd);
				//guarantee hostapd_cli finish
				sleep(WLSCH_TIMER_COUNT);
			}
		}else{
			//VAP, VXD
			if(action==BSS_ACTION_DISABLE)
			{
				snprintf(cmd, sizeof(cmd), "ifconfig %s down", ifname);
				printf("[%s:%d] %s\n", __func__, __LINE__, cmd);
				RUN_SYS_CMD(cmd);
			}else{
				snprintf(cmd, sizeof(cmd), "ifconfig %s up", ifname);
				printf("[%s:%d] %s\n", __func__, __LINE__, cmd);
				RUN_SYS_CMD(cmd);
			}
		}
	}
}

static void check_sch_task_rules(struct task_info *ks, int ks_nr, int wlanIndex)
{
	int i;
	int cur_wlanIdx, cur_vwlanIdx;

	//check root interface
	cur_wlanIdx = wlanIndex;
	cur_vwlanIdx = 0;
	if(_chk_mib_enabled_for_onebss(cur_wlanIdx, cur_vwlanIdx)==0 || _chk_rule_hit_for_onebss(ks, ks_nr, cur_wlanIdx, cur_vwlanIdx)==1) {
		//disable root interface, as well as its VAPs and VXD
		for(i=0; i<MAX_MBSSID_NUM; i++) {
			cur_wlanIdx = wlanIndex;
			cur_vwlanIdx = i;
			_handle_one_bss(cur_wlanIdx, cur_vwlanIdx, BSS_ACTION_DISABLE);
		}
	}else{
		//enable root interface
		cur_wlanIdx = wlanIndex;
		cur_vwlanIdx = 0;
		_handle_one_bss(cur_wlanIdx, cur_vwlanIdx, BSS_ACTION_ENABLE);

		//check all its VAPs and VXD
		//a. check MIB
		//b. check hit
		for(i=1; i<MAX_MBSSID_NUM; i++) {
			cur_wlanIdx = wlanIndex;
			cur_vwlanIdx = i;
			if(_chk_mib_enabled_for_onebss(cur_wlanIdx, cur_vwlanIdx)==0 || _chk_rule_hit_for_onebss(ks, ks_nr, cur_wlanIdx, cur_vwlanIdx)==1) {
				//disable this BSS
				_handle_one_bss(cur_wlanIdx, cur_vwlanIdx, BSS_ACTION_DISABLE);
			}else{
				//enable this BSS
				_handle_one_bss(cur_wlanIdx, cur_vwlanIdx, BSS_ACTION_ENABLE);
			}
		}
	}
}

static void check_reboot_task_rules(struct task_info *reboot_rules, int rb_nr)
{
	int i = 0, hit_date = 0, hit_time = 0;
	struct task_info *pRule = NULL;
	time_t tm;
	struct tm tm_time;

	time(&tm);
	memcpy(&tm_time, localtime(&tm), sizeof(tm_time));

	DEBUG_PRINT("[%s:%d] now: tm_wday=%d, tm_hour=%d, tm_min=%d, tm_sec=%d\n", __FUNCTION__,__LINE__, tm_time.tm_wday, tm_time.tm_hour, tm_time.tm_min, tm_time.tm_sec);

	for(i=0; i<rb_nr; i++)
	{
		int start, current;
		
		pRule = &reboot_rules[i];
		hit_time = 0;
		hit_date = 0;
		
		start = pRule->fTime;
		current = tm_time.tm_hour*60*60 + tm_time.tm_min*60 + tm_time.tm_sec;
		DEBUG_PRINT("[%s:%d] rule[%d]: date=%d, start=%d. now: %d\n", __FUNCTION__,__LINE__, i, pRule->date, start, current);
		
		if( pRule->date==0 ) {
			hit_date = 1; // date==0:do once, ignore date, just match time
		} else if( thisday_set(pRule->date, tm_time.tm_wday) ) {
			hit_date = 1;
		} else
			continue;

		//we assume reboot will be done after 30s later
		if (current >= start && current <= (start+30) ) {
			hit_time = 1;
		}
		
		DEBUG_PRINT("[%s:%d] \thit_date:%d, hit_time=%d\n", __FUNCTION__,__LINE__, hit_date, hit_time);
		if(hit_date && hit_time) {
			if(pRule->date==0) {
				pRule->done = 2;
				set_flash_schedule_tbl(pRule);
			}
			break;
		}							
	}

	if(hit_date && hit_time) {
		//hit, do action
		printf("[%s:%d] reboot system due to scheduled task, rule_idx:%u, date:%u, fTime:%u\n", __func__, __LINE__, pRule->mib_tbl_idx, pRule->date, pRule->fTime);
		fflush(stdout);

		cmd_reboot();
	}
	
	DEBUG_PRINT("[%s:%d] end\n",__FUNCTION__,__LINE__);
}

#endif
//andlink end

void dunpWlanScheduleMode()
{
	int index;
	unsigned int mode;
	
	mib_save_wlanIdx();
	for(index=0;index<NUM_WLAN_INTERFACE;index++)
	{
		wlan_idx=index;
		mib_get_s(MIB_WLAN_SCHEDULE_MODE,&mode,sizeof(mode));
		SCHEDULE_MODE[index]=mode;
	}
	mib_recov_wlanIdx();
}

void chk_wlanSch_ksRule(struct ps_info *ks, int index)
{
	int i=0;
	int start=0,end=0,current=0;
	time_t tm;
	struct tm tm_time;
	struct ps_info *ps;
	int hit_date = 0;
	int hit_time = 0;
	int action = 0;
	int pre_hit_time=0;
	unsigned int wlanScheduleMode=0;
	time(&tm);
	memcpy(&tm_time, localtime(&tm), sizeof(tm_time));
	DEBUG_PRINT(" tm_wday=%d, tm_hour=%d, tm_min=%d\n", tm_time.tm_wday, tm_time.tm_hour, tm_time.tm_min);	

	wlanScheduleMode=SCHEDULE_MODE[index];

	for(i=0 ; i<MAX_WLAN_SCHEDULE_NUM ; i++)
	{
		if(ks[i].date > 7) // this item is null
		{
			continue;
		}
		else
		{	
			//hit_time = 0;
			//hit_date = 0;
			ps = &ks[i];
			if(ps->date == 7) // 7:everyday
			{
				hit_date = 1;
			}
			else if(ps->date == tm_time.tm_wday)
			{
				hit_date = 1;
			}
			else
				continue;
			
			//DEBUG_PRINT("\r\n ps.date = [%u], ps.fTime = [%u], ps.tTime = [%u]__[%s-%u]\r\n",ps->date,ps->fTime,ps->tTime,__FILE__,__LINE__);

			start = ps->fTime;
			current = tm_time.tm_hour * 60 + tm_time.tm_min;
			if(wlanScheduleMode==ELINK_TIMER_MODE){
			DEBUG_PRINT("start=%d, current=%d, action=%d\n", start, current, action);
	
			if (current >= start){
				if(pre_hit_time){
					if(start > pre_hit_time){
						pre_hit_time = start;
						action = ps->action;
					}
				}else{						
					pre_hit_time = start;
					action = ps->action;
				}
				hit_time = 1;
			}else{
				if(pre_hit_time == 0){
					hit_time = 0;
				}
			}
			DEBUG_PRINT("(%s)%d pre_hit_time=%d,hit_time=%d,action=%d\n",__FUNCTION__,__LINE__,pre_hit_time,hit_time,action);		
		}								
			else if(wlanScheduleMode==DEFAULT_TIMER_MODE){
				hit_time=0;
				end = ps->tTime;
				if (end >= start) {
						if ((current >= start) && (current < end))
							hit_time = 1;
				}
				else {
					if ((current >= start) || (current < end))
						hit_time = 1;
				}	
				DEBUG_PRINT("start=%d, end=%d, current=%d hit_time=%d\n", start, end, current,hit_time);
				if(hit_date && hit_time)
					break;
			}
		}								
	}
	if(wlanScheduleMode==ELINK_TIMER_MODE)	{
		DEBUG_PRINT("(%s)%d MODE1 hit_date=%d, hit_time=%d,mode1_action=%d\n", __FUNCTION__,__LINE__,hit_date, hit_time,action);											
		if (hit_date && hit_time) {
			if(action){
				if (!is_wlan_exist(index))
					enable_wlan(index);
			}else{
				if (is_wlan_exist(index))
					disable_wlan(index);
			}
		}
	}
	else if(wlanScheduleMode==DEFAULT_TIMER_MODE){	
		DEBUG_PRINT("pre_enable_state=%d, hit_date=%d, hit_time=%d\n", pre_enable_state_new[index], hit_date, hit_time);											
		if (pre_enable_state_new[index] < 0) { // first time
			if (hit_date && hit_time) {
				if (is_wlan_exist(index))
					disable_wlan(index);
				pre_enable_state_new[index] = 1;
			}
			else {
				if (!is_wlan_exist(index))
					enable_wlan(index);
				pre_enable_state_new[index] = 0;
			}
		}
		else {
			if (!pre_enable_state_new[index] && hit_date && hit_time) {
				if (is_wlan_exist(index))
					disable_wlan(index);
				pre_enable_state_new[index] = 1;
			}
			else if (pre_enable_state_new[index] && (!hit_date || !hit_time)) {
				if (!is_wlan_exist(index))
					enable_wlan(index);
				pre_enable_state_new[index] = 0;
			}
		}
		DEBUG_PRINT("%s %d\n",__FUNCTION__,__LINE__);
		}
}
/*************************reinit func wlan*********************************/
void start_wlan_by_schedule(int index)
{
	int intValue=0,  i=0, bak_idx=0, bak_vidx=0;
	char tmp1[64]={0};
	char line_buffer[100]={0};
	char ifname[16]={0};
	MIB_CE_SCHEDULE_T wlan_sched;
	int newfile=1;
	int schedule_action = 0;
	unsigned int enable=0,entryNum=0;
	
	mib_save_wlanIdx();
	
	wlan_idx=index;
	static int vwlan_idx=0;
	
	memset(&wlan_sched,0x0,sizeof(MIB_CE_SCHEDULE_T));
	sprintf(ifname,WLAN_IF,index);
	rtk_wlan_get_wlan_enable(ifname, &intValue);
	
	sprintf(tmp1,WLAN_SCHEDULE_FILE"%d",index);
	unlink(tmp1);

	if(intValue==1){
		mib_get_s(MIB_WLAN_SCHEDULE_ENABLED, (void *)&enable,sizeof(enable));
		mib_get_s(MIB_WLAN_SCHEDULE_TBL_NUM, (void *)&entryNum,sizeof(entryNum));
		
		if(enable==1 && entryNum > 0){
			
			wlan_schl=1;
			for (i=0; i<entryNum; i++) {
				
				if(!mib_chain_get(MIB_WLAN_SCHEDULE_TBL, i,(void *)&wlan_sched))
					DEBUG_PRINT("[%s %d]get mib tbl error!\n",__FUNCTION__,__LINE__);
				if(((wlan_sched.eco & ECO_MODE_MASK)==0x10) && (wlan_sched.eco&0x1 == 1)) //&& (wlan_sched.tTime == 0)
				{	
					//wlanScheduleMode=1;
					if((wlan_sched.eco & ECO_ACTION_MASK)==0x20)
						schedule_action = 1;
					else
						schedule_action = 0;
					sprintf(line_buffer,"%d,%d,%d,%d\n",i,wlan_sched.day,wlan_sched.fTime, schedule_action);
					sprintf(tmp1,WLAN_SCHEDULE_FILE"%d",index);
					write_line_to_file(tmp1, (newfile==1?1:2), line_buffer);
					newfile = 2;	
				}
				else if(((wlan_sched.eco & ECO_MODE_MASK)==0) && (wlan_sched.eco & 0x1 == 1) && !(wlan_sched.tTime == 0))
				{
					//wlanScheduleMode=0;
					sprintf(line_buffer,"%d,%d,%d,%d\n",i,wlan_sched.day,wlan_sched.fTime, wlan_sched.tTime);
					sprintf(tmp1,WLAN_SCHEDULE_FILE"%d",index);
					write_line_to_file(tmp1, (newfile==1?1:2), line_buffer);
					newfile = 2;	
				}		
			}
		}
	}
	mib_recov_wlanIdx();
}
void setup_wlan_schedule()
{
	int index;
	for(index=0; index<NUM_WLAN_INTERFACE; index++)
		start_wlan_by_schedule(index);
}

/**************************************************************************/
int main(int argc, char *argv[])
{
	FILE *fp;
	int i=0,j=0;
	char line[200];
	unsigned char *filename="/var/wlsch.conf";
	unsigned char tmpfilename[20];
	unsigned int wlanScheduleMode=0;
	
	struct ps_info ks[NUM_WLAN_INTERFACE][MAX_WLAN_SCHEDULE_NUM];
	static int  wlan_schk=0;
	
#if defined(TIMER_TASK_SUPPORT) 
	task_info_T sch_tasks[MAX_TIMER_TASK_NUM];
	task_info_T reboot_tasks[MAX_TIMER_TASK_NUM];
	int task_sch_nr = 0, task_reboot_nr = 0;
	char c = -1; 
    static struct option arg_options[] = { 
        {"verbose", no_argument,  0, 'v'},
        {0, 0, 0, 0}
    };
	
	if(argc>=2)
	{
		while(1){
			int option_index = 0;
			c = getopt_long(argc, argv, "v", arg_options, &option_index);
		
			if(c==-1) break;
			switch (c) {
			case 'v':
				enable_dbg=1;
				printf("[%s] enable_dbg!\n", __FILE__);
				break;
			}
		}
	}
	
	signal(SIGUSR1, handle_sigusr1);
	signal(SIGTERM, handle_sigterm);
	log_pid();
#endif

#if ((defined(CONFIG_ANDLINK_IF5_SUPPORT)||defined(CONFIG_USER_ANDLINK_PLUGIN))&&(defined(TIMER_TASK_SUPPORT)))
reload_task:
	memset(sch_tasks, 0, sizeof(sch_tasks));
	memset(reboot_tasks, 0, sizeof(reboot_tasks));
	task_sch_nr = get_schedule_tasks(sch_tasks, MAX_TIMER_TASK_NUM);
	task_reboot_nr = get_reboot_tasks(reboot_tasks, MAX_TIMER_TASK_NUM);

	DEBUG_PRINT("[%s:%d] schedule_task_nr:%d, reboot_task_nr:%d\n", __func__, __LINE__, task_sch_nr, task_reboot_nr);
	while(1)
	{
		if(task_sch_nr) {
			for(i=0; i<NUM_WLAN_INTERFACE; i++)
				check_sch_task_rules(sch_tasks, task_sch_nr, i);
		}

		if(task_reboot_nr) {
			check_reboot_task_rules(reboot_tasks, task_reboot_nr);
		}

		if(sigusr1_set){
			sigusr1_set = 0;
			goto reload_task;
		}
		
		sleep(SLEEP_TIME);
	}
#else
	dunpWlanScheduleMode();//get Mode
	
	setup_wlan_schedule();//check wlan schedule tbl ,write to file

	memset(ks, 0xff, sizeof(ps_info_T)*MAX_WLAN_SCHEDULE_NUM*NUM_WLAN_INTERFACE);
			
	for(j=0;j<NUM_WLAN_INTERFACE;j++)
	{	
		wlanScheduleMode=SCHEDULE_MODE[j];
		
		sprintf(tmpfilename,"%s%d",filename,j);
		DEBUG_PRINT("filename (%s)\n",tmpfilename);
		fp = fopen(tmpfilename, "r");
		if (fp == NULL)
		{
			DEBUG_PRINT("open wlan schedule file failed!\n");
		}
		else
		{
			while(fgets(line, 200, fp))
			{
				int idx;
				char *str;
				if(strlen(line) != 0)
				{
					char *lineptr = line;
					//strcat(line,",");
					
					str = strsep(&lineptr,",");
													
					idx = atoi(str);

					//idx--;
					if(idx >= MAX_WLAN_SCHEDULE_NUM || idx < 0) {
						DEBUG_PRINT("[%s %d] The idx is over range.\n", __FUNCTION__, __LINE__);
						break;
					}
					
					ks[j][idx].date = atoi(strsep(&lineptr,","));
					ks[j][idx].fTime = atoi(strsep(&lineptr,","));
					if(wlanScheduleMode==ELINK_TIMER_MODE)
					ks[j][idx].action  = atoi(strsep(&lineptr,","));
					else if(wlanScheduleMode==DEFAULT_TIMER_MODE)
						ks[j][idx].tTime  = atoi(strsep(&lineptr,","));
					
					DEBUG_PRINT("[%s %d] ks[%d][%d].date:%d  ks[%d][%d].fTime:%d  ks[%d][%d].action:%d \n",__FUNCTION__,__LINE__,j,idx,ks[j][idx].date,j,idx,ks[j][idx].fTime,j,idx,ks[j][idx].action);

					wlan_schk = 1;
					wlan_schkmulti[j]=1;
					idx++;
				}
			}
			if(fp)
				fclose(fp);
		}
	}

	while(1)
	{		
		if((wlan_schk == 1)&&(wlan_schl==1))
		{
			for(i=0;i<NUM_WLAN_INTERFACE;i++)
			{
				if(wlan_schkmulti[i])
					chk_wlanSch_ksRule(ks[i],i);
			}	
		}else
			break;
						
		sleep(SLEEP_TIME);
	}
#endif

	return 0;
}
	

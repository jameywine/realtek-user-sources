#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/if.h>
#include <linux/if_ether.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/sysinfo.h>
#include <sys/ioctl.h>
#include <sys/file.h>
#include <rtk/sysconfig.h>
#include <rtk/utility.h>
#include <rtk/subr_net.h>
#ifdef WLAN_SUPPORT
#include <rtk/subr_wlan.h>
#endif
#if defined(CONFIG_LUNA) && defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
#include <rtk/fc_api.h>
#endif
#include <rtk/rtk_timer.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <pthread.h>

#include "platform_rg.h"
#include <linux/autoconf.h>
#ifdef CONFIG_TR142_MODULE
#include "omci_api.h"
#include "omci_dm_sd.h"
#include "omci_task.h"
//#include "omci_msgq.h"
#endif
#ifdef CONFIG_LIB_LIBRTK_LED
#include "librtk_led/librtk_led.h"
#endif
#include <sys/types.h>
#include <sys/wait.h>

#ifdef SUPPORT_FON_GRE
#include <linux/netfilter.h>
#include <linux/netfilter/nfnetlink.h>
#include <linux/netfilter/nfnetlink_queue.h>
#include <linux/ip.h>
#include <netinet/udp.h>
#include <sys/wait.h>
#endif
#include "usock_cmd.h"
#if defined(CONFIG_RTK_WLAN_EVENT_INDICATE) && defined(CONFIG_RTK_GENERIC_NETLINK_API)
#include <rtk/linux/rtl_genl.h>
#ifndef SOL_NETLINK /* kernel <uapi/linux/socket.h>*/
#define SOL_NETLINK 270
#endif
#endif	/* CONFIG_RTK_WLAN_EVENT_INDICATE */

#include <wordexp.h>

#ifdef CONFIG_DEV_xDSL
#include <rtk/adsl_drv.h>
#endif

#ifndef STA_ERR
#define STA_NONE	0x0
#define STA_NOTAG	0x00000001
#define STA_INFO	0x00000002
#define STA_SCRIPT	0x00000004
#define STA_WARNING	0x00000008
#define STA_ERR		0x00000010
#endif

#define VAR_ROAMING_INFO_FILE	"/var/roaming_info_%s"

#ifdef ARP_LOOP_DETECTION
#define MAP_CHECKER_PID_FILE "/var/run/map_checker.pid"
#endif

#ifdef HANDLE_DEVICE_EVENT
#include <linux/input.h>

#define BITS_PER_LONG (sizeof(long) * 8)
#define NBITS(x) ((((x)-1)/BITS_PER_LONG)+1)
#define OFF(x)  ((x)%BITS_PER_LONG)
#define BIT(x)  (1UL<<OFF(x))
#define LONG(x) ((x)/BITS_PER_LONG)
#define test_bit(bit, array)	((array[LONG(bit)] >> OFF(bit)) & 1)

char *events[EV_MAX + 1] = {
	[0 ... EV_MAX] = NULL,
	[EV_SYN] = "Sync",			[EV_KEY] = "Key",
	[EV_REL] = "Relative",			[EV_ABS] = "Absolute",
	[EV_MSC] = "Misc",			[EV_LED] = "LED",
	[EV_SND] = "Sound",			[EV_REP] = "Repeat",
	[EV_FF] = "ForceFeedback",		[EV_PWR] = "Power",
	[EV_FF_STATUS] = "ForceFeedbackStatus",
};
const char* button_label[]={"", "Reset Button", "WIFI Button", "WPS Button", "LED Button"};
enum {
	RESET_BUTTON=1,
	WIFI_ONOFF=2,
	WPS_BUTTON=3,
	LED_BUTTON=4,
	MAX_BUTTON
};

static int timelatest[MAX_BUTTON]; /* Latest time */
#endif
int btn_test = 0;
int led_test = 0;

extern char *if_indextoname(unsigned int ifindex, char *ifname); // solve warning
#ifdef CONFIG_IPV6_SIT_6RD
void make6RD_prefix(MIB_CE_ATM_VC_Tp pEntry, unsigned char *ip6buf, int ip6buf_size); //solve warning
#endif
#ifdef CONFIG_TR142_MODULE
//avoid Weeror for include omci_task.h
inline GOS_ERROR_CODE omci_util_swap ( UINT16* varA, UINT16* varB ){
	return 0;
}
#endif

#if defined(CONFIG_00R0) && defined(USER_WEB_WIZARD)
#include "rtk/gpon.h"
int pon_isConnect = -1;
int wizard_flag_rule_setup = 0;
#endif

#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
int wlan_event_sock=0;
#define MAX_PAYLOAD 2048
#define WIFI_PEER_CONNECT_SUCCESS			11
#define WIFI_PEER_CONNECT_FAIL				12
#define WIFI_PEER_DISCONNECT				13

#define NETLINK_RTK_EVENTD 29
#define NETLINK_USER 31
#define Rtk_Event_Netlink_Group  (1<<0)
#define Rtk_Smart_Roaming_Netlink_Group  (1<<1)
#define WIFI_EVENT_WITH_INFO 20
#define WLAN_INFO_LEN 2048
#define ROAM_NUM_RECORD 64
#define MAX_STA_ROAMING_INFO_TIME 10

typedef enum{
	DOT11_EVENT_ROAMING_STA_RSSI_ALARM = 143,
	DOT11_EVENT_ROAMING_STA_INFO_REPORT = 144,
	DOT11_EVENT_ROAMING_BSS_TRANSMIT_RESP = 145,
	EVENT_PROBE_RX_VSIE = 146,
	DOT11_EVENT_GENERAL_GET_EVENT = 147,
	DOT11_EVENT_CHANNEL_CHANGE = 148,
	EVENT_ROAMING_INFO_RPT = 149,
	EVENT_UNASSOC_STA_RPT = 150,
	DOT11_EVENT_UNKNOWN = 300
} DOT11_EVENT;

typedef struct __rtkEventHdr
{
	int eventID;
	char name[16];
	unsigned char data[0];
}rtkEventHdr;

struct wlan_with_info_event{
	unsigned char mac[6];
	unsigned char info[WLAN_INFO_LEN+IFNAMSIZ];
};

struct wlan_with_reason_event{
	unsigned char mac[6];
	char reason;
	char if_name[IFNAMSIZ];
};

typedef struct _PROBE_VSIE_RECORD {
	unsigned char EventId;
    unsigned char       IsMoreEvent;
	unsigned char hwaddr[MACADDRLEN];
	unsigned char data_len;
	unsigned char ie_data[255];
} PROBE_VSIE_RECORD;

typedef		struct _DOT11_ROAMING_REPORT {
	unsigned char 		EventId;
	unsigned char 		IsMoreEvent;
	unsigned char		hwaddr[MACADDRLEN];
	unsigned long		link_time;
	unsigned char		rssi;
	unsigned char		channel;
	unsigned char		BSS_transmit_support;
	unsigned char		beacon_report_support;

} DOT11_ROAMING_REPORT;

typedef		struct _DOT11_ROAMING_BSS_TRANSMIT_RESP {
	unsigned char 		EventId;
	unsigned char 		IsMoreEvent;
	unsigned char		hwaddr[MACADDRLEN];
	unsigned char		resultCode;
} DOT11_ROAMING_BSS_TRANSMIT_RESP;

//======the same as wlan driver (start)=========
typedef struct _ONE_STA {
	unsigned char addr[MACADDRLEN];
	unsigned char rssi;
	unsigned char low_qos;
	unsigned char channel;
	unsigned char bw;
	unsigned int  retry_ratio;
	unsigned int  fail_ratio;
	unsigned int  tx_pkts;
	unsigned char wlanid;	//0:wlan0, 1:wlan1, 2:wlan2
	unsigned char used;
}ONE_STA;

#define MACID_NUM_SW_LIMIT 64  //the same as drv_conf.h
typedef struct _ROAMING_INFO_RPT {
	unsigned char eventID;
	unsigned int  sta_num;
	ONE_STA  sta_info[MACID_NUM_SW_LIMIT];
}ROAMING_INFO_RPT;

#define NUM_MONITOR					64
typedef struct monitor_sta_entry {
	unsigned char 	valid;
	unsigned char 	isAP;
	unsigned char	mac[ETH_ALEN];
	unsigned char	rssi;   //percentage
	unsigned long 	sec;    //relative time(time interval after last seen)
	unsigned char	wlanid; //0:wlan0, 1:wlan1, 2:wlan2
}MONITOR_STA_ENTRY;

typedef struct _monitor_sta
{
	unsigned char eventID;
	unsigned int  sta_entry_num;
	MONITOR_STA_ENTRY monitor_sta_ent[NUM_MONITOR];
}MONITOR_STA;
//======the same as wlan driver (end)=========
#endif

/*
 * priorities (these are ordered)
LOG_EMERG	0	system is unusable
LOG_ALERT	1	action must be taken immediately
LOG_CRIT	2	critical conditions
LOG_ERR		3	error conditions
LOG_WARNING	4	warning conditions
LOG_NOTICE	5	normal but significant condition
LOG_INFO	6	informational
LOG_DEBUG	7	debug-level messages
 */

int Log2Stderr = LOG_WARNING;
//#define DBG(...) ((void)0)
#define DBG(level, fmt, ...) if (Log2Stderr>level) fprintf(stderr, "<%s:%d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#ifdef HANDLE_DEVICE_EVENT
#define DEVICE_EVENT_DBG(level, fmt, ...) if (Log2Stderr>level) fprintf(stderr, fmt, ##__VA_ARGS__)
#endif
int vpn_count=0;
static unsigned int bridge_internet=0;
static unsigned int route_internet_v4=0;
static unsigned int route_internet_v6=0;
static unsigned int pppoe_internet_v4_ok = 0;
static unsigned int pppoe_internet_v6_ok = 0;
extern const char DNS_RESOLV[];
extern const char DNS6_RESOLV[];
#if defined(CONFIG_USER_VXLAN)
extern int addVxLAN_for_interface();
extern int addVxLAN_for_dhcp();
extern int delVxLAN_for_interface();
#endif
#ifdef CONFIG_NET_IPGRE
static unsigned char setQosFlag[MAX_GRE_NUM] = {1, 1};
#endif

#define UNSOCK_CALLBACK_OK   "Do callback function successfully!"
#define UNSOCK_CALLBACK_FAIL "Do callback function failed!"

#ifdef SUPPORT_FON_GRE
#define MODELSTR 			"AIRTEL"
int nfq = 0;
#define NF_QUEUE_NUMBER 0

typedef struct TCPHeader {
	__be16	source;
	__be16	dest;
	__be32	seq;
	__be32	ack_seq;
	__be16  len_flag;
	__be16	window;
	__sum16 check;
	__be16	urg_ptr;
} TcpHdr_T;

typedef struct UDPHeader {
	__be16	source;
	__be16	dest;
	__be16	len;
	__sum16	check;
} UdpHdr_T;

struct dhcpMessage {
	unsigned char op;
	unsigned char htype;
	unsigned char hlen;
	unsigned char hops;
	unsigned int  xid;
	unsigned short secs;
	unsigned short flags;
	unsigned int  ciaddr;
	unsigned int  yiaddr;
	unsigned int  siaddr;
	unsigned int  giaddr;
	unsigned char chaddr[16];
	unsigned char sname[64];
	unsigned char file[128];
	unsigned int  cookie;
	unsigned char options[308]; /* 312 - cookie */ 
};

struct dhcpOpt {
	unsigned char  code;
	unsigned char  length;
	unsigned char  datap[0];
} __PACK__;

enum{
	NF_QUEUE_DEL=0,
	NF_QUEUE_ADD,
	NF_QUEUE_VERDICT
};
#endif

void unlink_interface_uptime(char *ifname);
void update_interface_uptime(char *ifname);

int getATM_VC_ENTRY_byName(char *pIfname, MIB_CE_ATM_VC_T *pEntry, int *entry_index);
int getATM_VC_ENTRY_byPHYName(char *pIfname, MIB_CE_ATM_VC_T *pEntry, int *entry_index);

struct link_status_entry{
	char ifname[IFNAMSIZ];
	struct ifinfomsg ifi;
	struct link_status_entry *next;
};

struct link_status_entry *link_head=NULL;

void deleteLinkEntry(struct link_status_entry **head, const char *ifname){
	struct link_status_entry *curr=NULL, *parent=NULL;
	unsigned char len=0;

	if(!ifname){
		fprintf(stderr, "[%s] null parameters\n", __FUNCTION__);
		return;
	}

	/* search entry */
	curr = *head;
	while(curr){
		len = (strlen(curr->ifname)>strlen(ifname))?strlen(curr->ifname):strlen(ifname);
		if(!strncmp(curr->ifname, ifname, len)){
			if(parent){
				parent->next = curr->next;
				free(curr);
			}else{
				/* first entry */
				*head = curr->next;
				free(curr);
			}

			DBG(LOG_DEBUG, "free %s\n", ifname);
			break;
		}

		parent = curr;
		curr = curr->next;
	}

	return;
}

struct link_status_entry *updateLinkEntry(struct link_status_entry **head, const char *ifname, struct ifinfomsg *ifi){
	struct link_status_entry *curr=NULL;
	unsigned int currFlags=0;
	unsigned char len=0;

	if(!ifname | !ifi){
		fprintf(stderr, "[%s] null parameters\n", __FUNCTION__);
		return NULL;
	}

	/* netlink event should not realtime status, it has timing delay,
	 * So, update flags to reduce some unnecessary processing */
	if (getInFlags( ifname, &currFlags) == 0){
		fprintf(stderr, "[%s] get %s current interface flags fail\n", __FUNCTION__, ifname);
		return NULL;
	}

	if(currFlags != ifi->ifi_flags){
		DBG(LOG_INFO, "[%s] update flags from 0x%x to 0x%x\n", __FUNCTION__, ifi->ifi_flags, currFlags);
		ifi->ifi_flags = currFlags;
	}

	/* search entry */
	curr = *head;
	while(curr){
		len = (strlen(curr->ifname)>strlen(ifname))?strlen(curr->ifname):strlen(ifname);
		if(!strncmp(curr->ifname, ifname, len)){
			/* Extry exist, copy and update change mask */
			ifi->ifi_change = curr->ifi.ifi_flags ^ ifi->ifi_flags;
			memcpy(&curr->ifi, ifi, sizeof(curr->ifi));
#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
			if(is_ifname_belong_interface_group(curr->ifname) ==0){
				DBG(LOG_INFO, "Restart the bridge group dhcpd server (%s up)\n", curr->ifname);
				va_cmd("/bin/sysconf", 3, 0, "send_unix_sock_message", SYSTEMD_USOCK_SERVER, "do_restart_interface_group_dhcpd");
			}
#endif
			return curr;
		}

		curr = curr->next;
	}

	/* entry not exist, new it */
	curr = (struct link_status_entry *)calloc(1, sizeof(struct link_status_entry));
	if(!curr){
		fprintf(stderr, "[%s] allocate memory fail\n", __FUNCTION__);
		return NULL;
	}

	strlcpy(curr->ifname, ifname, sizeof(curr->ifname));
	// exclusive or with 0x0 to get what flag it set
	ifi->ifi_change = ifi->ifi_flags ^ 0x0;
	memcpy(&curr->ifi, ifi, sizeof(curr->ifi));
	curr->next = NULL;

	if(!*head){
		*head = curr;
	}else{
		curr->next = *head;
		*head = curr;
	}

	return curr;
}

#ifndef CONFIG_USER_PPPD
int if_start_pppx(char *ifname)
{
	FILE* fp;
	int found = 0;
	char Iface[IFNAMSIZ] ={0};

	if(ifname == NULL) {
		return 0;
	}

	fp=fopen(PPP_CONF,"r");
	if(fp)
	{
		char *tmp,linestr[128];
		int pppidx=0;
		while(fgets(linestr,sizeof(linestr),fp))
		{
			if (sscanf(linestr, "%s", Iface) != 1) {
				found = 0;
				break;
			}

			if (!strncmp(ifname, Iface, (strlen(ifname) > strlen(Iface)) ? strlen(ifname): strlen(Iface)))
			{
				found = 1;
				break;
			}
		}
		fclose(fp);
	}
	return found;
}
#endif

int check_and_start_PPP_byPHYName(char *ifname, unsigned int ifi_flags)
{
	int entry_index = 0;
	int ret = 0;
	MIB_CE_ATM_VC_T vc_entry = {0};
#ifdef CONFIG_USER_PPPD
	char pid_str[64], pid_back_str[64];
	pid_t pid, pid_back;
#endif
#ifndef CONFIG_USER_PPPD
	char ifname_ppp[IFNAMSIZ];
#endif

	if(ifname == NULL) {
		return -1;
	}

	if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
	{
		ret = getATM_VC_ENTRY_byPHYName(ifname, &vc_entry, &entry_index);
		if (ret == 0 && vc_entry.enable) {
			if (vc_entry.cmode == CHANNEL_MODE_PPPOE) {
#ifdef CONFIG_USER_PPPD
				DBG(LOG_ERR, "Will start PPPoE by PPPD !\n");
				snprintf(pid_str, sizeof(pid_str), "%s/ppp%u.pid", PPPD_CONFIG_FOLDER, PPP_INDEX(vc_entry.ifIndex));
				snprintf(pid_back_str, sizeof(pid_back_str), "%s/ppp%u.pid_back", PPPD_CONFIG_FOLDER, PPP_INDEX(vc_entry.ifIndex));
				pid = read_pid(pid_str);
				pid_back = read_pid(pid_back_str);
				if (pid <= 0 && pid_back<=0) {
					DBG(LOG_ERR, "start PPPoE for ppp%u !\n", PPP_INDEX(vc_entry.ifIndex));
					if (startPPP(ifname, &vc_entry, 0, CHANNEL_MODE_PPPOE) == -1)
					{
						DBG(LOG_ERR, "start PPPoE for %s failed !\n", pid_str);
					}
				}
#endif
#ifdef CONFIG_USER_SPPPD
				DBG(LOG_ERR, "Will start PPPoE by SPPPD !\n");
				ifGetName(vc_entry.ifIndex, ifname_ppp, sizeof(ifname_ppp));
				if (!if_start_pppx(ifname_ppp)) {
					DBG(LOG_ERR, "start PPPoE for %s!\n", ifname_ppp);
					if (startPPP(ifname, &vc_entry, 0, CHANNEL_MODE_PPPOE) == -1)
						DBG(LOG_ERR, "start PPPoE for %s failed !\n", ifname_ppp);
				}
#endif
#ifdef CONFIG_IPV6
				if (startPPP_for_V6(&vc_entry) == -1)
					DBG(LOG_DEBUG, "start PPPoE for IPv6 failed !\n");
#endif
			}
		}
	}
#ifdef CONFIG_USER_PPPD
	else if(!(ifi_flags & IFF_RUNNING)){
		ret = getATM_VC_ENTRY_byPHYName(ifname, &vc_entry, &entry_index);
		if (ret == 0 && vc_entry.enable && vc_entry.cmode == CHANNEL_MODE_PPPOE) {
			disconnectPPP(PHY_INTF(vc_entry.ifIndex));
		}
	}
#endif

	return ret;
}

/*
 *	Timeout handler
 */
#define HEARTBEAT_INTERVAL	5
struct callout_s heartbeat_ch;
#if defined(WLAN_SUPPORT) && defined(CONFIG_RTK_SOC_RTL8685XX)
unsigned int orig_opch=0;
#define PATH_PROC_REALTEK_SRAMSETUP	"/proc/realtek/sram_setup"
/*
 * Update WiFi 5G channel to SRAM Freq. adjusting module.
 * SRAM Freq. may interfere WiFi 5G performance.
 */
static void update_wifi_channel()
{
#if !defined(WLAN_11AX)
	int i, wlan_enable, org_wlan_idx;
	unsigned int opch;
	unsigned int phyBand;
	char cmdBuf[128]={0};
	char *ifname=NULL;
	FILE *fp=NULL;

	/* Get current wifi operating channel value */
	opch = 0; wlan_enable = 0;
	org_wlan_idx = wlan_idx;
	for(i=0; i<NUM_WLAN_INTERFACE; i++){
		wlan_idx = i;
		ifname = getWlanIfName();
		snprintf(cmdBuf, sizeof(cmdBuf), "iwpriv %s get_mib phyBandSelect", ifname);
		fp=popen(cmdBuf, "r");
		if(!fp)	continue;

		/*	return foamat, we pass first line
		 *	wlan0     get_mib:
		 *	02
		 */
		fgets (cmdBuf , sizeof(cmdBuf) , fp);
		if(1 == fscanf (fp, "%u", &phyBand)){
			if(phyBand == PHYBAND_5G) {
				wlan_enable = get_net_link_status(ifname);
				if (wlan_enable == 1)
					getWlChannel(ifname, &opch);

				/* update to module */
				if (orig_opch != opch) {
					orig_opch = opch;
					//printf("%s(%d): %s operation channel is %d\n", __func__, __LINE__, getWlanIfName(), opch);
					if(access(PATH_PROC_REALTEK_SRAMSETUP, 0)==0) {
						snprintf(cmdBuf, sizeof(cmdBuf), "echo ch %d > %s", opch, PATH_PROC_REALTEK_SRAMSETUP);
						va_cmd("/bin/sh", 2, 0, "-c", cmdBuf);
					}
				}
				pclose(fp);
				break;
			}
		}
		pclose(fp);
	}
	wlan_idx = org_wlan_idx;
#endif
}
#endif

static void sys_heartbeat_fn(void *dummy)
{
	#if defined(WLAN_SUPPORT) && defined(CONFIG_RTK_SOC_RTL8685XX)
	update_wifi_channel();
	#endif
	TIMEOUT_F(sys_heartbeat_fn, 0, HEARTBEAT_INTERVAL, heartbeat_ch);
}

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
#define	DROPCACHE_RETRY		10
#define	DROPCACHE_T1		60		/* 1 min. */
#define	DROPCACHE_T2		3600	/* 1 hr. */

struct callout_s drop_vm_cache_ch;
void drop_vm_cache_fn(void *dummy);

void drop_vm_cache_fn(void *dummy)
{
	static int TimerRetry = 0;
	time_t t = time(NULL);
	//DBG(LOG_DEBUG,"%s:%d drop vm cache %ld...\n\n", __FUNCTION__, __LINE__ ,(long)t);
	printf("%s:%d drop vm cache retry %d %ld...\n\n", __FUNCTION__, __LINE__ ,TimerRetry, (long)t);
	system("sync;echo 1 > /proc/sys/vm/drop_caches");
	TimerRetry++;
	
	// schedule next timeout
	if(TimerRetry < DROPCACHE_RETRY){
		TIMEOUT_F(drop_vm_cache_fn, 0, DROPCACHE_T1, drop_vm_cache_ch);
	}
	else {
		//printf("%s:%d long timer starting\n", __FUNCTION__, __LINE__);
		TIMEOUT_F(drop_vm_cache_fn, 0, DROPCACHE_T2, drop_vm_cache_ch);
	}
}
#endif

#if defined(CONFIG_CMCC_ENTERPRISE)
#define	CHECKLED_INTERVAL		1		/* 1 second. */

struct callout_s check_led_ch;

//return value 1: same 0:different
int rtk_util_check_proc_setting(char *procPath, char* value);
int rtk_util_check_proc_setting(char *procPath, char* value)
{
	FILE *fp;
	char lineContent[256]={0};
	int len=0;

	if(procPath == NULL || value == NULL){
		printf("%s:%d null point \n", __FUNCTION__, __LINE__);
		return -1;
	}
		
	fp = fopen(procPath, "r");
	if(fp == NULL){
		printf("failed to open file %s\n", procPath);
		return -1;
	}
	while(!feof(fp)){
		fgets(lineContent, 256,fp);
		len = strlen(lineContent);
		lineContent[len-1] = 0;
		if(strcmp(lineContent,value) ==0){
			//printf("%s:%d same setting\n", __FUNCTION__, __LINE__);
			fclose(fp);
			return 1;
		}
	}
	
	if(fp != NULL){
		fclose(fp);
	}

	//printf("%s:%d different setting\n", __FUNCTION__, __LINE__);
	return 0;
}

int rtk_util_set_vpn_led(void);
int rtk_util_set_vpn_led()
{
	int i=0, found=0;
	char ifname[IFNAMSIZ]={0};
	int inFlags=0;
	char cmd[256]={0};

#if defined(CONFIG_USER_XL2TPD)
	//check l2tp interface alive
	int enable;

	mib_get(MIB_L2TP_ENABLE, (void *)&enable);
	if (enable) {
		for(i=L2TP_VPN_STRAT; i < (L2TP_VPN_STRAT+(MAX_VPN_CLIENT_NUM/2)); i++){
			snprintf(ifname, sizeof(ifname), "ppp%d", i);
			getInFlags(ifname, &inFlags);
			if (inFlags & IFF_RUNNING){
				if(rtk_util_check_proc_setting("/sys/class/leds/LED_VPN/device_name", ifname)==0){
					snprintf(cmd, sizeof(cmd), "echo %s > /sys/class/leds/LED_VPN/device_name", ifname);
					//printf("%s:%d  cmd %s \n", __FUNCTION__, __LINE__, cmd);
					system(cmd);
				}
				found=1;
			}
		}
	}
#endif
#ifdef CONFIG_USER_STRONGSWAN
	//check ipsec alive
	MIB_IPSEC_SWAN_T entry;
	int entryNum;
	
	if(found == 0){
		entryNum = mib_chain_total(MIB_IPSEC_SWAN_TBL);
		if(entryNum > 0){
			update_ipsec_swan_status();
		
			for(i = 0; i < entryNum; i++){
				if (!mib_chain_get(MIB_IPSEC_SWAN_TBL, i, (void *)&entry)){
					break;
				}
				
				if(entry.ConnectionStatus == IPSEC_CONN_STATUS_CONNECTED){
					ifGetName(entry.IPSecOutInterface, ifname,sizeof(ifname));
					getInFlags(ifname, &inFlags);
					if (inFlags & IFF_RUNNING){
						if(rtk_util_check_proc_setting("/sys/class/leds/LED_VPN/device_name", ifname)==0){
							snprintf(cmd, sizeof(cmd), "echo %s > /sys/class/leds/LED_VPN/device_name", ifname);
							//printf("%s:%d  cmd %s \n", __FUNCTION__, __LINE__, cmd);
							system(cmd);
						}
						found=1;
					}
				}
			}
		}
	}
#endif

	if(found==0){
		if(rtk_util_check_proc_setting("/sys/class/leds/LED_VPN/device_name", "")==0){
			snprintf(cmd, sizeof(cmd), "echo '' > /sys/class/leds/LED_VPN/device_name");
			//printf("%s:%d  cmd %s \n", __FUNCTION__, __LINE__, cmd);
			system(cmd);
		}
	}
	
	return 0;
}

int rtk_util_set_sys_led(void);
int rtk_util_set_sys_led()
{
	char cmd[64] = {0};
	int flag_on = 0, found = 0, found_red = 0;
	MIB_CE_ATM_VC_T vc_entry;
	int i, total, if_flags=0;
	char ifname[IFNAMSIZ+1] = {0};
	static int count=0;
	int cpu_percent=0, mem_percent=0;
	int cpu_usage_alarm=80, mem_usage_alarm=80;
	int pon_mode=0;

	//setup red sys led
	//system fail
	mib_get_s(MIB_PON_MODE, &pon_mode, sizeof(pon_mode));
	if(pon_mode==1){
#if defined(CONFIG_GPON_FEATURE)
		if(current_omci_link_state != GPON_STATE_O5){
			//printf("%s:%d current_omci_link_state %d GPON_STATE_O5 %d\n", __FUNCTION__, __LINE__, current_omci_link_state, GPON_STATE_O5);
			found_red=1;
		}
#endif
	}
	else if(pon_mode==2){
#if defined(CONFIG_EPON_FEATURE)
		if(current_oam_state == RTK_EPON_STATE_OAM_COMPLETE){
			//do nothing
		}
		else if(current_oam_state == RTK_EPON_STATE_OAM_AUTH_SUCC){
			//do nothing
		}
		else{
			found_red=1;
		}
#endif
	}

	if(found_red==1){
		if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_R/brightness", "255")==0){
			system("echo 255 > /sys/class/leds/LED_SYSTEM_R/brightness");
		}
		if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_G/brightness", "0")==0){
			system("echo 0 > /sys/class/leds/LED_SYSTEM_G/brightness");
		}
	}
	else{
		//system busy
		mib_get_s(MIB_CPU_USAGE_ALARM, &cpu_usage_alarm, sizeof(cpu_usage_alarm));
		mib_get_s(MIB_MEM_USAGE_ALARM, &mem_usage_alarm, sizeof(mem_usage_alarm));
		cpu_percent = get_cpu_usage();
		mem_percent = get_mem_usage();
		if((cpu_percent > cpu_usage_alarm && cpu_usage_alarm != 0) || (mem_percent > mem_usage_alarm && mem_usage_alarm != 0)){
			//blink
			if(count%2){
				system("echo 255 > /sys/class/leds/LED_SYSTEM_R/brightness");
			}
			else{
				system("echo 0 > /sys/class/leds/LED_SYSTEM_R/brightness");
			}
			if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_G/brightness", "0")==0){
				system("echo 0 > /sys/class/leds/LED_SYSTEM_G/brightness");
			}
			found_red=1;
		}
		else{
			if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_R/brightness", "0")==0){
				system("echo 0 > /sys/class/leds/LED_SYSTEM_R/brightness");
			}
		}
	}
	
	//setup green sys led
	total = mib_chain_total(MIB_ATM_VC_TBL);
	for(i=0;i<total;i++)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vc_entry) == 0)
			continue;

		if(vc_entry.cmode == CHANNEL_MODE_BRIDGE)
			continue;
		
		if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
		{
			found = 1;
			ifGetName(vc_entry.ifIndex, ifname, sizeof(ifname));
			if(getInFlags(ifname, &if_flags) == 1 && (if_flags & (IFF_UP | IFF_RUNNING)) == (IFF_UP | IFF_RUNNING))
			{
				switch(vc_entry.cmode)
				{
					default:
#if defined(CONFIG_IPV6)
						if(vc_entry.IpProtocol & IPVER_IPV4)
#endif
						{
							struct in_addr inAddr;
							if(getInAddr(ifname, IP_ADDR, (void *)&inAddr) > 0)
							{
								if (CHANNEL_MODE_PPPOE == vc_entry.cmode)
								{
									char addrStr[20];
									sprintf( addrStr, "%s",   inet_ntoa(inAddr) );
									if (strcmp(addrStr, "64.64.64.64") != 0)
										flag_on = 1;
								}
								else
									flag_on = 1;
							}
						}
#if defined(CONFIG_IPV6)
						if(flag_on == 0 && (vc_entry.IpProtocol & IPVER_IPV6))
						{
							struct ipv6_ifaddr ipv6_addr;
							if(getifip6(ifname, IPV6_ADDR_UNICAST, &ipv6_addr, 1) > 0)
								flag_on = 1;
						}
#endif
						break;
				}
			}
		}
		if(flag_on) break;
	}

	if(found_red==0){
		if(found==0){//no any internet route wan
			if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_G/brightness", "0")==0){
				system("echo 0 > /sys/class/leds/LED_SYSTEM_G/brightness");
			}
		}
		else{
			if(flag_on){
				if(rtk_util_check_proc_setting("/sys/class/leds/LED_SYSTEM_G/brightness", "255")==0){
					system("echo 255 > /sys/class/leds/LED_SYSTEM_G/brightness");
				}
			}
			else{
				//blink
				if(count%2){
					system("echo 255 > /sys/class/leds/LED_SYSTEM_G/brightness");
				}
				else{
					system("echo 0 > /sys/class/leds/LED_SYSTEM_G/brightness");
				}
			}
			
		}
	}
	count++;
	return 0;
}

void check_led_fn(void *dummy);

void check_led_fn(void *dummy)
{
	int ret = 0;

	//VPN led setup
	if(led_test==0) rtk_util_set_vpn_led();

	//sys led setup
	if(led_test==0) rtk_util_set_sys_led();
	
	// schedule next timeout
	TIMEOUT_F(check_led_fn, 0, CHECKLED_INTERVAL, check_led_ch);
}
#endif

#ifdef CONFIG_USER_DDNS
#define AUTO_STARTDDNS_INTERVAL	60*60*24	/* start auto-startDDNSC every 24 hours */

struct callout_s auto_startDDNSC_ch;

void auto_startDDNSC_fn(void *dummy)
{
	// Mason Yu.  create DDNS thread dynamically
#ifdef DDNS_SYNC_INTERVAL
	unsigned int ddns_interval=AUTO_STARTDDNS_INTERVAL;
#endif
	struct ddns_info tinfo;
	strcpy(tinfo.ifname, "all");
#ifdef CONFIG_IPV6
	tinfo.ipversion= 3;
#else
	tinfo.ipversion= 1;
#endif
	stopDdnsc(tinfo);
	startDdnsc(tinfo);
#ifdef DDNS_SYNC_INTERVAL
	mib_get(MIB_DDNS_SYNC_INTERVAL,&ddns_interval);
	TIMEOUT_F(auto_startDDNSC_fn, 0, ddns_interval, auto_startDDNSC_ch);
#else
	TIMEOUT_F(auto_startDDNSC_fn, 0, AUTO_STARTDDNS_INTERVAL, auto_startDDNSC_ch);
#endif
}
#endif

extern void DebugMode(unsigned long mode); //un boa
void check_debugLevel()
{
	// set debug mode for libmib
	unsigned long debug_lv = STA_NONE;
	if(Log2Stderr >= LOG_EMERG && Log2Stderr <= LOG_WARNING)
		debug_lv = STA_WARNING | STA_ERR;
	else if(Log2Stderr >= LOG_EMERG && Log2Stderr <= LOG_INFO)
		debug_lv = STA_WARNING | STA_ERR | STA_INFO;
	else if(Log2Stderr >= LOG_EMERG)
		debug_lv = STA_WARNING | STA_ERR | STA_INFO | STA_SCRIPT;

	DebugMode(debug_lv);
}

void check_InternetLED()
{
	char cmd[64] = {0};
	int flag_on = 0;
	MIB_CE_ATM_VC_T vc_entry;
	int i, total, if_flags=0;
	char ifname[IFNAMSIZ+1] = {0};

	//flag_on = (bridge_internet | route_internet_v4 | route_internet_v6) ? 1 : 0;
	//DBG(LOG_INFO, "check internet WAN, bridge=%x, route_v4=%x, route_v6=%x\n", bridge_internet, route_internet_v4, route_internet_v6);
	
	total = mib_chain_total(MIB_ATM_VC_TBL);
	for(i=0;i<total;i++)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vc_entry) == 0)
			continue;
		if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
		{
			ifGetName(vc_entry.ifIndex, ifname, sizeof(ifname));
			if(getInFlags(ifname, &if_flags) == 1 && (if_flags & (IFF_UP | IFF_RUNNING)) == (IFF_UP | IFF_RUNNING))
			{
				switch(vc_entry.cmode)
				{
					case CHANNEL_MODE_BRIDGE:
						flag_on = 1;
						break;
					default:
#if defined(CONFIG_IPV6)
						if(vc_entry.IpProtocol & IPVER_IPV4)
#endif
						{
							struct in_addr inAddr;
							if(getInAddr(ifname, IP_ADDR, (void *)&inAddr) > 0)
							{
								if (CHANNEL_MODE_PPPOE == vc_entry.cmode)
								{
									char addrStr[20];
									sprintf( addrStr, "%s",   inet_ntoa(inAddr) );
									if (strcmp(addrStr, "64.64.64.64") != 0)
										flag_on = 1;
								}
								else
									flag_on = 1;
							}
						}
#if defined(CONFIG_IPV6)
						if(flag_on == 0 && (vc_entry.IpProtocol & IPVER_IPV6))
						{
							struct ipv6_ifaddr ipv6_addr;
							if(getifip6(ifname, IPV6_ADDR_UNICAST, &ipv6_addr, 1) > 0)
								flag_on = 1;
						}
#endif
						break;
				}
			}
		}
		if(flag_on) break;
	}
	
#ifdef CONFIG_00R0
	int internet_flag = -1, wizard_in_process=-1;
	unsigned char omci_status=0, acs_status=0;
	unsigned char redirectTroubleWizard = 1;

	FILE *fp;
	if ((fp = fopen("/proc/internet_flag", "r"))) {
		fscanf(fp, "%d\n", &internet_flag);
		fclose(fp);
	}
	if(internet_flag != 4 ) //FW upgarde blinking is 4 , do nothing.
	{
		DBG(LOG_INFO, "change internet_flag to %d !!\n", (flag_on) ? 1 : 3);
		sprintf(cmd, "echo %d > /proc/internet_flag", (flag_on) ? 1 : 3);
		system(cmd);
	}
	mib_get_s(RS_OMCI_CONFIG_STATUS, &omci_status, sizeof(omci_status));
	mib_get_s(RS_CWMP_BOOTSTRAP_STATUS, &acs_status, sizeof(acs_status));
	mib_get(MIB_USER_WEB_WIZARD_FLAG, (void *)&webwizard_flag);
	unsigned char trouble_wizard_flag = 1;
	if(flag_on && (webwizard_flag==0)) /* Redirect to the trouble wizard */
	{
		DBG(LOG_INFO, "Internet is up, enable the trouble wizard !!\n");
		mib_set(MIB_USER_TROUBLE_WIZARD_INTERNET_STATUS, (void *)&trouble_wizard_flag);
		mib_set(RS_WEB_WIZARD_REDIRECTTROUBLEWIZARD, &redirectTroubleWizard);
		update_redirect_by_ponStatus();
	}
	if(wizard_in_process = access(WIZARD_IN_PROCESS, F_OK))
		DBG(LOG_INFO, "Web Wizard is not in process! \n");

	if(flag_on && (webwizard_flag==1) && (omci_status!=0) && (acs_status == CWMP_STATUS_SUCCESS))
	{
		webwizard_flag = 0;
		DBG(LOG_INFO, "Internet is up, disable the web wizard !!\n");
		mib_set(MIB_USER_WEB_WIZARD_FLAG, (void *)&webwizard_flag);
		mib_set(MIB_USER_TROUBLE_WIZARD_INTERNET_STATUS, (void *)&trouble_wizard_flag);
		update_redirect_by_ponStatus();
		system("mib commit cs now");
	}
#else
	DBG(LOG_INFO, "Light %s Internet LED !!\n", (flag_on) ? "on" : "off");
#ifdef CONFIG_LIB_LIBRTK_LED
	rtk_setLed(LED_PPP_G, (flag_on)? RTK_LED_ON : RTK_LED_OFF, NULL);
#else
	sprintf(cmd, "echo %d > /proc/internet_flag", (flag_on) ? 1 : 0);
	system(cmd);
#endif /* CONFIG_LIB_LIBRTK_LED */
#endif
}

/*return value
0: pppoe wan not exist
1: pppoe wan exist
*/
int check_pppoe_wan_exist()
{
	MIB_CE_ATM_VC_T entryVC;
	int i, totalVC_entry = mib_chain_total(MIB_ATM_VC_TBL);
	for(i=0;i<totalVC_entry;i++){
		if(mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entryVC) == 0)
			continue;
		if(entryVC.cmode == CHANNEL_MODE_PPPOE)
			return 1;
	}

	return 0;
}

// On link-change of igmpproxy upstream interface, signal to reset multicast MFC
static void update_igmp(MIB_CE_ATM_VC_T *pEntry)
{
	int mypid;
	unsigned int igmpItf;

	mypid = read_pid("/var/run/igmp_pid");
	if (mypid >= 1) {
		#ifdef CONFIG_IGMPPROXY_MULTIWAN
		if (pEntry->enable && pEntry->enableIGMP) {
			kill(mypid, SIGUSR2);
		}
		#else
		if (mib_get(MIB_IGMP_PROXY_ITF, (void *)&igmpItf) != 0) {
			if (igmpItf == pEntry->ifIndex) {
				kill(mypid, SIGUSR2);
			}
		}
		#endif
	}
}

// On NEWADDR, signal to update IGMP interfaces
static void update_igmp_vif(MIB_CE_ATM_VC_T *pEntry)
{
	int mypid;
	unsigned int igmpItf;

	mypid = read_pid("/var/run/igmp_pid");
	if (mypid >= 1) {
		#ifdef CONFIG_IGMPPROXY_MULTIWAN
		if (pEntry->enable && pEntry->enableIGMP) {
			kill(mypid, SIGUSR1);
		}
		#else
		if (mib_get(MIB_IGMP_PROXY_ITF, (void *)&igmpItf) != 0) {
			if (igmpItf == pEntry->ifIndex) {
				kill(mypid, SIGUSR1);
			}
		}
		#endif
	}
}

#ifdef SUPPORT_FON_GRE
static unsigned short ipcsum(unsigned short *ptr, int len, unsigned short resid)
{
	register unsigned int csum = resid;
	int odd = 0;

	if(len & 1) odd = 1;
	len = len >> 1;

	for(; len > 0 ; len--,ptr++)
	{
		csum += *(unsigned short *)ptr;
	}
	if(odd){
		csum += (*((unsigned char *)ptr) <<8) & 0xff00;
	}

	/* take care of 1's complement */
	csum = (csum & 0xffff) + (csum >> 16);
	csum = (csum & 0xffff) + (csum >> 16);
	if(csum == 0xffff)csum = 0;
	return((unsigned short)csum);
}

static void natRedoChecksum(unsigned char *cp)
{
	struct iphdr *ipHdr;
	UdpHdr_T *udpHdr;
	TcpHdr_T *tcpHdr;
	int    hlen, tlen;
	unsigned char phdr[12];
	unsigned short csum;

	ipHdr = (struct iphdr *)cp;
	/* check IP header */
	hlen = ipHdr->ihl << 2;
	ipHdr->check = 0;
	csum = ipcsum((unsigned short *)ipHdr, hlen, 0);
	ipHdr->check = ~csum;
	cp  += hlen;

	if ((ipHdr->protocol == IPPROTO_TCP) || (ipHdr->protocol == IPPROTO_UDP))
	{
		memcpy(&phdr[0], &ipHdr->saddr, 4);
		memcpy(&phdr[4], &ipHdr->daddr, 4);
		phdr[8] = 0;
		phdr[9] = ipHdr->protocol;
		if (phdr[9] == IPPROTO_UDP)
		{
			udpHdr = (UdpHdr_T *) cp;
			memcpy(&phdr[10], &udpHdr->len, 2);
			tlen  = udpHdr->len;
			udpHdr->check = 0;

			csum = ipcsum((unsigned short *)phdr, 12, 0);
			csum = ipcsum((unsigned short *)cp, tlen, csum);
			udpHdr->check = ~csum;
		}
		else
		{            
			tlen = ipHdr->tot_len;
			tlen = tlen - hlen;
			memcpy(&phdr[10], &tlen, 2);
			tcpHdr = (TcpHdr_T *) cp;
			tcpHdr->check = 0;

			csum = ipcsum((unsigned short *)phdr, 12, 0);
			csum = ipcsum((unsigned short *)cp, tlen, csum);
			tcpHdr->check = ~csum;
		}
	}
}

static int config_nfqueue(int act, int queue_num, int verdict, int packet_id, unsigned char *buf, int buf_len)//1:add 0:del
{
	struct msghdr msg;
	struct iovec io;
	struct sockaddr_nl nl_addr;
	unsigned char send_buf[1500];
	struct nlmsghdr *nlh = (struct nlmsghdr *)send_buf;
	struct nfgenmsg *nfmsg = (struct nfgenmsg *)((unsigned char *) nlh + NLMSG_HDRLEN);
	struct nlattr*attr = (struct nlattr*)((void *)nlh + NLMSG_ALIGN(NLMSG_HDRLEN+sizeof(struct nfgenmsg)));
	struct nfqnl_msg_config_cmd *cmd=NULL;
	struct nlattr*attr1=NULL;
	struct nfqnl_msg_config_params *params=NULL;
	struct nfqnl_msg_verdict_hdr *vhdr=NULL;

	if(nfq<0)
		return -1;
	memset(send_buf, 0, sizeof(send_buf));
	nfmsg->res_id = htonl(queue_num);
	nfmsg->nfgen_family = AF_INET6;
	if(act == NF_QUEUE_ADD || act == NF_QUEUE_DEL)
	{
		attr->nla_type = NFQA_CFG_CMD;
		attr->nla_len = NLA_HDRLEN + sizeof(struct nfqnl_msg_config_cmd);
		cmd = (struct nfqnl_msg_config_cmd *)((char *) attr + NLA_HDRLEN);
		cmd->command = (act==NF_QUEUE_ADD)?NFQNL_CFG_CMD_BIND:NFQNL_CFG_CMD_PF_UNBIND;
		cmd->pf = AF_INET6;
		if(act == NF_QUEUE_ADD)
		{
			attr1 = (void*)attr +  NLA_ALIGN(attr->nla_len);
			attr1->nla_type = NFQA_CFG_PARAMS;
			attr1->nla_len = NLA_HDRLEN + sizeof(struct nfqnl_msg_config_params);
			params = (struct nfqnl_msg_config_params *)((char*)attr1 + NLA_HDRLEN);
			params->copy_mode = NFQNL_COPY_PACKET;
			params->copy_range = 1024;
		}
	}
	else if(act == NF_QUEUE_VERDICT)
	{
		attr->nla_type = NFQA_VERDICT_HDR;
		attr->nla_len = NLA_HDRLEN + sizeof(struct nfqnl_msg_verdict_hdr);
		vhdr = (struct nfqnl_msg_verdict_hdr *)((char *) attr + NLA_HDRLEN);
		vhdr->verdict = htonl(verdict);
		vhdr->id = htonl(packet_id);
		if(buf)
		{
			attr1 = (void*)attr +  NLA_ALIGN(attr->nla_len);
			attr1->nla_type = NFQA_PAYLOAD;
			attr1->nla_len = NLA_HDRLEN + buf_len;	
			memcpy((char *) attr1 + NLA_HDRLEN, buf, buf_len);
		}	
	}

	nlh->nlmsg_flags =  NLM_F_REQUEST;
	if(act == NF_QUEUE_ADD)
		nlh->nlmsg_type = (NFNL_SUBSYS_QUEUE<<8)|NFQNL_MSG_CONFIG;
	else if(act == NF_QUEUE_VERDICT)
		nlh->nlmsg_type = (NFNL_SUBSYS_QUEUE<<8)|NFQNL_MSG_VERDICT;
	nlh->nlmsg_pid = getpid();

	if(attr1!=NULL)
		nlh->nlmsg_len = NLMSG_ALIGN(NLMSG_HDRLEN+sizeof(struct nfgenmsg))+NLA_ALIGN(attr->nla_len)+attr1->nla_len;
	else
		nlh->nlmsg_len = NLMSG_ALIGN(NLMSG_HDRLEN+sizeof(struct nfgenmsg))+attr->nla_len;

	memset(&nl_addr, 0, sizeof(nl_addr));
	nl_addr.nl_family = AF_NETLINK;
	nl_addr.nl_pid = 0;
	nl_addr.nl_groups = 0;

	memset(&msg, 0, sizeof(msg));
	memset(&io, 0, sizeof(io));
	io.iov_base = send_buf;
	io.iov_len = nlh->nlmsg_len;
	msg.msg_name = &nl_addr;
	msg.msg_namelen = sizeof(nl_addr);
	msg.msg_iov = &io;
	msg.msg_iovlen = 1;

	if(sendmsg(nfq, &msg, 0)<=0)
	{
		printf("[%s:%d]Send netlink msg fail, error is %s\n", __func__, __LINE__, strerror(errno));
		return -1;
	}
	return 0;
}

static int init_nfqueue(void)
{
	int flags;
	if((nfq = socket(PF_NETLINK, SOCK_RAW, NETLINK_NETFILTER))<0)
	{
		printf("[%s:%d]Create netlink socket fail, error is %s\n", __func__, __LINE__, strerror(errno));
		return -1;
	}
	
	if(config_nfqueue(NF_QUEUE_ADD, NF_QUEUE_NUMBER, 0, 0, NULL, 0)< 0)
	{
		printf("[%s:%d]create nfqueue failed, error is %s\n", __func__, __LINE__, strerror(errno));
		return -1;
	}
	return 1;
}

static void process_nf_queue_packet(char *buf, int queue_num)
{
	struct nlmsghdr *nlh = (struct nlmsghdr *)buf;
	struct nfgenmsg *nfmsg = (struct nfgenmsg *)(buf+NLMSG_HDRLEN);
	struct nlattr *nla;
	char *p_attr = (char*)nfmsg + NLMSG_ALIGN(sizeof(struct nfgenmsg));
	int attr_len = nlh->nlmsg_len - NLMSG_HDRLEN - NLMSG_ALIGN(sizeof(struct nfgenmsg));
	int packet_len=0;
	unsigned char *pkt_buf=NULL;
	int packet_id=0;
	char in_dev_name[IFNAMSIZ]={0};
	char phy_in_dev_name[IFNAMSIZ]={0};
	struct dhcpMessage *dhcpmsg;
	struct dhcpOpt *optptr;
	unsigned int optOffset;
	unsigned char substring[64]={0};
	unsigned char relayoptstring[128]={0},relayoptlen=2;
	MIB_CE_MBSSIB_T Entry;
	int wlanidx=0, orig_wlan_idx = wlan_idx;
	unsigned char macAddr[6];
	unsigned char *datatmp;

	if(nlh->nlmsg_type != (NFNL_SUBSYS_QUEUE<<8|NFQNL_MSG_PACKET))
		return;		
	if(queue_num != nfmsg->res_id)
		return;
	
	while(attr_len>sizeof(struct nlattr))
	{
		nla=(struct nlattr *)p_attr;
		if(nla->nla_type == NFQA_PACKET_HDR)
		{
			struct nfqnl_msg_packet_hdr *pmsg = (struct nfqnl_msg_packet_hdr *)(p_attr+NLA_HDRLEN);
			packet_id = ntohl(pmsg->packet_id);
		}
		else if(nla->nla_type == NFQA_IFINDEX_INDEV)
		{
			struct ifreq ifr;
			ifr.ifr_ifindex = ntohl(*((unsigned int*)(p_attr+NLA_HDRLEN)));
			if(ioctl(nfq, SIOCGIFNAME,&ifr) == 0)
				strcpy(in_dev_name, ifr.ifr_name);
		}
		else if(nla->nla_type == NFQA_IFINDEX_PHYSINDEV)
		{
			struct ifreq ifr;
			ifr.ifr_ifindex = ntohl(*((unsigned int*)(p_attr+NLA_HDRLEN)));
			if(ioctl(nfq, SIOCGIFNAME, &ifr) == 0)
			{
				strcpy(phy_in_dev_name, ifr.ifr_name);
				if (!strcmp(phy_in_dev_name, "wlan0-vap0"))
				{
					wlan_idx = 0;
					wlanidx = 1;
				}
				else if (!strcmp(phy_in_dev_name, "wlan0-vap1"))
				{
					wlan_idx = 0;
					wlanidx = 2;
				}
				else if (!strcmp(phy_in_dev_name, "wlan1-vap0"))
				{
					wlan_idx = 1;
					wlanidx = 1;
				}
				else if (!strcmp(phy_in_dev_name, "wlan1-vap1"))
				{
					wlan_idx = 1;
					wlanidx = 2;
				}
			}
		}
		else if(nla->nla_type == NFQA_PAYLOAD)
		{
			packet_len = nla->nla_len-NLA_HDRLEN;
			pkt_buf = p_attr+NLA_HDRLEN;
			break;
		}
		p_attr += NLA_ALIGN(nla->nla_len);
		attr_len -= NLA_ALIGN(nla->nla_len);
	}
	if(pkt_buf)
	{
		struct iphdr *ip4h = (struct iphdr *)pkt_buf;
		if(ip4h->protocol == IPPROTO_UDP)
		{
			struct udphdr *p_udphdr = (struct udphdr *)(ip4h+1);
			if(p_udphdr->dest == htons(67))
			{		
				dhcpmsg = (struct dhcpMessage *)(p_udphdr + 1);
				optptr = (struct dhcpOpt *)dhcpmsg->options;
				optOffset = dhcpmsg->options - pkt_buf;
				/* find the End option */
				while (1)
				{
					if (optptr->code == 0xFF)
						break;

					if (0 == optptr->code)
					{
						optOffset += 1;
						optptr = (struct dhcpOpt *)((unsigned char *)optptr + 1);
					}
					else
					{
						optOffset += (2 + optptr->length);
						optptr = (struct dhcpOpt *)((unsigned char *)optptr + 2 + optptr->length);
					}
				}
				if (!wlan_getEntry(&Entry, wlanidx)){
					wlan_idx = orig_wlan_idx;
					printf("%s get wlan Entry fail\n", __func__);
					goto parse_error;
				}
				wlan_idx = orig_wlan_idx;

				snprintf(substring, 63, "%s0%s0%d", MODELSTR, Entry.ssid, (Entry.encrypt==WIFI_SEC_NONE)?0:1);
				relayoptlen = 2;
				relayoptstring[relayoptlen]=1;
				relayoptstring[relayoptlen+1]=strlen(substring);
				memcpy(&relayoptstring[relayoptlen+2],substring, strlen(substring));
				relayoptlen += 2+strlen(substring);
				
				memset(substring, 0, 64);
				mib_get(MIB_ELAN_MAC_ADDR, (void *)macAddr);
				snprintf(substring,63, "%02x:%02x:%02x:%02x:%02x:%02x", macAddr[0], macAddr[1],
						macAddr[2], macAddr[3], macAddr[4], macAddr[5]);
				relayoptstring[relayoptlen]=2;
				relayoptstring[relayoptlen+1]=strlen(substring);
				memcpy(&relayoptstring[relayoptlen+2],substring, strlen(substring));
				relayoptlen += 2+strlen(substring);
				
				relayoptstring[0] = 82;
				relayoptstring[1] = relayoptlen-2;
				/* backup data after End-Option*/
				datatmp = (unsigned char *)malloc(packet_len - optOffset);

				if (!datatmp)
					goto parse_error;
				memcpy(datatmp, pkt_buf+optOffset, packet_len - optOffset);
				memcpy(pkt_buf+optOffset, relayoptstring, relayoptlen);
				memcpy(pkt_buf+optOffset+relayoptlen, datatmp, packet_len - optOffset);
				packet_len += relayoptlen;
				free(datatmp);
				datatmp=NULL;

				/* adjust IP length */
				ip4h->tot_len += relayoptlen;
				
				/* adjust UDP length */
				p_udphdr->len += relayoptlen;

				/* adjust IP checksum */
				natRedoChecksum(pkt_buf);
			}
		}
	}
parse_error:
		if (config_nfqueue(NF_QUEUE_VERDICT, NF_QUEUE_NUMBER, NF_ACCEPT, packet_id, pkt_buf, packet_len))
		{
			printf("[%s:%d]send_msg_to_kernel error\n", __func__, __LINE__);
			return;
		}
}

int process_nf_queue()
{
	int status;
	char buf[1500];
	struct nlmsghdr *nlh;
	status = recvfrom(nfq, buf, 1024, 0, NULL, NULL);
	if (status < 0)
	{
		printf("[%s:%d]recvfrom msg failed, error is %s\n", __func__, __LINE__, strerror(errno));
		return -1;
	}
	if (status == 0)
	{
		printf("[%s:%d]recv NULL msg\n", __func__, __LINE__);
		return -1;
	}
	nlh = (struct nlmsghdr *)buf;
	if (nlh->nlmsg_flags & MSG_TRUNC || nlh->nlmsg_len > status)
	{
		printf("[%s:%d]packet is truncated!\n", __func__, __LINE__);
		return -1;
	}
	process_nf_queue_packet(buf, 0);
	return 1;
}
#endif//SUPPORT_FON_GRE

#define SYSTEMD_RUNFILE	"/var/run/systemd.pid"
#define SYSTEMD_DNS_READY "/var/systemd_dns_ready"
static void log_pid()
{
	FILE *f;
	pid_t pid;
	char *pidfile = SYSTEMD_RUNFILE;

	pid = getpid();

	if((f = fopen(pidfile, "w")) == NULL)
		return;
	fprintf(f, "%d\n", pid);
	fclose(f);
}

/*
ifn : interface name
state
0 => ip change
1 => ip remove dependency
2 => link change dependency
*/

#ifdef CONFIG_USER_PPPOMODEM
int check_34G_status(char *ifn, int state)
{
        MIB_WAN_3G_T entry,*p;
        // handle 4G case
        if(strcmp ( ifn , "usb0") == 0)
        {
                if(state == 0){
#ifdef CONFIG_LIB_LIBRTK_LED
						rtk_setLed(LED_PPP_G, RTK_LED_ON, NULL);
#else
                        system("echo 1 > /proc/internet_flag");
#endif /* CONFIG_LIB_LIBRTK_LED */
                }else if (state == 1 || state == 2){
#ifdef CONFIG_LIB_LIBRTK_LED
						rtk_setLed(LED_PPP_G, RTK_LED_OFF, NULL);
#else
                        system("echo 0 > /proc/internet_flag");
#endif /* CONFIG_LIB_LIBRTK_LED */
				}
                return 1;
        }
        // handle 3G case
        p=&entry;
        if(!mib_chain_get( MIB_WAN_3G_TBL, 0, (void*)p))
        {
                printf( "%s: error mib_chain_get(MIB_WAN_3G_TBL), line=%d\n", __FUNCTION__, __LINE__ );
                return 0;
        }
        if(p->enable == 1 && p->dgw)
        {
                if(state == 0){
#ifdef CONFIG_LIB_LIBRTK_LED
						rtk_setLed(LED_PPP_G, RTK_LED_ON, NULL);
#else
                        system("echo 1 > /proc/internet_flag");
#endif /* CONFIG_LIB_LIBRTK_LED */
                }else if (state == 1 || state == 2){
#ifdef CONFIG_LIB_LIBRTK_LED
						rtk_setLed(LED_PPP_G, RTK_LED_OFF, NULL);
#else
                        system("echo 0 > /proc/internet_flag");
#endif /* CONFIG_LIB_LIBRTK_LED */
				}
                return 1;
        }

        return 0;
}
#endif

#ifdef CONFIG_USER_DDNS
int do_ddnsc(char *ifname, int msg_type, int ipver)
{
	struct ddns_info tinfo;
	memset(tinfo.ifname, 0, IFNAMSIZ);
	strncpy(tinfo.ifname, ifname, IFNAMSIZ-1);
	tinfo.ipversion= ipver;

	if(msg_type == RTM_DELADDR){//stop
		stopDdnsc(tinfo);
	}
	else{ //restart
		stopDdnsc(tinfo);
		startDdnsc(tinfo);
	}

	return 0;
}
#endif
static void record_wancon_timestamp(char *ifname, int ipversion)
{
	FILE *fp = NULL;
	char buf[64] = {0};

	struct sysinfo s_info;
	unsigned long sec;	

	if(ipversion==IPVER_IPV4)
		snprintf(buf, sizeof(buf), "%s.%s", WAN_IPV4_CONN_TIME, ifname);
	else if(ipversion==IPVER_IPV6)		
		snprintf(buf, sizeof(buf), "%s.%s", WAN_IPV6_CONN_TIME, ifname);
	else
		return ;
	
	fp = fopen(buf, "w+");
	if(fp)
	{
		sysinfo(&s_info);
		sec = (unsigned long)(s_info.uptime);
		
		fprintf(fp, "%lu\n", sec);
		fclose(fp);
	}else{
		printf("%s failed\n", __FUNCTION__);
	}
}

static void clear_wancon_timestamp(char *ifname, int ipversion)
{
	char buf[64] = {0};

	if(ipversion==IPVER_IPV4)
		snprintf(buf, sizeof(buf), "rm -f %s.%s", WAN_IPV4_CONN_TIME, ifname);
	else if(ipversion==IPVER_IPV6)		
		snprintf(buf, sizeof(buf), "rm -f %s.%s", WAN_IPV6_CONN_TIME, ifname);
	else 
		return;
	
	system(buf);
}

#ifdef CONFIG_USER_CTCAPD
int glb_lan_uplink_port=-1;
struct in_addr glb_lanip;
extern int rtk_lan_get_default_gw_port(unsigned int gw_ip, int *port);
int get_lan_uplink_phyport(int *port)
{
	if(port==NULL)
		return RTK_FAILED;

	*port=-1;
	struct in_addr gw_ip;
	
	if(rtk_get_default_gw_ip_from_route_table(BRIF, &gw_ip)==RTK_FAILED)
		return RTK_FAILED;

	if(rtk_lan_get_default_gw_port(gw_ip.s_addr, port)==RTK_FAILED)
		return RTK_FAILED;

	return RTK_SUCCESS;
}

int check_lan_uplink_ifname(char *ifname)
{	
	int idx=0;
	int port=-1;
	char lan_ifname[IFNAMSIZ]={0};
	struct in_addr gw_ip;
	
	if(get_lan_uplink_phyport(&port)==RTK_FAILED)
		port=glb_lan_uplink_port;
	else
		glb_lan_uplink_port=port;

	//printf("\n%s:%d port=%d glb_lan_uplink_port=%d\n",__FUNCTION__,__LINE__,port,glb_lan_uplink_port);

	if(port<0)
		return RTK_FAILED;

	if(port==rtk_port_get_wan_phyID() && strcmp(ifname, ALIASNAME_NAS0)==0)
		return RTK_SUCCESS;	

	idx=rtk_if_name_get_by_lan_phyID(port, lan_ifname);
	if(idx<0)
		return RTK_FAILED;	

	if(lan_ifname[0] && strcmp(ifname, ELANRIF[idx])==0)
		return RTK_SUCCESS;

	return RTK_FAILED;
}

int send_wan_port_status_event(char *ifname, unsigned int ifi_flags)
{	
	char cmdBuf[128]={0}; 

	char opmode=GATEWAY_MODE;
	
#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	mib_get_s(MIB_OP_MODE, (void *)&opmode, sizeof(opmode));
#endif	

	if(ifname!=NULL && 
		((opmode==GATEWAY_MODE && strcmp(ifname, ALIASNAME_NAS0)==0) || 
		(opmode==BRIDGE_MODE && check_lan_uplink_ifname(ifname)==RTK_SUCCESS)))
	{
		if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))			
			snprintf(cmdBuf, sizeof(cmdBuf), "ubus send \"wan_status_change\" \'{\"status\": \"up\"}\'");
		else			
			snprintf(cmdBuf, sizeof(cmdBuf), "ubus send \"wan_status_change\" \'{\"status\": \"down\"}\'");	
	}	
	if(cmdBuf[0])
	{
		//printf("\ncmdBuf=%s\n", cmdBuf);
		system(cmdBuf);
	}
	return 0;
}

int send_wan_ip_change_event(char *ifname, struct in_addr *new_ip)
{	
	int match=0;
	char cmdBuf[128]={0};
	char opmode=GATEWAY_MODE;
	struct in_addr lanip;
	int dnsmasq_pid=-1;

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	opmode=getOpMode();	
	if(opmode==BRIDGE_MODE)
	{	
		if(strcmp(ifname, BRIF)==0)
			match=1;
	}
#endif

	if(opmode==GATEWAY_MODE) //gateway mode
	{
		if(strncmp(ifname, ALIASNAME_MWNAS, strlen(ALIASNAME_MWNAS))==0 || strncmp(ifname, ALIASNAME_PPP, strlen(ALIASNAME_PPP))==0)
			match=1;
	}


	if(match && new_ip!=NULL && new_ip->s_addr>0)
	{
		if(opmode==GATEWAY_MODE)
		{
#ifdef CONFIG_USER_CTC_EOS_MIDDLEWARE
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ) || defined(CONFIG_USER_DNSMASQ_DNSMASQ245)
			dnsmasq_pid = read_pid(DNSRELAYPID);
			if(dnsmasq_pid > 0)
			{
				snprintf(cmdBuf, sizeof(cmdBuf), "echo %d > %s", dnsmasq_pid, RTK_RESTART_ELINKCLT_FILE);
				va_cmd("/bin/sh", 2, 0, "-c", cmdBuf);
			}
#endif	
#endif
		}
		else if(opmode==BRIDGE_MODE)
		{
			mib_get_s(MIB_ADSL_LAN_IP, (void *)&lanip, sizeof(lanip));
			if(new_ip->s_addr!=lanip.s_addr && *((unsigned short*)&new_ip->s_addr)!=htons(0xA9FE))
			{				
				if(glb_lanip.s_addr!=new_ip->s_addr)
				{
					glb_lanip.s_addr=new_ip->s_addr;	

#ifdef CONFIG_USER_CTC_EOS_MIDDLEWARE
					snprintf(cmdBuf, sizeof(cmdBuf), "echo 0 > %s", RTK_RESTART_ELINKCLT_FILE);
					va_cmd("/bin/sh", 2, 1, "-c", cmdBuf);
#endif

					#ifdef USE_LOGINWEB_OF_SERVER
  					va_cmd("/bin/touch",1,0,RTK_CLEAR_BOA_LOGIN_INFO_FILE);
					#endif
				}				
			}
		}	
		snprintf(cmdBuf, sizeof(cmdBuf), "ubus send \"wan_ip_change\" \'{\"ipaddr\": \"%s\"}\'",inet_ntoa(*new_ip));
		//printf("\ncmdBuf=%s\n", cmdBuf);
		va_cmd("/bin/sh", 2, 0, "-c", cmdBuf);		
	}	
	return 0;
}
#endif

#ifdef CONFIG_USER_DNS_RELAY_PROXY

int restart_dhcpd_check(char *ifname, int * restart_flag)
{
	char wanIfName[IFNAMSIZ]={0},line[128] = {0};
	unsigned char landns_mode;
	unsigned int wan_index;
	int entry_index=0;
	MIB_CE_ATM_VC_T Entry;

	if(mib_get_s(MIB_LAN_DNSV4_MODE, (void *)&landns_mode, sizeof(landns_mode))==0)
	{
		printf("[%s:%d]get mib MIB_LAN_DNSV4_MODE fail!\n", __FUNCTION__, __LINE__);
		return RTK_FAILED;
	}

	
	if(landns_mode!=IPV4_DNS_WANCONN_SPECIFIED)
		return RTK_FAILED;

	
	mib_get_s(MIB_DNSINFOV4_WANCONN, (void *)&wan_index, sizeof(wan_index));		
	ifGetName(wan_index, wanIfName, sizeof(wanIfName));


	if(strcmp(ifname, wanIfName))
		return RTK_FAILED;
	
	if(!getATM_VC_ENTRY_byName(ifname,&Entry,&entry_index))
	{
		//if (!Entry.enable) return RTK_FAILED;
				
		if((Entry.dnsMode == REQUEST_DNS_NONE)||(Entry.dnsMode == DNS_SET_BY_API))
		{
			return RTK_SUCCESS;
		}
		else
		{
			if ((DHCP_T)Entry.ipDhcp == DHCP_CLIENT)
				snprintf(line, 64, "%s.%s", (char *)DNS_RESOLV, wanIfName);
			if (Entry.cmode == CHANNEL_MODE_PPPOE || Entry.cmode == CHANNEL_MODE_PPPOA)
				snprintf(line, 64, "%s.%s", (char *)PPP_RESOLV, wanIfName);
		}
		

	}

#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD) || defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	else
	{
		snprintf(line, 64, "%s.%s", (char *)PPP_RESOLV, wanIfName);	
	}
#endif

	if(isFileExist(line))
		*restart_flag = 1;		
		
	return RTK_SUCCESS;
}

int restart_dhcpd_check_for_landns(char *ifname, struct in_addr *new_ip)
{
	int restart_flag=0;
	unsigned char dhcp_mode=0;	
	mib_get(MIB_DHCP_MODE, (void *)&dhcp_mode);

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	char opmode=0;
	mib_get_s(MIB_OP_MODE, (void *)&opmode, sizeof(opmode));
	if((opmode==GATEWAY_MODE)&&(dhcp_mode==DHCPV4_LAN_SERVER))
#else
	if(dhcp_mode==DHCPV4_LAN_SERVER)
#endif
	{
		if(((in_addr_t)new_ip->s_addr!=0)&&(restart_dhcpd_check(ifname, &restart_flag)==RTK_SUCCESS))
		{	
			if(1==restart_flag)
			{
				int ret_val;
				kill_by_pidfile_new((const char*)DHCPSERVERPID, SIGTERM);
				ret_val=setupDhcpd();
				if (ret_val == 1)
				{	
					va_cmd(DHCPD, 2, 0, "-S", DHCPD_CONF);
					start_process_check_pidfile((const char*)DHCPSERVERPID);
				}
			}		
		}
	}
	

}


#endif

#ifdef CONFIG_USER_RTK_BRIDGE_MODE


struct in_addr glb_lanip_trigger;
static void trigger_lan_device_reconnect(char *ifname, struct in_addr *new_ip)
{
  unsigned char op_mode=0, dhcp_mode=0;
  struct in_addr lanip;
  
  if(ifname==NULL || new_ip==NULL)
    return;  

  if(strcmp(ifname, BRIF)!=0 || new_ip->s_addr==0)
    return;
  
  mib_get_s(MIB_DHCP_MODE, (void *)&dhcp_mode, sizeof(dhcp_mode));  
  op_mode=getOpMode();

  if(op_mode!=BRIDGE_MODE || dhcp_mode!=DHCPV4_LAN_CLIENT)
    return;

  mib_get_s(MIB_ADSL_LAN_IP, (void *)&lanip, sizeof(lanip));
  if(new_ip->s_addr==lanip.s_addr || glb_lanip_trigger.s_addr==new_ip->s_addr || *((unsigned short*)&new_ip->s_addr)==htons(0xA9FE))
    return;

  glb_lanip_trigger.s_addr=new_ip->s_addr;
  
  //call API to down/up lan interface and deauth wlan sta
  down_up_lan_interface();
  
}

#endif

#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
//#include "rtk_isp_common_utility.h"
//#include "rtk_isp_lan_adapter.h"
#include<sys/ipc.h>

/* @ boa send write_dynamic_file -> systemd, sytemd write dyn_con_info to file /var/con_wan_info , and boa get from file   */
/* @ boa send write_portmap_file -> systemd, sytemd write port_map_con_info to file /var/port_map_info , and boa get from file   */
/* @ boa send dy_to_enable -> systemd, means web UI has change dy_ld_balance from disable to enable                     */
/* @ boa send dy_to_disable -> systemd, means web UI has change dy_ld_balance from enable to disable                     */
/* @ boa send add_static + mac -> systemd, means web UI add a static entry of the mac                                    */
/* @ boa send del_static + mac -> systemd, means web UI delete a static entry of the mac                                */
/* @ boa send type_to_private + wanif -> systemd, means web UI the wan's balance type change from share to private   */
/* @ boa send port_map_change + itgroup -> systemd, means web UI change wan's port-mapping   */

void rtk_process_port_map_by_ifname(char *ifname)
{
	lanHostInfo_t *pLanNetInfo = NULL;
	unsigned char lan_mac[18] = {0};
	char LanDevName[64] = {0};
	int i, ret, count = 0;

	ret = get_lan_net_info(&pLanNetInfo, &count);
	if(ret != 0)
	{
		if(pLanNetInfo)
			free(pLanNetInfo);
		return;
	}
	
	if(count>0){
		for(i=0; i<count; i++)
		{
			snprintf(lan_mac,sizeof(lan_mac),"%02x:%02x:%02x:%02x:%02x:%02x", pLanNetInfo[i].mac[0],pLanNetInfo[i].mac[1],pLanNetInfo[i].mac[2],pLanNetInfo[i].mac[3],pLanNetInfo[i].mac[4],pLanNetInfo[i].mac[5]);

			if(strcmp(pLanNetInfo[i].ifName, ifname) == 0) 
			{
				rtk_set_load_balance_mac_iptables(pLanNetInfo[i].ifName, lan_mac, 0);
			}
		}
	}

	if(pLanNetInfo)
		free(pLanNetInfo);

	return;
}

void rtk_process_port_mapping_modifed(unsigned int diff_itfgroup)
{
	int i , k = 0;
	char filename[64], line_buffer[256] = {0};
	unsigned char mac_str[MAC_ADDR_STRING_LEN] = {0};
	FILE *fp;
	char *pchar;

	//eth-lan
	for(i = PMAP_ETH0_SW0; i < PMAP_WLAN0 && i < ELANVIF_NUM; ++i)
	{
		if(BIT_IS_SET(diff_itfgroup, i))
		{						
			rtk_process_port_map_by_ifname((char *)ELANVIF[i]);
		}
	}

	//wlan-dev	
	for(i = PMAP_WLAN0; i <= PMAP_WLAN1_VAP_END; ++i)
	{
		if(BIT_IS_SET(diff_itfgroup, i))
		{		
			rtk_process_port_map_by_ifname((char *)wlan[i-PMAP_WLAN0]);
		}
	}

	return;
}

int do_web_change_process(int argc, char *argv[])
{
	int pid, shmid, wan_entry_idx = -1;
	int32_t i, totalEntry, wan_mark, wan_mask = 0;
	char *viraddr; 
	char lan_if[IFNAMSIZ] = {0}, wan_if[IFNAMSIZ] = {0};
	uint32_t diff_itfgroup;
	MIB_CE_ATM_VC_T temp_Entry;
	unsigned char mac_tmp[MAC_ADDR_STRING_LEN];

	if(strcmp(argv[1], "write_dynamic_file") == 0){

		writeConWanInfo();
		return 1;

	}else if(strcmp(argv[1], "write_portmap_file") == 0){

		writePortMapInfo();
		return 1;

	}else if(strcmp(argv[1], "delete_unexist_save_info") == 0){

		deleteUnexistStaSaveInfo();
		return 1;
	}else if(strcmp(argv[1], "dy_to_enable") == 0 || strcmp(argv[1], "dy_mod_weight") == 0 || strcmp(argv[1], "type_to_share") == 0){
		rtk_process_rules_when_wan_connect();

	}else if(strcmp(argv[1], "dy_to_disable") == 0){

		rtk_flush_dynamic_firewall();  //just flush firewall rules

		//flush all wan con info
		totalEntry = mib_chain_total(MIB_ATM_VC_TBL);
		for(i = 0; i < totalEntry; ++i)
		{
			if(mib_chain_get(MIB_ATM_VC_TBL, i, (void*)&temp_Entry))
			{
				if(!temp_Entry.enable)
					continue;

				rtk_net_get_wan_policy_route_mark(&temp_Entry, &wan_mark, &wan_mask);
				rtk_update_load_balance_info(0,i,0,0,wan_mark,2,0);
			}
		}
		return 1;
		
	}else if(strcmp(argv[1], "add_static") == 0){
		strncpy(mac_tmp, argv[2], MAC_ADDR_STRING_LEN);

		rtk_get_intfname_by_mac(lan_if, mac_tmp);
		rtk_set_load_balance_mac_iptables(lan_if, mac_tmp , 0);
		


	}else if(strcmp(argv[1], "del_static") == 0){
		strncpy(mac_tmp, argv[2], MAC_ADDR_STRING_LEN);

		rtk_get_intfname_by_mac(lan_if, mac_tmp);	
		rtk_set_load_balance_mac_iptables(lan_if, mac_tmp , 1);

	}else if(strcmp(argv[1], "type_to_private") == 0){
		strncpy(wan_if, argv[2], IFNAMSIZ);

		if(rtk_get_wan_mark_by_wanname(wan_if, &wan_mark)) 			
			rtk_process_rules_when_wan_link_down(wan_mark);

	}else if(strcmp(argv[1], "port_map_change") == 0){
		diff_itfgroup = atoi(argv[2]);

		rtk_process_port_mapping_modifed(diff_itfgroup);
		
	}
		
	rtk_distribute_global_load_balance();
	return 1;
}

#endif

#if defined(CONFIG_USER_WAN_PORT_AUTO_SELECTION) 
static int check_is_probe_interface(char *ifname)
{
	if (ifname == NULL)
		return 0;
	
	if (strncmp(ifname, PROBEIF, strlen(PROBEIF)) == 0)
		return 1;

	if (strncmp(ifname, ALIASNAME_PPP, strlen(ALIASNAME_PPP)) == 0) {	
		int index;
		char eth_ifname[IFNAMSIZ] = {0};
		MIB_CE_ATM_VC_T entry;

		if (getWanEntrybyIfname(ifname, &entry, &index) >= 0) {
			ifGetName(PHY_INTF(entry.ifIndex), eth_ifname, IFNAMSIZ);

			if (strncmp(eth_ifname, PROBEIF, strlen(PROBEIF)) == 0)
				return 1;
		}
	}

	return 0;
}
#endif

int ip_change_dependency(char *ifname, struct in_addr *new_ip, unsigned char mask_len, struct in_addr *ifa_local, int msg_type, struct ifa_cacheinfo *ifa_cache)
{
	int entry_index = 0;
	int ret;
	MIB_CE_ATM_VC_T vc_entry = {0};
	int my_pid;
	int enable=0;
	int dnsmasq_pid=-1;
	int dhcrelay_pid;
#ifdef CONFIG_IPV6
#if defined(CONFIG_IPV6_SIT_6RD) || defined(CONFIG_IPV6_SIT)
	unsigned char value[128];
	unsigned char 	Ipv6AddrStr[INET6_ADDRSTRLEN], RemoteIpv6AddrStr[INET6_ADDRSTRLEN];
	unsigned char ipAddrStr[INET_ADDRSTRLEN], remoteIpAddr[INET_ADDRSTRLEN];
#endif
#endif

	if (ifname == NULL) {
		return 0;
	}
#if defined(CONFIG_SECONDARY_IP)
	if(ifname && strchr(ifname, ':'))
	{
		return 0;
	}
	if(!strcmp(ifname, BRIF))
		rtk_set_secondary_ip();
#endif

#if defined(CONFIG_CMCC) 
	if(0 == strcmp(ifname, BRIF)){
#if defined(INETD_BIND_IP)
		//update inetd bind IP when br0 ip change
		update_inetd_conf();
#endif
	}
#endif

	if (strstr(ifname, "br") || strstr(ifname, "eth0."))
		set_ipv4_lan_policy_route(ifname, new_ip, mask_len, 1);


#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN) 
	// when wan dev get IP,check lan port to do load balance , to avoid lan port has been up before wan connect	
	if(rtk_get_dynamic_load_balance_enable() != 0)
	{	
		if(ifname &&((strncmp(ifname, ALIASNAME_MWNAS, strlen(ALIASNAME_MWNAS)) == 0)
			||(strncmp(ifname, ALIASNAME_PPP, strlen(ALIASNAME_PPP)) == 0)) 
			&& new_ip && ((in_addr_t)new_ip->s_addr!=0)) 
		{	
			rtk_process_rules_when_wan_connect();
			rtk_distribute_global_load_balance();
		}
	}
#endif
#ifdef CONFIG_USER_RTK_BRIDGE_MODE
    trigger_lan_device_reconnect(ifname, new_ip);
#endif

#ifdef CONFIG_USER_CTCAPD
	send_wan_ip_change_event(ifname, new_ip);
#endif
#if defined(CONFIG_USER_VXLAN)
	if (strstr(ifname,"vxlan")) {
		addVxLAN_for_dhcp(ifname);
	}
#endif

#if defined(CONFIG_E8B)
#if defined(_PRMT_X_CT_COM_IPoEDiagnostics_) || defined(_PRMT_X_CMCC_IPOEDIAGNOSTICS_)
	int idx = 0, totalNum = 0, is_simuEntry = 0;
	unsigned int major = 0, minor = 0, simu = 0;
	char real_ifname[16] = {0}, simu_ifname[16] = {0};
	MIB_CE_ATM_VC_T simuEntry;

	if (ifname && sscanf(ifname, "nas%u_%u_%u", &major, &minor, &simu) == 3)
	{
		sprintf(real_ifname, "nas%u_%u", major, minor);
		totalNum = mib_chain_total(MIB_SIMU_ATM_VC_TBL);
		for (idx = 0; idx < totalNum; idx++)
		{
			if (!mib_chain_get(MIB_SIMU_ATM_VC_TBL, idx, (void *)&simuEntry))
				continue;

			ifGetName(PHY_INTF(simuEntry.ifIndex), simu_ifname, sizeof(simu_ifname));

			if (strcmp(simu_ifname, real_ifname) == 0)
			{
				is_simuEntry = 1;
				set_ipv4_policy_route(&simuEntry, 4);
				break;
			}
		}
	}

	if (is_simuEntry == 0)
#endif
	{
		check_and_update_default_route(ifname, IPVER_IPV4, 1);
	}
#endif
#ifdef CONFIG_00R0
	{
		handle_route_v4(ifname);
	}
#endif

#ifdef CONFIG_USER_DHCPCLIENT_MODE
#endif
	va_cmd(IPTABLES, 8, 1, (char *)FW_DEL, (char *)FW_FORWARD, "-i", LANIF, "-o", ifname, "-j", (char *)FW_DROP);
#ifdef CONFIG_E8B
	check_staticRoute_change(ifname);
#ifdef CONFIG_IPV6
	check_IPv6_staticRoute_change(ifname);
#endif
#endif
#ifdef CONFIG_USER_PPTP_CLIENT_PPTP
	mib_get(MIB_PPTP_ENABLE, (void *)&enable);
	if(enable){
		if(!strcmp(ifname,"ppp9") || !strcmp(ifname,"ppp10")){
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
			//flush dnsmasq cache
			dnsmasq_pid = read_pid((char*)DNSRELAYPID);
			//AUG_PRT("%s pptp new addr vpn_count=%d, dnsmasq_pid=%d\n",ifname,vpn_count,dnsmasq_pid);
			if(dnsmasq_pid > 0)
				kill(dnsmasq_pid, SIGHUP);
#endif
		}
	}
#endif /*CONFIG_USER_PPTP_CLIENT_PPTP*/
#ifdef CONFIG_USER_L2TPD_L2TPD
	mib_get(MIB_L2TP_ENABLE, (void *)&enable);
	if(enable){
		if(!strcmp(ifname,"ppp11") || !strcmp(ifname,"ppp12")){
			//flush dnsmasq cache
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
			dnsmasq_pid = read_pid((char*)DNSRELAYPID);
			//AUG_PRT("%s pptp new addr vpn_count=%d, dnsmasq_pid=%d\n",ifname,vpn_count,dnsmasq_pid);
			if(dnsmasq_pid > 0)
				kill(dnsmasq_pid, SIGHUP);
#endif
		}
	}
#endif /*CONFIG_USER_L2TPD_L2TPD*/
#if defined(CONFIG_USER_VXLAN)
	addVxLAN_for_interface(ifname);
#endif
	
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
#if defined(CONFIG_YUEME) || defined(CONFIG_CU_BASEON_YUEME)
	//VPN connection don't need to restart dnsmasq, ppp9,ppp10 for PPTP, ppp11,ppp12 for L2TP
	if((strcmp(ifname,"ppp9")==0)  ||
	   (strcmp(ifname,"ppp10")==0) ||
	   (strcmp(ifname,"ppp11")==0) ||
	   (strcmp(ifname,"ppp12")==0) )
	{
		printf("ifname=%s, don't need to restart dnsmasq\n",ifname);
	}
	else{
        	restart_dnsrelay_ex(ifname, 0);
		sleep(1);
	}
#else
	restart_dnsrelay_ex(ifname, 0);
	sleep(1);
#endif
#endif
#ifdef CONFIG_USER_DNS_RELAY_PROXY
	restart_dhcpd_check_for_landns(ifname, new_ip);

#endif

	char cmd[100]={0};
	sprintf(cmd,"echo 1 > %s_%s",SYSTEMD_DNS_READY, ifname);
	system(cmd);
	
	// update igmpproxy interface info.
	ret = getATM_VC_ENTRY_byName(ifname, &vc_entry, &entry_index);
	if (ret!=0) return 0;
	if (!vc_entry.enable) return 0;
#ifdef CONFIG_USER_PPPD
	if(vc_entry.cmode == CHANNEL_MODE_PPPOE)
	{
#ifndef CONFIG_00R0
#ifdef CONFIG_USER_IGMPPROXY
#ifdef CONFIG_IGMPPROXY_MULTIWAN
		if (setting_Igmproxy() == -1)
		{
			printf("start IGMP proxy failed !\n");
			ret = -1;
		}
#else
		if (startIgmproxy() == -1)
		{
			printf("start IGMP proxy failed !\n");
			ret = -1;
		}
#endif // of CONFIG_IGMPPROXY_MULTIWAN
#endif // of CONFIG_USER_IGMPPROXY
#endif //CONFIG_00R0
	}
#endif
	update_igmp_vif(&vc_entry);

#ifdef CONFIG_USER_DDNS
	do_ddnsc(ifname, RTM_NEWADDR, IPVER_IPV4_IPV6);
#endif

#if defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_AWIFI_SUPPORT)
	if( msg_type == RTM_NEWADDR){
		rtk_wan_aWiFi_start(vc_entry.ifIndex);
	}
#endif

#ifdef CONFIG_NET_IPGRE
	gre_take_effect(0);
#endif

#ifdef SUPPORT_FON_GRE
	do_FonGRE(ifname, msg_type);
#endif

#if defined(CONFIG_XFRM)
#if defined(CONFIG_USER_STRONGSWAN)
	ipsec_strongswan_take_effect();
#endif
#endif

// Mason Yu. kick dhcrelay to sync the interface
#ifdef COMBINE_DHCPD_DHCRELAY
	dhcrelay_pid = read_pid("/var/run/udhcpd.pid");
#else
	dhcrelay_pid = read_pid("/var/run/dhcrelay.pid");
#endif
	if (dhcrelay_pid > 0) {
		//printf("systemd: kick dhcrelay to sync the interface\n");		
		kill(dhcrelay_pid, SIGUSR2);
	}
	
#if defined(CONFIG_TR142_MODULE) && defined(CONFIG_GPON_FEATURE)
	if(vc_entry.omci_configured == 1)
	{	
		PON_OMCI_CMD_T msg;
		if_info_t *dhcpInfo;
		struct in_addr addr_tmp;
		FILE *fp = NULL;
		char buf[100], buf2[50];
		
		memset(&msg, 0, sizeof(PON_OMCI_CMD_T));
		dhcpInfo = (if_info_t *)msg.value;
		msg.cmd = PON_OMCI_CMD_IPHOST_DHCP_SET;
		
		/*Return WAN ip get by DHCP to OLT*/
		//Enable DHCP
		if(vc_entry.ipDhcp==DHCP_CLIENT) 
			dhcpInfo->if_is_DHCP_B = TRUE;

		//IPHost's Entity Id 
		dhcpInfo->if_id = vc_entry.omci_if_id;

		// IP and netmask of DHCP
		dhcpInfo->ip_addr.ipv4_addr = new_ip->s_addr;

		if(vc_entry.ipDhcp==DHCP_CLIENT)
		{
			if(getInAddr(ifname, SUBNET_MASK, (void *)&addr_tmp))
				dhcpInfo->mask_addr.ipv4_mask_addr = addr_tmp.s_addr;
		
			sprintf(buf, "/var/udhcpc/router.%s", ifname);
			if((fp = fopen(buf, "r")))
			{
				if(fscanf(fp, "%s", buf) && inet_pton(AF_INET, buf, &(addr_tmp.s_addr)))
				{	
					dhcpInfo->gateway_addr.ipv4_gateway_addr = addr_tmp.s_addr;
				}
				fclose(fp);
			}
			
			sprintf(buf, "%s.%s", DNS_RESOLV, ifname);
			if((fp = fopen(buf, "r")))
			{
				if(fgets(buf, sizeof(buf)-1, fp) &&
					sscanf(buf, "%[^@]@%*s", buf2) && 
					inet_pton(AF_INET, buf2, &(addr_tmp.s_addr)))
				{	
					dhcpInfo->primary_dns_addr.ipv4_primary_dns_addr = addr_tmp.s_addr;
				}
				
				if(fgets(buf, sizeof(buf)-1, fp) &&
					sscanf(buf, "%[^@]@%*s", buf2) && 
					inet_pton(AF_INET, buf2, &(addr_tmp.s_addr)))
				{	
					dhcpInfo->second_dns_addr.ipv4_second_dns_addr = addr_tmp.s_addr;
				}
				fclose(fp);
			}
		}
		else{
			memcpy(&(dhcpInfo->mask_addr.ipv4_mask_addr), vc_entry.netMask, 4);
			memcpy(&(dhcpInfo->gateway_addr.ipv4_gateway_addr), vc_entry.remoteIpAddr, 4);
			memcpy(&(dhcpInfo->primary_dns_addr.ipv4_primary_dns_addr), vc_entry.v4dns1, 4);
			memcpy(&(dhcpInfo->second_dns_addr.ipv4_second_dns_addr), vc_entry.v4dns2, 4);
		}
		char ifname_tmp[IFNAMSIZ] = {0};
		unsigned char hwaddr[MAC_ADDR_LEN];
#ifdef CONFIG_RTL_MULTI_ETH_WAN
		snprintf( ifname_tmp, IFNAMSIZ, "%s%d", ALIASNAME_MWNAS, ETH_INDEX(vc_entry.ifIndex));
#else
		snprintf( ifname_tmp, IFNAMSIZ,  "%s%u", ALIASNAME_NAS, ETH_INDEX(vc_entry.ifIndex) );
#endif
		getMacAddr(ifname_tmp, hwaddr);
		memcpy(dhcpInfo->if_mac_addr, hwaddr, 6);

		ret = OMCI_SendMsg(OMCI_APPL, OMCI_CMD_MSG, OMCI_MSG_PRI_NORMAL, &msg, sizeof(PON_OMCI_CMD_T));
		if (ret!=0)
			fprintf(stderr,"OMCI send message error, return value is %d\n", ret);
	}
#endif

	//config interface source and policy route
	set_ipv4_policy_route(&vc_entry, 1);
#ifdef CONFIG_00R0
	{
		handle_route_v4(ifname);
	}
#endif

#ifdef CONFIG_USER_DHCP_SERVER
	if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
	{
		if(vc_entry.cmode != CHANNEL_MODE_PPPOE || ifa_local->s_addr != new_ip->s_addr)
		{
			unsigned char dhcpMode = 0;
			unsigned char dhcpDnsMode = 0;
			mib_get(MIB_DHCP_MODE, (void *)&dhcpMode);
			mib_get(MIB_DHCP_DNS_OPTION, (void *)&dhcpDnsMode);
			if(dhcpMode == (unsigned char)DHCPV4_LAN_SERVER && dhcpDnsMode == 2 && check_user_is_registered())
			{
				DBG(LOG_DEBUG,"Update DNS information and restart DHCP Server !!\n");
				restart_dhcp();
			}
		}

#if defined(CONFIG_YUEME) || defined(CONFIG_CU_BASEON_YUEME)
		/* Two addresses are the same means we have not get remote IP yet.*/
		if(vc_entry.cmode == CHANNEL_MODE_PPPOE && ifa_local->s_addr != new_ip->s_addr)
		{
			struct sysinfo systeminfo;
			sysinfo(&systeminfo);

			// Skip when booting and not registered
			if(systeminfo.uptime > 120 && check_user_is_registered())
				set_ctcom_alarm(CTCOM_ALARM_INET_REDIAL);

			clear_ctcom_alarm(CTCOM_ALARM_INET_DIAL_FAIL);
		}
#endif
#ifdef CONFIG_RTK_HOST_SPEEDUP
		delete_speedup_history_result();
#endif
	}
#endif

	if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
	{
		if(vc_entry.cmode == CHANNEL_MODE_PPPOE)
		{
			//if ppp not get remote address, don't light on internet LED
			if(ifa_local->s_addr != new_ip->s_addr && vc_entry.dgw)
			{
				route_internet_v4 |= (1 << entry_index);
				pppoe_internet_v4_ok |= (1 << entry_index);
				setAutoDiagResult(ERR_AUTODIAG_NONE);
#ifdef CONFIG_USER_OPENJDK8
#ifdef CONFIG_CMCC_OSGIMANAGE
				setupOsgiManage(OSGIMANAGE_DISABLED);
				setupOsgiManage(OSGIMANAGE_ENABLED);
#endif
#endif
			}
		}
		else route_internet_v4 |= (1 << entry_index);

#ifdef CONFIG_USER_OPENJDK8
#ifdef CONFIG_CMCC_OSGIMANAGE
		if(vc_entry.cmode != CHANNEL_MODE_PPPOE)
		{
			setupOsgiManage(OSGIMANAGE_DISABLED);
			setupOsgiManage(OSGIMANAGE_ENABLED);
		}
#endif
#endif
	}
	check_InternetLED();

	if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
	{
#if defined(CONFIG_E8B)
		if(vc_entry.cmode != CHANNEL_MODE_PPPOE || ifa_local->s_addr != new_ip->s_addr)
		{
			unsigned char dhcpMode = 0;
			unsigned char dhcpDnsMode = 0;
			mib_get(MIB_DHCP_MODE, (void *)&dhcpMode);
			mib_get(MIB_DHCP_DNS_OPTION, (void *)&dhcpDnsMode);
			if(dhcpMode == (unsigned char)DHCPV4_LAN_SERVER && dhcpDnsMode == 2 && check_user_is_registered())
			{
				DBG(LOG_DEBUG,"Update DNS information and restart DHCP Server !!\n");
				restart_dhcp();
			}
		}
#endif

#if defined(CONFIG_E8B) && !defined(CONFIG_CMCC)
		/* Two addresses are the same means we have not get remote IP yet.*/
		if(vc_entry.cmode == CHANNEL_MODE_PPPOE && ifa_local->s_addr != new_ip->s_addr)
		{
			struct sysinfo systeminfo;
			sysinfo(&systeminfo);
			// Skip when booting and not registered
			if(systeminfo.uptime > 120 && check_user_is_registered()){
				set_ctcom_alarm(CTCOM_ALARM_INET_REDIAL);
				syslog(LOG_ERR, "Alarm ID: %d, Re-dial PPPoE" , CTCOM_ALARM_INET_REDIAL);
			}

			clear_ctcom_alarm(CTCOM_ALARM_INET_DIAL_FAIL);
		}
#endif

#ifdef DOMAIN_BLOCKING_SUPPORT
		rtk_pppoe_prohibit_sntp_trigger_dial_on_demand(&vc_entry);
#endif

#if defined(INETD_BIND_IP)
		update_inetd_conf();
#endif

	}

#ifdef TIME_ZONE
	// kick sntpc to sync the time
	my_pid = read_pid(SNTPC_PID);
	if ( my_pid > 0) {
		kill(my_pid, SIGUSR1);
	}
#ifdef CONFIG_E8B
	else
		setupNtp(SNTP_ENABLED);
#else
	else
		startNTP();
#endif
#endif

	if(vc_entry.applicationtype & X_CT_SRV_VOICE)
	{
#if defined(CONFIG_USER_RTK_VOIP)
		// force restart RTK VOIP, because need reconnect to SIP server after the policy route finished on the interface
		// it will invoid the nf_conntrack learning error source IP when NAT enable 
		va_cmd("/bin/sh", 2, 0, "-c", "echo \"x\" > /var/run/solar_control.fifo");
#endif
	}
	
	// Start 6rd for ipv4 dhcp mode
#if defined(CONFIG_IPV6_SIT_6RD) && !defined(CONFIG_E8B)
	if(vc_entry.IpProtocol == IPVER_IPV4 && vc_entry.v6TunnelType == V6TUNNEL_6RD
		&& (vc_entry.ipDhcp == (unsigned char) DHCP_CLIENT || (vc_entry.cmode == CHANNEL_MODE_PPPOE && ifa_local->s_addr == new_ip->s_addr)) )
	{
		unsigned char Ipv6AddrStr[INET6_ADDRSTRLEN];
		unsigned char ipAddrStr[INET_ADDRSTRLEN];
		unsigned char SixrdBRv4IP[INET_ADDRSTRLEN];
		unsigned char ip6buf[48];
		char buf[128];
		int tmp_wan_mtu=0;

		printf("Start 6rd config for ipv4 dhcp/PPPoE mode\n");
	
		if( (vc_entry.SixrdPrefixLen+(32-vc_entry.SixrdIPv4MaskLen)) >64)
		{
			printf("Invalid 6RD setting, PrefixLen and IPv4 address > 64!!! Please check the setting!\n");
			//return -1;
			goto FIN_6rd;
		}
	
		inet_ntop(PF_INET, new_ip, ipAddrStr, sizeof(ipAddrStr));
		memcpy((struct in_addr *)vc_entry.ipAddr,new_ip, sizeof(new_ip));
		if (inet_ntop(PF_INET, (struct in_addr *)vc_entry.SixrdBRv4IP, SixrdBRv4IP, sizeof(SixrdBRv4IP)) == NULL ) {
			printf("Invalid 6RD setting, BRv4IP is invalid !!! Please check the setting!\n");
			goto FIN_6rd;
		}
		if (inet_ntop(PF_INET6, vc_entry.SixrdPrefix, Ipv6AddrStr, sizeof(Ipv6AddrStr)) == NULL ) {
			printf("Invalid 6RD setting, Prefix is invalid !!! Please check the setting!\n");
			goto FIN_6rd;
		}
		if (vc_entry.SixrdIPv4MaskLen > 32 || vc_entry.SixrdIPv4MaskLen < 0 ) {
			printf("Invalid 6RD setting, IPv4MaskLen is invalid !!! Please check the setting!\n");
			goto FIN_6rd;
		}
		if (vc_entry.SixrdPrefixLen > 64 || vc_entry.SixrdPrefixLen <= 0 ) {
			printf("Invalid 6RD setting, PrefixLen is invalid !!! Please check the setting!\n");
			goto FIN_6rd;
		}

		//Setup tunnel
		//(1) ip tunnel add tun6rd mode sit local 10.2.2.2 ttl 64
		printf("Add 6rd tunnel for ipv4 dhcp mode\n");
		va_cmd("/bin/ip", 9, 1, "tunnel", "add", TUN6RD_IF, "mode", "sit", "local", ipAddrStr, "ttl", "64");
	
		//(2) ip tunnel 6rd dev tun6rd 6rd-prefix 2001:db8::/32 6rd-relay_prefix 10.0.0.0/8
		printf("Setup 6rd tunnel for ipv4 dhcp mode\n");
		if(vc_entry.SixrdIPv4MaskLen)
		{
			unsigned char IPv4Mask[INET_ADDRSTRLEN];
			unsigned int relay_mask = (*(unsigned int *)(vc_entry.SixrdBRv4IP))&(0xffffffff<<(32-vc_entry.SixrdIPv4MaskLen));
			char buf2[128];
	
			inet_ntop(PF_INET,	&relay_mask,  IPv4Mask, sizeof(IPv4Mask));
			snprintf(buf, sizeof(buf), "%s/%d", Ipv6AddrStr, vc_entry.SixrdPrefixLen);
			snprintf(buf2, sizeof(buf2), "%s/%d", IPv4Mask,vc_entry.SixrdIPv4MaskLen);
			va_cmd("/bin/ip", 8, 1, "tunnel", "6rd", "dev", TUN6RD_IF, "6rd-prefix", buf, "6rd-relay_prefix",buf2);
		}
		else
		{
			snprintf(buf, sizeof(buf), "%s/%d", Ipv6AddrStr, vc_entry.SixrdPrefixLen);
			va_cmd("/bin/ip", 6, 1, "tunnel", "6rd", "dev", TUN6RD_IF, "6rd-prefix", buf);
		}
	
		//(3) ip link set tun6rd up
		printf("6rd tunnel up\n");
		va_cmd("/bin/ip", 4, 1, "link", "set", TUN6RD_IF, "up");
		setup_disable_ipv6(TUN6RD_IF,0);
		
		//IP address and Routing
		printf("Setup 6rd Address and routing\n");
	
		//(4) ip -6 addr add 2001:db8:a02:202:EUI64/32 dev tun6rd
		make6RD_prefix(&vc_entry,ip6buf,sizeof(ip6buf));
		snprintf(buf, sizeof(buf), "%s/%d", ip6buf,vc_entry.SixrdPrefixLen);
		va_cmd("/bin/ip", 6, 1, "-6", "addr", "add",  buf, "dev", TUN6RD_IF);

		if (isDefaultRouteWan(&vc_entry)) 
		{
			//(5) ip -6 route add ::/0 via ::10.1.1.1 dev tun6rd
			snprintf(buf, sizeof(buf), "::%s", SixrdBRv4IP);
			va_cmd("/bin/ip", 8, 1, "-6", "route", "add", "::/0", "via", buf, "dev", TUN6RD_IF);
		}
		
		//(6) 6rd prefix changed, need restart dhcpv6/radvd server and set ipv6 policy route for bind interface
		restartLanV6Server();
		if (vc_entry.itfGroup){
			set_ipv6_policy_route(&vc_entry,1);
		}
		setupIPv6DNS(&vc_entry);

		if (getInMTU((const char *)ifname, &tmp_wan_mtu)) {
			snprintf(buf, sizeof(buf), "%d", tmp_wan_mtu-20);	// IP Header is 20 bytes
			va_cmd("/bin/ifconfig", 3, 1, TUN6RD_IF, "mtu", buf);
		}
	}
FIN_6rd:
#endif

#ifdef CONFIG_IPV6_SIT
	//if ( vc_entry.cmode == CHANNEL_MODE_6IN4 ) {
	if(vc_entry.IpProtocol == IPVER_IPV4 && vc_entry.v6TunnelType == V6TUNNEL_6IN4
		&& (vc_entry.ipDhcp == (unsigned char) DHCP_CLIENT || vc_entry.cmode == CHANNEL_MODE_PPPOE) ) {
		printf("Start 6in4 config for dhcp/pppoe mode\n");
		memcpy((struct in_addr *)vc_entry.ipAddr, new_ip, sizeof(new_ip));
		inet_ntop(PF_INET,	(struct in_addr *)vc_entry.ipAddr, ipAddrStr, sizeof(ipAddrStr));
		inet_ntop(PF_INET,	(struct in_addr *)vc_entry.v6TunnelRv4IP, remoteIpAddr, sizeof(remoteIpAddr));
		inet_ntop(PF_INET6, (struct in6_addr *)vc_entry.Ipv6Addr, Ipv6AddrStr, sizeof(Ipv6AddrStr));
		inet_ntop(PF_INET6, (struct in6_addr *)vc_entry.RemoteIpv6Addr, RemoteIpv6AddrStr, sizeof(RemoteIpv6AddrStr));

		//Setup tunnel
		//(1) ip tunnel add tun6in4 mode sit remote 10.0.0.1 local 10.0.0.2 ttl 255
		va_cmd("/bin/ip", 11, 1, "tunnel", "add", TUN6IN4_IF, "mode", "sit", "remote", remoteIpAddr, "local", ipAddrStr, "ttl", "64");
		//(2) ip link set tun6in4 up
		va_cmd("/bin/ip", 4, 1, "link", "set", TUN6IN4_IF, "up");
		setup_disable_ipv6(TUN6IN4_IF,0);

		//(3) ip -6 addr add 2001::2/64 dev tun6in4
		snprintf(value, sizeof(value), "%s/%d", Ipv6AddrStr,vc_entry.Ipv6AddrPrefixLen);
		va_cmd("/bin/ip", 6, 1, "-6", "addr", "add",  value, "dev", TUN6IN4_IF);

		//(4) ip -6 route add default via 2001::1 dev tun6in4
		if (isDefaultRouteWan(&vc_entry)) {
			va_cmd("/bin/ip", 8, 1, "-6", "route", "add", "default", "via", RemoteIpv6AddrStr, "dev", TUN6IN4_IF);
		}

		//IPV6 static address changed, set ipv6 policy route for portmapping interface
		if (vc_entry.itfGroup){
			set_ipv6_policy_route(&vc_entry,1);
		}
		setupIPv6DNS(&vc_entry);
	}
	//if ( vc_entry.cmode == CHANNEL_MODE_6TO4 ) {
	if(vc_entry.IpProtocol == IPVER_IPV4 && vc_entry.v6TunnelType == V6TUNNEL_6TO4
		&& (vc_entry.ipDhcp == (unsigned char) DHCP_CLIENT || (vc_entry.cmode == CHANNEL_MODE_PPPOE && ifa_local->s_addr == new_ip->s_addr)) ) {
		struct in6_addr targetIp;
		int tmp_wan_mtu=0;

		inet_ntop(PF_INET, new_ip, ipAddrStr, sizeof(ipAddrStr));
		printf("***** Start 6to4 config for dhcp/pppoe mode, new_ip=%s\n", ipAddrStr);
		memcpy((struct in_addr *)vc_entry.ipAddr,new_ip, sizeof(new_ip));
		inet_ntop(PF_INET,	(struct in_addr *)vc_entry.v6TunnelRv4IP, remoteIpAddr, sizeof(remoteIpAddr));

		//Setup tunnel
		//(1) ip tunnel add tun6to4 mode sit remote any local 10.0.0.2 ttl 255
		va_cmd("/bin/ip", 11, 1, "tunnel", "add", TUN6TO4_IF, "mode", "sit", "remote", "any", "local", ipAddrStr, "ttl", "64");
		//(2) ip link set tun6to4 up
		va_cmd("/bin/ip", 4, 1, "link", "set", TUN6TO4_IF, "up");
		setup_disable_ipv6(TUN6TO4_IF,0);

		//(3) ip -6 addr add 2002:0a00:0002::1/16 dev tun6to4
		memset(&targetIp,0,sizeof(struct in6_addr));
		targetIp.s6_addr16[0] = 0x2002;
		targetIp.s6_addr[2] = vc_entry.ipAddr[0];
		targetIp.s6_addr[3] = vc_entry.ipAddr[1];
		targetIp.s6_addr[4] = vc_entry.ipAddr[2];
		targetIp.s6_addr[5] = vc_entry.ipAddr[3];
		inet_ntop(PF_INET6, &targetIp, Ipv6AddrStr, sizeof(Ipv6AddrStr));

		snprintf(value, sizeof(value), "%s1/16", Ipv6AddrStr);
		va_cmd("/bin/ip", 6, 1, "-6", "addr", "add",  value, "dev", TUN6TO4_IF);

		//(4) ip -6 route add default via ::10.0.0.1 dev tun6to4
		if (isDefaultRouteWan(&vc_entry)) {
			snprintf(value, sizeof(value), "::%s", remoteIpAddr);
			va_cmd("/bin/ip", 8, 1, "-6", "route", "add", "default", "via", value, "dev", TUN6TO4_IF);
		}

		//prefix changed, need restart dhcpv6/radvd server and set ipv6 policy route for bind interface
		restartLanV6Server();
		//IPV6 static address changed, set ipv6 policy route for portmapping interface
		if (vc_entry.itfGroup){
			set_ipv6_policy_route(&vc_entry,1);
		}
		setupIPv6DNS(&vc_entry);

		if (getInMTU((const char *)ifname, &tmp_wan_mtu)) {
			snprintf(value, sizeof(value), "%d", tmp_wan_mtu-20); // IP Header is 20 bytes
			va_cmd("/bin/ifconfig", 3, 1, TUN6TO4_IF, "mtu", value);
		}
	}
#endif

#if defined(CONFIG_IPOE_ARPING_SUPPORT)
	char gw_addr[32]={0}, arping_pid_file[64]={0}, interval_str[32], retry_str[32];
	int arping_pid=0, wait_pid=0, status=0, retry=0;

	if((vc_entry.cmode == CHANNEL_MODE_IPOE) && (vc_entry.IpProtocol & IPVER_IPV4) &&
		(vc_entry.ipDhcp == DHCP_CLIENT) && (vc_entry.ip_arp_enable != 0))
	{
		if(ifGetGatewayByWan(ifname, gw_addr)==1) {
			sprintf(arping_pid_file, "%s_%s", ARPING_IPOE_RUNFILE, ifname);
			arping_pid = read_pid((char *)arping_pid_file);

			if (arping_pid > 0){
				DBG(LOG_DEBUG,"Delete the previous unicast ping process !!\n");
				if (kill(arping_pid, SIGTERM) != 0) {
					printf("Could not kill pid '%d'", arping_pid);
				}
				while ((wait_pid = waitpid(arping_pid,&status,0)) != arping_pid) {
					if(retry>10) break;
					if (wait_pid == -1 && errno == ECHILD) {
						sleep(1);
						break;
					}
					retry++;
				}
			}
			sprintf(interval_str,"%d", vc_entry.ip_arp_echo_interval);
			sprintf(retry_str,"%d", vc_entry.ip_arp_retry);
			if(retry>10)
				printf("Could not stop arping_ipoe pid '%d' on %s!", arping_pid, ifname);
			else {
				DBG(LOG_DEBUG,"Starting unicast ping(%s) in %s !!\n", gw_addr, ifname);
				va_cmd(ARPING_IPOE, 7, 0, gw_addr, "-I", ifname, "-t", interval_str, "-r", retry_str);
			}
		}
	}
#endif

    record_wancon_timestamp(ifname, IPVER_IPV4);

#if defined(CONFIG_YUEME) && defined(CONFIG_COMMON_RT_API) && defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
	rtk_fc_ds_udp_attack_rate_limit_config();
#endif

#ifdef CONFIG_RTK_CONTROL_PACKET_PROTECTION
	rtk_qos_control_packet_protection();
#endif

#if defined(CONFIG_USER_RTK_NOSTB_IPTV)
	if (startNOSTB(ifname) == -1)
	{
		printf("start NO STB service failed !\n");
		ret=-1;
	}
#endif

	return 0;
}

int getATM_VC_ENTRY_byName(char *pIfname, MIB_CE_ATM_VC_T *pEntry, int *entry_index)
{
	unsigned int entryNum, i;
	char ifname[IFNAMSIZ];

	if(pIfname == NULL || pEntry == NULL || entry_index == NULL) {
		return -1;
	}

	if(strlen(pIfname) == 0) {
		return -1;
	} 
	
	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	for (i = 0; i < entryNum; i++) {
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)pEntry))
		{
			printf("Get chain record error!\n");
			return -1;
		}

		if (pEntry->enable == 0)
			continue;

		ifGetName(pEntry->ifIndex, ifname, sizeof(ifname));

		if(!strcmp(ifname, pIfname)) {
			break;
		}
	}

	if(i >= entryNum) {
		//printf("not find this interface!\n");
		return -1;
	}

	*entry_index = i;
	return 0;
}

int getATM_VC_ENTRY_byPHYName(char *pIfname, MIB_CE_ATM_VC_T *pEntry, int *entry_index)
{
	unsigned int entryNum, i;
	char ifname[IFNAMSIZ];

	if(pIfname == NULL || pEntry == NULL || entry_index == NULL) {
		return -1;
	}

	if(strlen(pIfname) == 0) {
		return -1;
	}

	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	for (i = 0; i < entryNum; i++) {
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)pEntry))
		{
			printf("Get chain record error!\n");
			return -1;
		}

		if (pEntry->enable == 0)
			continue;

		ifGetName(PHY_INTF(pEntry->ifIndex), ifname, sizeof(ifname));

		if(!strcmp(ifname, pIfname)) {
			break;
		}
	}

	if(i >= entryNum) {
		//printf("not find this interface!\n");
		return -1;
	}

	*entry_index = i;
	return 0;
}

#if defined(CONFIG_IPV6) 
int checkIPv6AddrIsGlobal(struct in6_addr *ip6addr)
{
	int st = ip6addr->s6_addr32[0];

	if ((st & htonl(0xE0000000)) != htonl(0x00000000) &&
			(st & htonl(0xE0000000)) != htonl(0xE0000000))
		return 0;

	return -1;
}

int checkIPv6AddrIsULA(struct in6_addr *ip6addr)
{
	int st = ip6addr->s6_addr32[0];

	if ((((ntohl(st) >> 25) & 0xFC) == 0xFC) || (((ntohl(st) >> 24) & 0xFD) == 0xFD))
		return 0;

	return -1;
}

int ipv6_change_dependency(char *ifname, struct in6_addr *ip6addr, unsigned char prefix_len, struct ifa_cacheinfo *ifa_cache)
{
	int ret=-1;
	int entry_index=0;
	MIB_CE_ATM_VC_T Entry;

	if(!ifname || !ip6addr){
		DBG(LOG_DEBUG,"Error! NULL input!\n");
		return -1;
	}
	//check is IPv6 address is Global IP
	if (checkIPv6AddrIsGlobal(ip6addr) == -1 && checkIPv6AddrIsULA(ip6addr) == -1) {
//		printf("Not Global or Unicast IPv6 address\n");
		return -1;
	}
	if(strcmp("br0",ifname)==0){
#ifdef CONFIG_IP6_NF_TARGET_NPT
		set_v6npt_config(NULL);
#endif
#ifdef CONFIG_USER_NDPPD
		ndp_proxy_clean();
		ndp_proxy_setup_conf();
		ndp_proxy_start();
#endif
#ifdef BLOCK_INVALID_SRCIP_FROM_WAN
		Block_Invalid_SrcIP_From_WAN(1);
#endif
	}

	if (strstr(ifname, "br") || strstr(ifname, "eth0."))
	{
		set_ipv6_lan_policy_route(ifname, ip6addr, prefix_len, 1);
		return 0;
	}

	//Got ATM_VC_TBL index by ifname
	ret= getATM_VC_ENTRY_byName(ifname,&Entry,&entry_index);
	if(ret!=0) return 0;
	if (!Entry.enable) return 0;
	
	if(Entry.IpProtocol==IPVER_IPV4){
		DBG(LOG_DEBUG, "%s IPv4 only, no need to handle ipv6 routing for this interface %s\n",__func__,ifname);
		return -1;
	}
	
	ret = saveIPv6Address(&Entry, entry_index, ip6addr, prefix_len, WANIF_IPV6_ADDR);
	
	//if ip change, do change. if address is new create need do change
	if(ret == 1 || ifa_cache->cstamp >= ifa_cache->tstamp) 
	{

	setup_dnsmasq(NULL); 
	
#ifndef CONFIG_USER_LAN_IPV6_SERVER_USE_LATEST_PD
	/* MIB_PREFIXINFO_DELEGATED_WANCONN == 0 is auto mode, the LAN-side will take the most-recently lease file from wan
	 * we should set MIB_PREFIXINFO_DELEGATED_WANCONN before policy route setting */
	if(Entry.applicationtype & X_CT_SRV_INTERNET){
		route_internet_v6 |= (1 << entry_index);
		/* This is for TR069 Internet WAN, when ACS doesn't set PD wan ifindex to MIB PREFIXINFO_DELEGATED_WANCONN.
		 * It will cause radvd and dhcpd6s won't generate PD when PREFIXINFO_DELEGATED_WANCONN = 0.
		 */
		unsigned int pd_prefix_wanifindex = DUMMY_IFINDEX;
		unsigned int pd_wan_ifindex = Entry.ifIndex;

		mib_get_s(MIB_PREFIXINFO_DELEGATED_WANCONN, (void *)&pd_prefix_wanifindex, sizeof(pd_prefix_wanifindex));
		if (pd_prefix_wanifindex == DUMMY_IFINDEX) /* means no wan PD to be set.*/
		{
			/* Set that WAN to default PD WAN. */
			if(!mib_set(MIB_PREFIXINFO_DELEGATED_WANCONN, (void *)&pd_wan_ifindex))
				printf("Set PREFIXINFO_DELEGATED_WANCONN failed!\n ");
		}

	}
#endif	// #ifndef CONFIG_USER_LAN_IPV6_SERVER_USE_LATEST_PD
#if defined(CONFIG_E8B)||defined(CONFIG_TELMEX_DEV)
	check_IPv6_staticRoute_change(ifname);
#endif

	set_ipv6_policy_route(&Entry, 2);

#ifdef CONFIG_IP6_NF_TARGET_NPT
	//for RFC6296 NPT feature, need reconfig proxy ndp when ip change
	if(Entry.napt_v6 == 2)
	{
		set_v6npt_config(NULL);
	}
#endif
#ifdef CONFIG_USER_NDPPD
	if (Entry.ndp_proxy == 1)
	{
		ndp_proxy_clean();
		ndp_proxy_setup_conf();
		ndp_proxy_start();
	}		
#endif

#ifdef CONFIG_USER_MLDPROXY
	update_mldproxy_vif(&Entry);
#endif

	}

	if(Entry.applicationtype & X_CT_SRV_INTERNET){
		route_internet_v6 |= (1 << entry_index);
		if(Entry.cmode == CHANNEL_MODE_PPPOE){
			setAutoDiagResult(ERR_AUTODIAG_NONE);
			pppoe_internet_v6_ok |= (1 << entry_index);
		}
	}
	check_InternetLED();
	record_wancon_timestamp(ifname, IPVER_IPV6);

	return 0;
}

int ipv6_removed_dependency(char *ifname, struct in6_addr *ip6addr, unsigned char prefix_len, struct ifa_cacheinfo *ifa_cache)
{
	int ret=-1;
	int entry_index=0;
	MIB_CE_ATM_VC_T Entry;
	
	if(!ifname || !ip6addr){
		printf("Error! NULL input!\n");
		return -1;
	}
	//check is IPv6 address is Global IP
	if (checkIPv6AddrIsGlobal(ip6addr)==-1 && checkIPv6AddrIsULA(ip6addr) == -1) {
		printf("Not Global or Unicast IPv6 address\n");
		return -1;
	}
	
	if(strcmp("br0",ifname)==0){
#ifdef CONFIG_IP6_NF_TARGET_NPT
		set_v6npt_config(NULL);
#endif
#ifdef CONFIG_USER_NDPPD
		ndp_proxy_clean();
		ndp_proxy_setup_conf();
		ndp_proxy_start();
#endif	
	}

	if (strstr(ifname, "br") || strstr(ifname, "eth0."))
	{
		set_ipv6_lan_policy_route(ifname, ip6addr, prefix_len, 0);
		return 0;
	}

	//Got ATM_VC_TBL index by ifname
	ret= getATM_VC_ENTRY_byName(ifname,&Entry,&entry_index);
	if(ret!=0) return 0;
	if (!Entry.enable) return 0;
	if(Entry.IpProtocol==IPVER_IPV4){
		printf("%s IPv4 only, no need to handle ipv6 routing for this interface %s\n",__func__,ifname);
		return -1;
	}
	
	clearIPv6Address(&Entry, entry_index, ip6addr, prefix_len, WANIF_IPV6_ADDR);
	set_ipv6_policy_route(&Entry, 2);

	if(Entry.applicationtype & X_CT_SRV_INTERNET){
		route_internet_v6 &= ~(1 << entry_index);
		if(Entry.cmode == CHANNEL_MODE_PPPOE){
			pppoe_internet_v6_ok &= ~(1 << entry_index);
			if(!pppoe_internet_v4_ok && !pppoe_internet_v6_ok)
				setAutoDiagResult(ERR_PPPOE_ACQUIRE_IP_FAIL);
		}
	}
	check_InternetLED();
	clear_wancon_timestamp(ifname, IPVER_IPV6);
	return 0;
}

int ip6_on_newaddr(char *ifname)
{
	int wan_ifIndex;
	MIB_CE_ATM_VC_Tp ret=NULL;
	MIB_CE_ATM_VC_T vc_entry = {0};
	
	wan_ifIndex = getIfIndexByName(ifname);
	if (wan_ifIndex == DUMMY_IFINDEX) return 0;
	ret = getATMVCEntryByIfIndex(wan_ifIndex, &vc_entry);
	if (ret==NULL) return 0;
	if (!vc_entry.enable) return 0;
	
	if (!(vc_entry.IpProtocol & IPVER_IPV6))
		return 0;

	/* When /proc/sys/net/ipv6/conf/inf/autoconf = 1, receive RA will trigger RTM_NEWADDR.
	   So if you want to add function at here. You should be careful that it will trigger again when receive RA. */
#ifdef DUAL_STACK_LITE
	if (vc_entry.dslite_enable && vc_entry.dslite_aftr_mode == IPV6_DSLITE_MODE_STATIC) {
		//printf("\033[1m\033[45;33m [%s:%d] ============start DS-Lite (%s:%p)===============\033[0m\n",__FUNCTION__,__LINE__, ifname, ifname);
		if (rtk_tun46_generate_static_mode_parameter(IPV6_DSLITE, ifname) == 1){		
			rtk_tun46_setup_tunnel(IPV6_DSLITE, ifname);
		}
	}
#endif

	/* When /proc/sys/net/ipv6/conf/inf/autoconf = 1, receive RA will trigger RTM_NEWADDR.
	   So if you want to add function at here. You should be careful that it will trigger again when receive RA. */
#ifdef CONFIG_USER_MAP_E
	if(vc_entry.mape_enable && vc_entry.mape_mode == IPV6_MAPE_MODE_STATIC){
		//printf("\033[1m\033[45;33m [%s:%d] ============start MAP-E (%s:%p)===============\033[0m\n",__FUNCTION__,__LINE__, ifname, ifname);
		if (rtk_tun46_generate_static_mode_parameter(IPV6_MAPE, ifname) == 1){		
			rtk_tun46_setup_tunnel(IPV6_MAPE, ifname);
		}
	}
#endif

#ifdef CONFIG_USER_MAP_T
	if(vc_entry.mapt_enable && vc_entry.mapt_mode == IPV6_MAPT_MODE_STATIC){
		//printf("\033[1m\033[45;33m [%s:%d] ============start MAP-T (%s:%p)===============\033[0m\n",__FUNCTION__,__LINE__, ifname, ifname);
		if (rtk_tun46_generate_static_mode_parameter(IPV6_MAPT, ifname) == 1){		
			rtk_tun46_setup_tunnel(IPV6_MAPT, ifname);
		}
	}
#endif
	
	return 1;
}
#endif

int checkIfaceIPExist(char * ifname)
{
	int ret=0;
	int flags, flags_found;
#ifdef CONFIG_IPV6
	int numOfIpv6;
	struct ipv6_ifaddr ip6_addr[6];
#endif	
	struct in_addr inAddr;
	char *str_ipv4;
#ifdef CONFIG_IPV6
	numOfIpv6=getifip6(ifname, IPV6_ADDR_UNICAST, ip6_addr, 6);
#endif
	flags_found = getInFlags(ifname, &flags);
	ret = getInAddr(ifname, IP_ADDR, &inAddr);
	str_ipv4 = inet_ntoa(inAddr);
	//DBG(LOG_DEBUG, "ifname %s str_ipv4 %s ret %d flags_found %d numOfIpv6 %d \n", ifname, str_ipv4, ret, flags_found, numOfIpv6);
	if((flags_found && ret==1) 
#ifdef CONFIG_IPV6
		|| numOfIpv6>0
#endif		
		){
		return 1;
	}
	return 0;

}

int ip_removed_dependency(char *ifname, struct in_addr *ipaddr, unsigned char mask_len, struct ifa_cacheinfo *ifa_cache)
{
	int entry_index = 0;
	int ret;
	MIB_CE_ATM_VC_T vc_entry = {0};

	if (ifname == NULL) {
		return 0;
	}
#if defined(CONFIG_SECONDARY_IP)
	if(ifname && strchr(ifname, ':'))
	{
		return 0;
	}
#endif
	if (strstr(ifname, "br") || strstr(ifname, "eth0."))
	{
		set_ipv4_lan_policy_route(ifname, ipaddr, mask_len, 0);
		return 0;
	}


#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
	unsigned int wan_mark;
	if(rtk_get_dynamic_load_balance_enable() != 0)
	{
		if((strncmp(ifname, ALIASNAME_MWNAS, strlen(ALIASNAME_MWNAS)) == 0)
		||(strncmp(ifname, ALIASNAME_PPP, strlen(ALIASNAME_PPP)) == 0))
		{	
			if(rtk_get_wan_mark_by_wanname(ifname, &wan_mark))				
			{
				rtk_process_rules_when_wan_link_down(wan_mark);
				rtk_distribute_global_load_balance();
			}
		}
	}
#endif

#ifdef CONFIG_USER_PPPOMODEM
        if(check_34G_status(ifname , 1 ) == 1)
                return 0;
#endif
#if defined(CONFIG_USER_VXLAN)
	delVxLAN_for_interface(ifname);
#endif

	ret= getATM_VC_ENTRY_byName(ifname,&vc_entry,&entry_index);
	if (ret!=0) return 0;
	if (!vc_entry.enable) return 0;
	
	set_ipv4_policy_route(&vc_entry, 2);

#if defined(CONFIG_E8B)
	check_and_update_default_route(ifname, IPVER_IPV4, 0);
#endif
#ifdef CONFIG_00R0
	{
		handle_route_v4(ifname);
	}
#endif
	char filename[100]={0};
	sprintf(filename,"%s_%s",SYSTEMD_DNS_READY, ifname);
	if(access(filename,0)==0){
		unlink(filename);
	}

#if defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_AWIFI_SUPPORT)
	rtk_wan_aWiFi_stop(vc_entry.ifIndex);
#endif

#if defined(CONFIG_00R0) && (defined(CONFIG_USER_DNSMASQ_DNSMASQ))
	restart_dnsrelay_ex(ifname, 0);
	sleep(1);
#endif
#ifdef TIME_ZONE
#ifndef CONFIG_E8B
		stopNTP();
		startNTP();
#endif
#endif

#ifdef CONFIG_USER_DHCP_SERVER
	if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
	{
		unsigned char dhcpMode = 0;
		unsigned char dhcpDnsMode = 0;
		mib_get(MIB_DHCP_MODE, (void *)&dhcpMode);
		mib_get(MIB_DHCP_DNS_OPTION, (void *)&dhcpDnsMode);
		if(dhcpMode == (unsigned char)DHCPV4_LAN_SERVER && dhcpDnsMode == 2 && check_user_is_registered())
		{
			DBG(LOG_DEBUG, "Update DNS information and restart DHCP Server !!\n");
			restart_dhcp();
		}
	}
#endif

#ifdef CONFIG_USER_DDNS
	do_ddnsc(ifname, RTM_DELADDR, IPVER_IPV4_IPV6);
#endif

	if(vc_entry.applicationtype & X_CT_SRV_INTERNET) {
		route_internet_v4 &= ~(1 << entry_index);
		if(vc_entry.cmode == CHANNEL_MODE_PPPOE){
			pppoe_internet_v4_ok &= ~(1 << entry_index);
			if(!pppoe_internet_v4_ok && !pppoe_internet_v6_ok)
				setAutoDiagResult(ERR_PPPOE_ACQUIRE_IP_FAIL);
		}
	}

	check_InternetLED();

#ifdef SUPPORT_FON_GRE
	do_FonGRE(ifname, RTM_DELADDR);
#endif
#if defined(CONFIG_IPOE_ARPING_SUPPORT)
	char arping_pid_file[64]={0}, arping_result_file[64]={0}, gw_filename[64]={0};
	int arping_pid=0;

	if((vc_entry.cmode == CHANNEL_MODE_IPOE) && (vc_entry.IpProtocol & IPVER_IPV4) && (vc_entry.ipDhcp == DHCP_CLIENT))
	{
		sprintf(arping_pid_file, "%s_%s", ARPING_IPOE_RUNFILE, ifname);
		arping_pid = read_pid((char *)arping_pid_file);
		if (arping_pid > 0){
			DBG(LOG_DEBUG,"Delete the unicast ping process(%s)!!\n", ifname);
			if (kill(arping_pid, SIGTERM) != 0) {
				printf("Could not kill pid '%d'", arping_pid);
			}
		}
		sprintf(arping_result_file, "%s_%s", ARPING_RESULT, ifname);
		unlink(arping_result_file);
		sprintf(gw_filename, "%s.%s", (char *)MER_GWINFO, ifname);
		unlink(gw_filename);
	}
#endif

#ifdef DOMAIN_BLOCKING_SUPPORT
	rtk_pppoe_prohibit_sntp_trigger_dial_on_demand(&vc_entry);
#endif

	clear_wancon_timestamp(ifname, IPVER_IPV4);

#if defined(CONFIG_USER_RTK_NOSTB_IPTV)
	if (startNOSTB(ifname) == -1)
	{
		printf("start NO STB service failed !\n");
		ret=-1;
	}
#endif

	return 0;
}

#ifdef CONFIG_E8B
#ifdef CONFIG_USER_CWMP_TR069
int handle_CWMP_STBBIND_Event(char *ifname, int ifi_flags)
{
	unsigned int entryNum = 0, i = 0, j = 0;
	MIB_CE_ATM_VC_T Entry;
	char eth_ifname[IFNAMSIZ] = {0};
	unsigned char InformType = 0;
	mib_get(PROVINCE_CWMP_INFORM_TYPE, &InformType);

	if (InformType == CWMP_INFORM_TYPE_ANH && SW_LAN_PORT_NUM == 2)
	{	// LAN2
		sprintf(eth_ifname, "eth0.%d", 3);
		if (strcmp(ifname, eth_ifname) == 0) {
			unsigned int vUint = 0;

			if (ifi_flags & IFF_RUNNING) {
				if (mib_get(CWMP_INFORM_USER_EVENTCODE, &vUint)) {
					if (!(vUint & EC_X_CT_COM_STBBIND)) {
						vUint = vUint | EC_X_CT_COM_STBBIND;
						mib_set(CWMP_INFORM_USER_EVENTCODE, &vUint);
						return 0;
					}
				}
			}
		}
	}
	else
	{
		char sw_portnum = (SW_PORT_NUM % 2) ? (SW_PORT_NUM - 1): SW_PORT_NUM;
		MIB_CE_PORT_BINDING_T pbEntry;
		unsigned char lan_if_map = 0;

		entryNum = mib_chain_total(MIB_ATM_VC_TBL);
		for (i = 0; i < entryNum; i++) {
			if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry)) {
				continue;
			}

			if (Entry.enable == 0)
				continue;

			if (Entry.applicationtype & X_CT_SRV_OTHER) {
				for (j = 0; j < sw_portnum; j++) {
					if (Entry.itfGroup & (1 << j)) {
						lan_if_map |= (1 << j);
						sprintf(eth_ifname, "eth0.%d", (j + 2));

						if (strcmp(ifname, eth_ifname) == 0) {
							unsigned int vUint = 0;

							if (ifi_flags & IFF_RUNNING) {
								if (mib_get(CWMP_INFORM_USER_EVENTCODE, &vUint)) {
									if (!(vUint & EC_X_CT_COM_STBBIND)) {
										vUint = vUint | EC_X_CT_COM_STBBIND;
										mib_set(CWMP_INFORM_USER_EVENTCODE, &vUint);
										return 0;
									}
								}
							}
						}
					}
				}
			}
		}

		if (InformType == CWMP_INFORM_TYPE_SH)
		{
			// Count STB via vlan binding
			for(i = 0 ; i < sw_portnum ; i++)
			{
				if(lan_if_map & (1 << i))
					continue;
				if(mib_chain_get(MIB_PORT_BINDING_TBL, i, &pbEntry) == 0)
					continue;
				if(pbEntry.pb_mode != 1)
					continue;

				sprintf(eth_ifname, "eth0.%d", (j + 2));

				if (strcmp(ifname, eth_ifname) == 0) {
					unsigned int vUint = 0;

					if (ifi_flags & IFF_RUNNING) {
						if (mib_get(CWMP_INFORM_USER_EVENTCODE, &vUint)) {
							if (!(vUint & EC_X_CT_COM_STBBIND)) {
								vUint = vUint | EC_X_CT_COM_STBBIND;
								mib_set(CWMP_INFORM_USER_EVENTCODE, &vUint);
								return 0;
							}
						}
					}
				}
			}
		}
	}
	return 0;
}
#endif
#endif

#ifdef CONFIG_NET_IPGRE
void config_gre_qos(char *ifname, int ifi_flags)
{
	MIB_GRE_T Entry;
	int i, EntryNum;

	if(ifi_flags & IFF_RUNNING) { // up and running		
		EntryNum = mib_chain_total(MIB_GRE_TBL);
		for(i=0;i<EntryNum; i++)
		{
			if(!mib_chain_get(MIB_GRE_TBL, i, (void*)&Entry)||!Entry.enable)
				continue;
			if (strcmp(ifname, GREIF[i])==0 && setQosFlag[i]==1) {
				printf("config_gre_qos: setup GRE QoS\n");
				stopDscpTag();
				setupDscpTag();
				
				stopGreQoS();				
				setupGreQoS();
				setQosFlag[i] = 0;
				//break;
				return;
			}
		}
	}
	else {
		EntryNum = mib_chain_total(MIB_GRE_TBL);
		for(i=0;i<EntryNum; i++)
		{
			if(!mib_chain_get(MIB_GRE_TBL, i, (void*)&Entry)||!Entry.enable)
				continue;
			if (strcmp(ifname, GREIF[i])==0 && setQosFlag[i]==0) {
				printf("config_gre_qos: clean GRE QoS\n");
				stopGreQoS();				
				stopDscpTag();
				setQosFlag[i] = 1;
				//break;
				return;
			}
		}
	}
	return;
}
#endif

void trigger_lan_dhcpcv4_renew(char *ifname)
{
	int i, match=0;
	unsigned char dhcp_mode=0;
	
	mib_get_s(MIB_DHCP_MODE, (void *)&dhcp_mode, sizeof(dhcp_mode));

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	char wlan_ifname[IFNAMSIZ]={0};
	unsigned char op_mode=0, rpt_enabled1=0, rpt_enabled2=0;
	op_mode=getOpMode();

	if(op_mode==BRIDGE_MODE)
	{		
		#if defined(WLAN_UNIVERSAL_REPEATER) && defined(CONFIG_USER_RTK_REPEATER_MODE)	
		//mib_get_s(MIB_REPEATER_MODE, (void *)&rpt_enabled, sizeof(rpt_enabled));
		mib_get_s(MIB_REPEATER_ENABLED1, (void *)&rpt_enabled1, sizeof(rpt_enabled1));
		mib_get_s(MIB_REPEATER_ENABLED2, (void *)&rpt_enabled2, sizeof(rpt_enabled2));
		
		#endif

		if(rpt_enabled1||rpt_enabled2)
		{
			match=rtk_wlan_is_vxd_ifname(ifname);
		}
		if(match==0)
		{
			if(strcmp(ifname, ALIASNAME_NAS0)==0)
				match=1;
		}		
	}
#endif

	if(match==0)
	{
		for(i=0;i<SW_LAN_PORT_NUM;i++)
		{			
#ifdef CONFIG_RTL_MULTI_PHY_ETH_WAN
			if (rtk_port_is_wan_logic_port(i))
				continue;
#endif
			if(strcmp(ifname, ELANRIF[i])==0)			
				break;
		}	
		if(i<SW_LAN_PORT_NUM)
			match=1;
	}
	
	if(match && dhcp_mode==DHCPV4_LAN_CLIENT)
	{				
		int dhcpc_pid=0;
		char pid_file[64]={0};
		snprintf(pid_file, sizeof(pid_file), "%s.%s", (char*)DHCPC_PID, BRIF);
		dhcpc_pid = read_pid(pid_file);
		if (dhcpc_pid > 0)
		{
			//printf("\n%s:%d send SIGUSR1 to dhcpc daemon!!! ifname=%s\n",__FUNCTION__,__LINE__,ifname);
			kill(dhcpc_pid, SIGUSR1);
		}
	}
}

#ifdef ARP_LOOP_DETECTION
void link_change_notify_to_map_checker(char *ifname)
{
	uint8_t map_state = 0;
	mib_get(MIB_MAP_CONTROLLER, (void *)&map_state);
	if((map_state == 2)&&((strncmp(ifname, ALIASNAME_ELAN_PREFIX, strlen(ALIASNAME_ELAN_PREFIX))==0)||(strncmp(ifname, ALIASNAME_NAS, strlen(ALIASNAME_NAS))==0)||(strstr(ifname, ALIASNAME_VXD))))
	{
		int map_checker_pid = 0;
		char pid_file[64] = {0};
		snprintf(pid_file, sizeof(pid_file), MAP_CHECKER_PID_FILE);
		map_checker_pid = read_pid(pid_file);
		if (map_checker_pid > 0)
		{
			kill(map_checker_pid, SIGUSR1);
		}
	}
}

void trigger_map_checker_down_vxd(char *ifname)
{
	uint8_t map_state = 0;
	mib_get(MIB_MAP_CONTROLLER, (void *)&map_state);
	if(map_state == 2)
	{
		int map_checker_pid = 0;
		char pid_file[64] = {0};
		snprintf(pid_file, sizeof(pid_file), MAP_CHECKER_PID_FILE);
		map_checker_pid = read_pid(pid_file);		
		//printf("[%s %d] map_checker_pid:%d\n",__FUNCTION__,__LINE__,map_checker_pid);
		if (map_checker_pid > 0)
		{
			kill(map_checker_pid, SIGUSR2);
		}
	}
}

#endif

#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
void send_interface_link_up_msg(char *ifname, unsigned int ifi_flags)
{
	int i, match=0;
	int client_sock;
	int enable=0;
	unsigned char send_buffer[WAN_PORT_AUTO_SELECTION_BUFFER_SIZE];

	if(!((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING)))
		return;

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	unsigned char op_mode=0;
	op_mode=getOpMode();

	if(op_mode!=GATEWAY_MODE)
		return;	
#endif

	mib_get_s(MIB_WAN_PORT_AUTO_SELECTION_ENABLE, (void *)&enable, sizeof(enable));
	if(enable==0)
		return;	
	
	for(i=0;i<SW_LAN_PORT_NUM;i++)
	{
		if(strcmp(ifname, ELANRIF[i])==0)
			break;
	}	
	if(i<SW_LAN_PORT_NUM)
		match=1;

	if(match==0 && strcmp(ifname, ALIASNAME_NAS0)==0)
		match=1;

	if(match)
	{
		client_sock=rtk_create_unix_domain_socket(0, (const char *)WAN_PORT_AUTO_SELECTION_USOCKET, 0);
		if(client_sock<0)
			return;

		memset(send_buffer, 0, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE);
		snprintf(send_buffer, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE, "%s link up", ifname);

		send(client_sock, send_buffer, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE, 0);

		close(client_sock);		
	}
	return;
}
#endif


void link_change_dependency(char *ifname, unsigned int ifi_flags)
{
	int entry_index = 0;
	int ret;
	MIB_CE_ATM_VC_T vc_entry = {0};
	char sVal[32];
	int dhcpc_pid;
	int internet_on = 0;
	char cmd[256] = {0};
#if defined(CONFIG_IPV6)
	int numOfIpv6, i;
	struct ipv6_ifaddr ip6_addr[6];
	char str_ip6[INET6_ADDRSTRLEN];
#endif
	char buf[256] = {0};
#ifdef CONFIG_ATM_REALTEK
#if defined(AUTO_PVC_SEARCH_TR068_OAMPING) || defined(AUTO_PVC_SEARCH_PURE_OAMPING) || defined(AUTO_PVC_SEARCH_AUTOHUNT)
	static int do_AutoSearchPVC = 0;
#endif
#endif

#ifdef YUEME_4_0_SPEC
	update_approute(ifname, ifi_flags);
#endif

#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION	
	send_interface_link_up_msg(ifname, ifi_flags);
#endif
#ifdef CONFIG_USER_CTCAPD
	send_wan_port_status_event(ifname, ifi_flags);
#endif
	trigger_lan_dhcpcv4_renew(ifname);		

#ifdef ARP_LOOP_DETECTION
	//printf("[===%s %d]===,link change on :%s,send SIGUSER1 to map_checker\n",__FUNCTION__,__LINE__,ifname);
	link_change_notify_to_map_checker(ifname);
#endif

#ifdef CONFIG_NET_IPGRE
	config_gre_qos(ifname, ifi_flags);
#endif
	
#ifdef CONFIG_E8B
#ifdef CONFIG_USER_CWMP_TR069
	unsigned char InformType = 0;
	mib_get(PROVINCE_CWMP_INFORM_TYPE, &InformType);

	if ((InformType == CWMP_INFORM_TYPE_GUD) || (InformType == CWMP_INFORM_TYPE_JSU) || (InformType == CWMP_INFORM_TYPE_ANH)) {
		handle_CWMP_STBBIND_Event(ifname, ifi_flags);
	}
#endif
#endif

#if defined(CONFIG_00R0) && defined(USER_WEB_WIZARD)
	int redirect_chain_added = 0;
	FILE *fp = NULL;

	if ((fp = fopen("/tmp/WebRedirectChain", "r"))) {
		redirect_chain_added = 1;
		fclose(fp);
	}
	else
		redirect_chain_added = 0;

	if (redirect_chain_added == 1) {
		unsigned char webwizard_flag = 0;
		if (mib_get(MIB_USER_WEB_WIZARD_FLAG, (void *)&webwizard_flag)) {
			if (webwizard_flag == 1) {
				if (wizard_flag_rule_setup == 0) { // setup rules once
					setup_dnsmasq(NULL);
					configWizardRedirect(1);
					wizard_flag_rule_setup = 1;
				}
			}
			else {
				int isConnect = 0;
				int state;
				state = getGponONUState();
				if (state > GPON_STATE_O1) {
					isConnect = 1;	
				}

				if (pon_isConnect != isConnect) {
					unsigned char redirectTroubleWizard;
					redirectTroubleWizard = 1;
					mib_set(RS_WEB_WIZARD_REDIRECTTROUBLEWIZARD, &redirectTroubleWizard);

					if (isConnect == 0 && get_internet_status()) {
						setup_dnsmasq(NULL);
						configWizardRedirect(1);
					}
					else if (isConnect == 1) {
						setup_dnsmasq(NULL);
						configWizardRedirect(0);
					}

					pon_isConnect = isConnect;
				}
			}
		}
	}
#endif

#if defined( CONFIG_TRUE) &&defined(CONFIG_USER_DDNS)	
	if (!strcmp(ifname, ALIASNAME_NAS0))	
	{	
		if((ifi_flags & IFF_RUNNING)==0) 	
		{			
			remove_ddns_status();			
		}

		if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
		{
			restart_ddns();
		}
	}
#endif

	if(!(ifi_flags & (IFF_UP | IFF_RUNNING)))
	{
#ifdef CONFIG_USER_PPPOMODEM
		if(check_34G_status(ifname , 2 ) == 1)
                	return ;
#endif
	/* 20200616: if MERgwV6.### is not removed, then default route will be lost in policy route table */
		sprintf(cmd, "%s.%s", (char *)MER_GWINFO_V6, ifname);
		if (access(cmd, F_OK) == 0) unlink(cmd);
			return ;

	}
	
	if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
	{ // up and running
#ifdef CONFIG_ATM_REALTEK
#if defined(AUTO_PVC_SEARCH_TR068_OAMPING) || defined(AUTO_PVC_SEARCH_PURE_OAMPING) || defined(AUTO_PVC_SEARCH_AUTOHUNT)
		if( do_AutoSearchPVC == 0 && strcmp(ifname,"atm0")==0){
			if (-1 != startAutoSearchPVC()) {
				do_AutoSearchPVC = 1;
			}
		}
#endif
#endif

		#if defined(CONFIG_USER_IP_QOS)
		if((strcmp(ifname,"ptm0")==0 || strcmp(ifname,"atm0")==0)){
			take_qos_effect(); // sync DSL link rate
			//printf("\n====\n====\n[Link Change Dependency]\nifname=%s\n====\nifi_flags=%d\n====\n",ifname,ifi_flags);
		}
		#endif
		#ifdef CONFIG_RPS
		// update rps
		system("sh /etc/scripts/rps.sh on");
		#endif
	}

	ret = getATM_VC_ENTRY_byName(ifname, &vc_entry, &entry_index);
	if (ret!=0) {
		DBG(LOG_DEBUG, "Get VC entry fail!\n");
		check_and_start_PPP_byPHYName(ifname, ifi_flags);
		return ;
	}
	if (!vc_entry.enable){ DBG(LOG_DEBUG, "The WAN is disabled! \n"); }
	update_igmp(&vc_entry);

	if (!rtk_wan_is_link_status_change(ifname, ifi_flags))
		return;
	rtk_wan_log_link_status(ifname, ifi_flags);

#ifdef CONFIG_TRUE
#if defined(CONFIG_IPV6) &&(defined(CONFIG_USER_RADVD)||defined(CONFIG_USER_DHCP_ISC))
	if(vc_entry.IpProtocol & IPVER_IPV6)
	{
		if((ifi_flags& IFF_RUNNING)==0)
		{
			va_cmd("/bin/sysconf", 4, 1, "send_unix_sock_message", SYSTEMD_USOCK_SERVER, "do_rm_ipv6_config",ifname);
		}
	}
#endif
#endif

	if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
	{
#ifdef CONFIG_SUPPORT_AUTO_DIAG
		//link up.
		int autobrg_fifo_fd;
		char buff[32];
        MIB_CE_ATM_VC_T Entry;
        int i,entryNum;
        char ifname_simu[IFNAMSIZ];
        int found = 0;
        int brgdev = 0;

        entryNum = mib_chain_total(MIB_SIMU_ATM_VC_TBL);
        for (i=0; i<entryNum; i++) 
        {
            if(mib_chain_get(MIB_SIMU_ATM_VC_TBL, i, &Entry))
                continue;
            ifGetName(PHY_INTF(Entry.ifIndex), ifname_simu, sizeof(ifname_simu));
            if(!strncmp(ifname, ifname_simu, 4))
            {
                found = 1;
                break;
            }
        }

        if(!found)
        {
            //skip simulation device.
            entryNum = mib_chain_total(MIB_ATM_VC_TBL);
            for (i=0; i<entryNum; i++) 
            {
                if(mib_chain_get(MIB_ATM_VC_TBL, i, &Entry))
                    continue;
                if(Entry.cmode == CHANNEL_MODE_BRIDGE)
                {
                    ifGetName(Entry.ifIndex, ifname_simu, sizeof(ifname_simu));
                    if(!strncmp(ifname, ifname_simu, 6))
                    {
                        brgdev = 1;
                        break;
                    }
                }
            }
        }

        if(brgdev == 1)
        {
            //only when bridge wan up, we need to restart autoSimu.
            //printf("[%s %d]ifname=%s. ifi_flags=0x%x.\n", __func__, __LINE__, ifname, ifi_flags);
    		autobrg_fifo_fd = open("/tmp/autoBridgePPP_fifo", O_WRONLY|O_NONBLOCK);
    		if(autobrg_fifo_fd != -1)
    		{
    			snprintf(buff, 32, "restart");
    			write(autobrg_fifo_fd, buff, sizeof(buff));
    			close(autobrg_fifo_fd);
    		}
    		else
    		{
    			DBG(LOG_DEBUG,"%s is up, but no autobridge_fifo\n", ifname);
    		}
        }
#ifdef CONFIG_USER_LAN_BANDWIDTH_CONTROL
		init_maxBandwidth();
		clear_maxBandwidth();
		apply_maxBandwidth();
#endif
#endif  // #ifdef CONFIG_SUPPORT_AUTO_DIAG

		update_interface_uptime(ifname);
#if defined(CONFIG_00R0) && defined(USER_WEB_WIZARD)
		if (vc_entry.applicationtype & X_CT_SRV_TR069) {
			handle_pon_configure_complete();
		}
#endif
	}
	else
	{
		clear_wancon_timestamp(ifname, IPVER_IPV4);
		clear_wancon_timestamp(ifname, IPVER_IPV6);
		unlink_interface_uptime(ifname);
#ifdef CONFIG_USER_MLDPROXY
#ifdef EMBED
#if defined(CONFIG_MLDPROXY_MULTIWAN) || defined(CONFIG_RTL_MULTI_ETH_WAN)
		if(vc_entry.enableMLD){
			sprintf(cmd, "/bin/echo linkdown %s > /var/run/mld.fifo", ifname);
			system(cmd);
		}
#endif
#endif
#endif
	}

	switch (vc_entry.cmode) {
		case CHANNEL_MODE_IPOE:
		case CHANNEL_MODE_RT1483:
		case CHANNEL_MODE_RT1577:
			internet_on = 0;
			if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
			{
#if defined(CONFIG_IPV6)
				if (vc_entry.IpProtocol & IPVER_IPV4)
#endif
				{
					if ((DHCP_T)vc_entry.ipDhcp == DHCP_DISABLED)
					{
						startIP_v4(ifname, &vc_entry, vc_entry.cmode);
#if 0 //def NEW_PORTMAPPING
						/* ip routes are removed for this dev on link-down,
							so we have to add them back on link-up. */
						pmap_reset_ip_route(&vc_entry);
#endif
						if(vc_entry.applicationtype & X_CT_SRV_INTERNET) 
							route_internet_v4 |= (1 << entry_index);
					}
					else
					{
						// DHCP Client
						snprintf(sVal, 32, "%s.%s", (char*)DHCPC_PID, ifname);
						dhcpc_pid = read_pid((char*)sVal);
						if(dhcpc_pid > 0) kill(dhcpc_pid, SIGUSR1); // force renew
						else startIP_v4(ifname, &vc_entry, vc_entry.cmode);
					}
				}
				
#if defined(CONFIG_IPV6)
				if (vc_entry.IpProtocol & IPVER_IPV6
#ifdef CONFIG_IPV6_SIT_6RD
				|| (vc_entry.IpProtocol == IPVER_IPV4 && vc_entry.v6TunnelType == V6TUNNEL_6RD)
#endif
#ifdef CONFIG_IPV6_SIT
				|| (vc_entry.IpProtocol == IPVER_IPV4 && (vc_entry.v6TunnelType == V6TUNNEL_6IN4 || vc_entry.v6TunnelType == V6TUNNEL_6TO4))
#endif
				)
				{
					startIP_for_V6(&vc_entry);
#if defined(CONFIG_E8B)
					if (vc_entry.AddrMode & IPV6_WAN_STATIC) {	
						check_and_update_default_route(ifname, IPVER_IPV6, 1);
					}
#endif
					if((vc_entry.applicationtype & X_CT_SRV_INTERNET) && vc_entry.AddrMode==IPV6_WAN_STATIC) 
						route_internet_v6 |= (1 << entry_index);
				}
#endif
			}
			else
			{
#if defined(CONFIG_IPV6)
				if (vc_entry.IpProtocol & IPVER_IPV4)
#endif
				{
					/* add "-4" to avoid deleting ipv6 LLA with v4/v6 wan 20210609 */
					sprintf(cmd, "ip -4 addr flush dev %s", ifname);
					system(cmd);
					sprintf(cmd, "%s.%s", DNS_RESOLV, ifname);
					if (access(cmd, F_OK) == 0) unlink(cmd);
					sprintf(cmd, "%s.%s", (char *)MER_GWINFO, ifname);
					if (access(cmd, F_OK) == 0) unlink(cmd);
					snprintf(sVal, 32, "%s.%s", (char*)DHCPC_PID, ifname);
					dhcpc_pid = read_pid((char*)sVal);
					if(dhcpc_pid > 0) kill(dhcpc_pid, SIGUSR2); // force release
					if(vc_entry.applicationtype & X_CT_SRV_INTERNET) 
						route_internet_v4 &= ~(1 << entry_index);
					
					sprintf(cmd, "/bin/ip -4 route del default dev %s", ifname);
					system(cmd);
					
					//set_ipv4_policy_route(&vc_entry, 0);
				}
#if defined(CONFIG_IPV6)
				if (vc_entry.IpProtocol & IPVER_IPV6)
				{
					stopIP_PPP_for_V6(&vc_entry);

					if(vc_entry.AddrMode!=IPV6_WAN_STATIC){
						sprintf(cmd, "%s.%s", DNS6_RESOLV, ifname);
						if (access(cmd, F_OK) == 0) unlink(cmd);
					}
					//Alan, remove each global IPv6 Address at this WAN intf
					numOfIpv6=getifip6(ifname, IPV6_ADDR_UNICAST, ip6_addr, 6);
					for(i=0; i < numOfIpv6; i++){
						inet_ntop(PF_INET6, &ip6_addr[i].addr, str_ip6, INET6_ADDRSTRLEN);
						sprintf(cmd, "ifconfig %s del %s/%d", ifname, str_ip6, ip6_addr[i].prefix_len);
						system(cmd);
					}
					if((vc_entry.applicationtype & X_CT_SRV_INTERNET) && vc_entry.AddrMode==IPV6_WAN_STATIC) 
						route_internet_v6 &= ~(1 << entry_index);
					
					sprintf(cmd, "%s.%s", (char *)MER_GWINFO_V6, ifname);
					if (access(cmd, F_OK) == 0) unlink(cmd);
					sprintf(cmd, "/bin/ip -6 route del default dev %s", ifname);
					system(cmd);

					//set_ipv6_policy_route(&vc_entry, 0);
				}
#endif
			}
			break;
		case CHANNEL_MODE_PPPOE:
		case CHANNEL_MODE_PPPOA:
#ifdef CONFIG_IPV6
			if (vc_entry.IpProtocol & IPVER_IPV6) {
#ifdef ROUTING
				DBG(LOG_DEBUG, "Reset IPv6 Static Route.\n");
				/* When interface IP reset, the static route will also be reseted. */
				deleteV6StaticRoute();
				addStaticV6Route();
#endif
			}
#endif
			break;
		case BRIDGE_ETHERNET:
			if((ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING))
			{
				if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
				{
					bridge_internet |= (1 << entry_index);
				}
			}
			else
			{
				if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
				{
					bridge_internet &= ~(1 << entry_index);
				}
			}
			break;
		default:
			break;
	}

	check_InternetLED();
}

void brport_change_dependency(char *ifname, unsigned int ifi_flags, unsigned char br_ifindex)
{
	char buf[128], brif[IFNAMSIZ]={0};
	FILE *fp = NULL;
	int state=0;
	
	sprintf(buf, "/sys/class/net/%s/brport/state", ifname);
	if(!(fp = fopen(buf, "r")))
	{
		return ;
	}
	if (fscanf(fp, "%d", &state) <= 0) {
		DBG(LOG_ERR, "[BRIDGE][%s] scanf /sys/class/net/%s/brport/state error.\n", ifname, ifname);
		fclose(fp);
		return;
	}
	fclose(fp);
	
	if_indextoname(br_ifindex, brif);
	
	DBG(LOG_INFO, "[BRIDGE][%s] %s %s %s state %s(%d)\n", brif, ifname,
		(ifi_flags & IFF_UP) ? "up" : "down",
		(ifi_flags & IFF_RUNNING) ? "running" : "not running",
		get_br_port_state_str(state), state);
	check_ifname_br_port_state(ifname, state);
}

#ifdef CONFIG_00R0
void handle_route_v4(char *ifname)
{
	int idx=0;
	int gwidx=0;
	MIB_CE_ATM_VC_T Entry;
	MIB_CE_ATM_VC_T gwEntry;
	char buf[4096];

	if(ifname[0] != '\0')
	{
		if(getWanEntrybyIfname(ifname, &Entry, &idx) == 0)
		{
			unsigned int ifIndex=0;
			mib_get_s(MIB_DEFAULT_GW_IFIDX, (void *)&ifIndex, sizeof(ifIndex));
			if (!isDefaultRouteWan(&Entry)) { 
				sprintf(buf, "/bin/ip route del default dev %s", ifname);
				printf("%s:%d buf is %s \n", __FUNCTION__, __LINE__, buf);
				va_cmd("/bin/sh", 2, 1, "-c", buf);
				//va_cmd("bin/ip", 5, 1, "route", "del", "default", "dev", ifname);
			}
			else if(isDefaultRouteWan(&Entry) && (Entry.ifIndex == ifIndex)){
				int EntryID, ret;
				MIB_CE_ATM_VC_T tmp;
				getWanEntrybyIfIndex(ifIndex, &gwEntry, &gwidx);
				ret = rtk_wan_check_Droute(CONFIGONE,&gwEntry,&idx);
				if(ret == 3){	
				/*remove, modify D route case!!!!*/
				//AUG_PRT("%s-%d EntryID=%d\n",__func__,__LINE__,EntryID);
					if (mib_chain_get(MIB_ATM_VC_TBL, idx, (void*)&tmp)!=0){
						char new_ifname[IFNAMSIZ+1];
						ifGetName(tmp.ifIndex, new_ifname, sizeof(new_ifname));
						sprintf(buf, "/bin/ip route del default dev %s", new_ifname);
						printf("%s:%d buf is %s \n", __FUNCTION__, __LINE__, buf);
						va_cmd("/bin/sh", 2, 1, "-c", buf);
						//va_cmd("bin/ip", 5, 1, "route", "del", "default", "dev", new_ifname);
					}
				}
			}
			else if(isDefaultRouteWan(&Entry) && Entry.ifIndex != ifIndex){
				char new_ifname[IFNAMSIZ+1];
				int ifi_flags=0;
				ifGetName(ifIndex, new_ifname, sizeof(new_ifname));
				printf("%s:%d new_ifname %s\n", __FUNCTION__, __LINE__, new_ifname);
				getWanEntrybyIfIndex(ifIndex, &gwEntry, &gwidx);
				if(getInFlags(new_ifname, &ifi_flags) && (ifi_flags & IFF_UP) && (ifi_flags & IFF_RUNNING)){
					//default routing wan is up
					rtk_wan_check_Droute(CONFIGONE,&gwEntry,&idx);
					sprintf(buf, "/bin/ip route del default dev %s", ifname);
					printf("%s:%d buf is %s \n", __FUNCTION__, __LINE__, buf);
					va_cmd("/bin/sh", 2, 1, "-c", buf);
					//va_cmd("bin/ip", 5, 1, "route", "del", "default", "dev", ifname);
				}
			}
		}
	}
}
#endif

#if defined(CONFIG_IPV6)
void handle_route_v6(char *ifname, char *gateway, int reset)
{
	char fname[64];
	FILE *fp = NULL;
	MIB_CE_ATM_VC_T vc_entry;
    int entry_index = 0, ret = 0;
	struct in6_addr gateway_addr;

	ret = getATM_VC_ENTRY_byName(ifname, &vc_entry, &entry_index);
	if (ret!=0) { DBG(LOG_DEBUG, "Get VC entry fail!\n"); return ; }
	if (!vc_entry.enable) return ;
	if(vc_entry.IpProtocol==IPVER_IPV4){
		DBG(LOG_DEBUG,"%s IPv4 only, no need to handle ipv6 routing for this interface %s\n",__func__,ifname);
		return ;
	}
	
	inet_pton(AF_INET6, gateway, (void *)&gateway_addr);
	
	if(reset)
	{
		/* Avoid web IPv6 gateway status dispear problem, now web get ATM_VC_TBL.RemoteIpv6Addr for gateway info. 2020/01/10 */
		//clearIPv6Address(&vc_entry, entry_index, &gateway_addr, 128, GATEWAY_IPV6_ADDR);

		// Don't reset policy route at here, release policy route rule on IP release and link down
		// set_ipv6_policy_route(&vc_entry, 0);
#if defined(CONFIG_E8B)
		check_and_update_default_route(ifname, IPVER_IPV6, 0);
#endif
	}
	else
	{
		saveIPv6Address(&vc_entry, entry_index, &gateway_addr, 128, GATEWAY_IPV6_ADDR);

		ret = 0;
		sprintf(fname, "%s.%s", (char *)MER_GWINFO_V6, ifname);
		if(access(fname, F_OK) != 0)
		{
			if ((fp = fopen(fname, "w")))
			{
				fprintf(fp, "%s", gateway);
				fclose(fp);
				ret = 1;
			}
		}
		else
		{
			char old_gateway[64] = {0};
			if ((fp = fopen(fname, "r")))
			{
				fscanf(fp, "%[^\n]", old_gateway);
				fclose(fp);
				if(strcmp(gateway, old_gateway) != 0)
				{
					unlink(fname);
					if ((fp = fopen(fname, "w")))
					{
						fprintf(fp, "%s", gateway);
						fclose(fp);
						ret = 1;
					}
				}
			}
		}
		
		if(ret)
		{
			set_ipv6_policy_route(&vc_entry, 1);
		}
		
#if defined(CONFIG_E8B)
		check_and_update_default_route(ifname, IPVER_IPV6, 1);	
#else
		//for VOIP, TR69, OTHER Type WAN need remove default route of default table
		if (!isDefaultRouteWan(&vc_entry)) { 
			va_cmd("bin/ip", 6, 1, "-6", "route", "del", "default", "dev", ifname);
		}
#endif
	}
}
#endif

#ifdef CONFIG_USER_DBUS_CTC_IGD
void send_to_ctc_igd(char *ifname, int msg_type, int ifa_family)
{
	struct ctc_igd_sys_msgbuf qbuf;
	int wan_ifIndex = getIfIndexByName(ifname);
	if(wan_ifIndex == DUMMY_IFINDEX){
		if(!strncmp(ifname, "wlan", 4))
			qbuf.arg1 = CTC_IGD_SYSTEM_WIFI_INFO;
		else
			qbuf.arg1 = CTC_IGD_SYSTEM_LAN_INFO;
	}
	else
		qbuf.arg1 = CTC_IGD_SYSTEM_WAN_INFO;
	//if(msg_type == RTM_NEWADDR || msg_type == RTM_DELADDR)
	qbuf.arg2 = ifa_family;
	memset(qbuf.mtext, '\0', sizeof(qbuf.mtext));
	strcpy(qbuf.mtext, ifname);
	send_msg_ctc_igd_server(&qbuf);
}
#endif

#ifdef _PRMT_X_CT_COM_ALARM_MONITOR_
static void check_and_alarm_lan_ports(void)
{
	int i = 0;
	int flags = 0;
	char ifname[IFNAMSIZ] = {0};
	int portSucc = 1;
	static int portStatus[CONFIG_LAN_PORT_NUM] = {0};
    char failedLan[64] = {0};
    strcat(failedLan,"不可用端口号");

	for(i = 0 ; i < CONFIG_LAN_PORT_NUM ; i++)
	{
		sprintf(ifname, "eth0.%d", i+2);
		if (getInFlags( ifname, &flags) == 1 && !(flags & IFF_UP))
		{		
#ifdef AUTO_SAVE_ALARM_CODE
            strcat(failedLan, ELANRIF[i]);
            strcat(failedLan, ",");
#endif
            set_ctcom_alarm(CTCOM_ALARM_PORT_FAILED);

			portSucc = 0;
			if(portStatus[i]==0){
				portStatus[i] = 1;				
				syslog(LOG_ERR, "Alarm ID: %d, LAN port %d unreachable.", CTCOM_ALARM_PORT_FAILED, i+1);
			}	
			//return;
		}
		else{
			portStatus[i] = 0;
		}
	}
#ifdef AUTO_SAVE_ALARM_CODE
    if(!portSucc)
    {
        auto_save_alarm_code_add(CTCOM_ALARM_PORT_FAILED, failedLan);
    }
#endif
	if(portSucc){
		clear_ctcom_alarm(CTCOM_ALARM_PORT_FAILED);
	}
}
#endif


#if (defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)) || defined(CONFIG_USER_LANNETINFO)
#define NETDEV_PORT_MAPPING "/var/dev_port_mapping"

static int check_lanlink(char *ifname)
{
	char buff[256];
	char ifname_tmp[64];
	FILE *pFD;
	int phyport = -1, phyTmp = -1;
	
	if (rtk_check_is_lan_ethernet_interface(ifname))
	{	
		if(!(pFD = fopen(NETDEV_PORT_MAPPING, "r")))
		{
			fprintf(stderr, "[%s %d]ERROR! %s\n", __func__, __LINE__, strerror(errno));
		}
		else
		{		
			while(fgets(buff,sizeof(buff),pFD)>0)
			{			
				if(strstr(buff, ifname)) {			
					sscanf(buff, "%s %d", &ifname_tmp, &phyTmp);
					if (!strcmp(ifname_tmp, ifname)) {
						phyport = phyTmp;
						break;
					}
				}
			}
			fclose(pFD);
		}

		
	}
	return phyport;
}
#endif

#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined (CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD) || defined(CONFIG_USER_PPTP_CLIENT)
int do_vpn_take_effect(char *ifname)
{
	MIB_CE_ATM_VC_T vcEntry;
	int ret, entry_idx;

	ret = getATM_VC_ENTRY_byName(ifname, &vcEntry, &entry_idx);
	if(ret != 0)
	{
		DBG(LOG_INFO, "%s not WAN inf, don't need to restart vpn!\n", ifname);
		return -1;
	}
	else
	{
		if(vcEntry.applicationtype & (X_CT_SRV_INTERNET | X_CT_SRV_OTHER))
		{
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
				//rtk_wan_vpn_set_attach_rules_all(VPN_TYPE_PPTP, VPN_AC_ALL);
				DBG(LOG_INFO, "%s up -> prepare to do pptp_take_effect!\n", ifname);
				pptp_take_effect();
#endif
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
				int mode=-1;
				mib_get_s(MIB_L2TP_MODE, (void *)&mode, sizeof(mode));
				if(mode==L2TP_MODE_LAC){
					//rtk_wan_vpn_set_attach_rules_all(VPN_TYPE_L2TP, VPN_AC_ALL);
					DBG(LOG_INFO, "%s up -> prepare to do l2tp_take_effect!\n", ifname);
					l2tp_take_effect();
				}
#ifdef CONFIG_USER_L2TPD_LNS
				l2tp_lns_take_effect();
#endif
#endif
		}
	}
}
#endif

#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
#define GROUP_RTK_WLAN_EVENT			(1<<0)
int get_wlan_event_socket(void)
{
	int event_sock_fd=0, retval;
	struct sockaddr_nl src_addr;
#ifdef CONFIG_RTK_GENERIC_NETLINK_API
	int genl_family_id = 0, genl_grp_id = 0, ret = 0;
#else
	struct sockaddr_nl dest_addr;
	struct nlmsghdr *nlh = NULL;
#endif

#ifdef CONFIG_RTK_GENERIC_NETLINK_API
	if((event_sock_fd=socket(PF_NETLINK, SOCK_RAW, NETLINK_GENERIC)) == -1)
#else
	if((event_sock_fd=socket(PF_NETLINK, SOCK_RAW, NETLINK_RTK_EVENTD)) == -1)
#endif
	{
		printf("[%s](%d)Create Netlink Event Socket Fail!\n",__FUNCTION__,__LINE__);
		return -1;
	}

	if(event_sock_fd>0)
	{
		memset(&src_addr, 0, sizeof(src_addr));
		src_addr.nl_family = AF_NETLINK;
		src_addr.nl_pid = getpid();
#if !defined(CONFIG_RTK_DEV_AP) && !defined(CONFIG_RTK_GENERIC_NETLINK_API)
		src_addr.nl_groups = GROUP_RTK_WLAN_EVENT;
#endif

		retval = bind(event_sock_fd, (struct sockaddr*)&src_addr, sizeof(src_addr));
		if(retval < 0)
		{
			printf("\n%s:%d bind event_sock_fd fail!!!\n", __FUNCTION__,__LINE__);
			close(event_sock_fd);
			return -1;
		}
	}
#ifdef CONFIG_RTK_GENERIC_NETLINK_API
	/* get genl family id from genl control family */
	genl_family_id = rtk_genlmsg_get_family_id(event_sock_fd, RTL_GENL_WLAN_EVENT);
	if (genl_family_id <= 0)
		DBG(LOG_ERR, "rtk_genlmsg_get_family_id failed for %s.\n", RTL_GENL_WLAN_EVENT);

	DBG(LOG_ERR, "get family(%s) ID[%d]\n", RTL_GENL_WLAN_EVENT, genl_family_id);

	/* get genl group id from genl control family */
	genl_grp_id = rtk_genlmsg_get_group_id(event_sock_fd, RTL_GENL_WLAN_EVENT, RTL_GENL_WLAN_EVENT_GROUP);
	if (genl_grp_id <= 0)
		DBG(LOG_ERR, "rtk_genlmsg_get_group_id failed for %s.\n", RTL_GENL_WLAN_EVENT_GROUP);

	/* Add Group into socket fd */
	if (setsockopt(event_sock_fd, SOL_NETLINK, NETLINK_ADD_MEMBERSHIP, &genl_grp_id, sizeof(genl_grp_id)) < 0) {
		DBG(LOG_ERR, "setsockopt NETLINK_ADD_MEMBERSHIP fail for group id(%d) < 0, %s\n", genl_grp_id, strerror(errno));
	}

	DBG(LOG_ERR, "get group(%s) ID[%d] for family(%s)\n", RTL_GENL_WLAN_EVENT_GROUP, genl_grp_id, RTL_GENL_WLAN_EVENT);
	ret = rtk_genlmsg_send(event_sock_fd, genl_family_id, getpid(), RTL_WLAN_INDICATE_CMD_EVENT, 1, 0,
						RTL_WLAN_INDICATE_ATTR_MSG, RTL_GENL_WLAN_EVENT, strlen(RTL_GENL_WLAN_EVENT) + 1);
	if (ret < 0)
		DBG(LOG_ERR, "rtk_genlmsg_send error! (%d)\n", ret);
#else	/* CONFIG_RTK_GENERIC_NETLINK_API */
	/*send process port id to kernel*/
	memset(&dest_addr, 0, sizeof(dest_addr));
	dest_addr.nl_family = AF_NETLINK;
	dest_addr.nl_pid = 0; /* For Linux Kernel */
	dest_addr.nl_groups = 0; /* unicast */

	nlh=(struct nlmsghdr *)malloc(NLMSG_SPACE(MAX_PAYLOAD));
	if (nlh) {
		nlh->nlmsg_len = NLMSG_SPACE(MAX_PAYLOAD);
		nlh->nlmsg_pid = getpid(); /* self pid */
		nlh->nlmsg_flags = 0;

		if(sendto(event_sock_fd, nlh, nlh->nlmsg_len, 0, (struct sockaddr *)&dest_addr, sizeof(struct sockaddr_nl))<0) {
			printf("event_sock_fd failed to send\n");
		}
		free(nlh);
	}
#endif
	return event_sock_fd;
}
#endif

int read_event(int sockint)
{
	int status;
	int ret = 0, portIdx=0;
	char buf[4096];
	struct iovec iov = { buf, sizeof buf };
	struct sockaddr_nl snl;
	struct msghdr msg = { (void *) &snl, sizeof snl, &iov, 1, NULL, 0, 0 };
	struct nlmsghdr *h;
	struct ifinfomsg *ifi;
	struct rtattr *attribute;
	struct rtattr *pre_attribute;
	int len, rtl;
	struct ifaddrmsg *ifa;
	struct ifa_cacheinfo *ifa_cache = NULL;
	struct rtattr *rth;
	struct rtattr *pre_rth;
	struct in_addr inaddr_init = {htonl(INADDR_ANY)};
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
	char fname[128]={0};
#endif
#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
	char tmp_ifname[20]={0};
	int i;
#endif
	char ifupdown_script[128]={0};
	char wait_script=0;

	status = recvmsg (sockint, &msg, 0);

	if (status < 0)
	{
		/* Socket non-blocking so bail out once we have read everything */
		if (errno == EWOULDBLOCK || errno == EAGAIN)
			return ret;

		/* Anything else is an error */
		printf ("read_netlink: Error recvmsg: %d\n", status);
		perror ("read_netlink: Error: ");
		return status;
	}

	if (status == 0)
	{
		printf ("read_netlink: EOF\n");
	}

	// We need to handle more than one message per 'recvmsg'
	for (h = (struct nlmsghdr *) buf; NLMSG_OK (h, (unsigned int) status);
	     h = NLMSG_NEXT (h, status))
	{
		char *ifname = NULL;
		unsigned int br_ifindex = 0;
		struct in_addr *ipaddr = &inaddr_init;
#ifdef CONFIG_TR142_MODULE
		struct in_addr *broadcast_addr = &inaddr_init;
#endif

		//Finish reading
		if (h->nlmsg_type == NLMSG_DONE)
			return ret;

		// Message is some kind of error
		if (h->nlmsg_type == NLMSG_ERROR)
		{
	        printf ("read_netlink: Message is an error - decode TBD\n");
	        return -1;        // Error
		}

		if (h->nlmsg_type == RTM_NEWLINK)
		{
			ifi = NLMSG_DATA (h);
			len = h->nlmsg_len - NLMSG_LENGTH(sizeof(*ifi));
			for (attribute = IFLA_RTA(ifi); RTA_OK(attribute, len); attribute = RTA_NEXT(pre_attribute, len))
			{
				switch(attribute->rta_type)
				{
					case IFLA_IFNAME:
						ifname = (char *) RTA_DATA(attribute);
						break;
					case IFLA_MASTER:
						memcpy(&br_ifindex, RTA_DATA(attribute), 4);
					default:
						break;
				}
				pre_attribute = attribute;
			}
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
			if (check_is_probe_interface(ifname))
				continue;
#endif
			
			if(ifname && (ifi->ifi_family == AF_BRIDGE)) // for bridge port status
			{
				brport_change_dependency(ifname, ifi->ifi_flags, br_ifindex);
			}
			else if(ifname && (ifi->ifi_family != AF_BRIDGE)) // link change
			{
				DBG(LOG_INFO, "[RTM_NEWLINK] %s %s %s\n", ifname,
					(ifi->ifi_flags & IFF_UP) ? "up" : "down",
					(ifi->ifi_flags & IFF_RUNNING) ? "running" : "not running");

#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
				if(wlan_event_sock == 0)
				{
					for(i = 0; i < NUM_WLAN_INTERFACE; i++)
					{
						memset(tmp_ifname,0,sizeof(tmp_ifname));
						snprintf(tmp_ifname, sizeof(tmp_ifname), WLAN_IF, i);
						if((strlen(tmp_ifname) == strlen(ifname)) && !memcmp(ifname, tmp_ifname, strlen(tmp_ifname)) && (ifi->ifi_flags & IFF_UP))
						{
								wlan_event_sock = get_wlan_event_socket();
								break;
						}
					}
				}
#endif
				if(!ifname){
					fprintf(stderr, "[%s] null interface\n", __FUNCTION__);
				}else{
					updateLinkEntry(&link_head, ifname, ifi);
					if(!(ifi->ifi_change & (IFF_UP|IFF_RUNNING))){
						DBG(LOG_INFO, "UP and RUNNING flags is not change. ignore it\n");
						continue;	// ignore this event.
					}

					if((ifi->ifi_flags & IFF_UP) && (ifi->ifi_flags & IFF_RUNNING)){
						snprintf(ifupdown_script, sizeof(ifupdown_script), "%s/if-up", IFUPDOWN_CONFIG_FOLDER);
						if (access(ifupdown_script, F_OK) != -1){
							/*  due to if-up script config initial setting of interface, such ipv6 proc file etc.
							 *	So, wait script finish to make sure initial state is right. */
							wait_script = 1;
							va_cmd(ifupdown_script, 1, wait_script, ifname);
						}else{
							DBG(LOG_INFO, "access %s failed: %s\n", ifupdown_script, strerror(errno));
						}
					}else{
						snprintf(ifupdown_script, sizeof(ifupdown_script), "%s/if-down", IFUPDOWN_CONFIG_FOLDER);
						if (access(ifupdown_script, F_OK) != -1){
							va_cmd(ifupdown_script, 1, wait_script, ifname);
						}else{
							DBG(LOG_INFO, "access %s failed: %s\n", ifupdown_script, strerror(errno));
						}
					}
				}

				#ifdef CONFIG_RTL_MULTI_PHY_ETH_WAN
				int phyport = rtk_port_get_phyport_by_ifname(ifname);
				if (phyport >= 0 && rtk_port_is_wan_phy_port(phyport))
					syslog(LOG_NOTICE, "Ethernet WAN(%s) %s\n", ifname,
							(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
				#else
				if (!strncmp(ifname, ALIASNAME_NAS0, strlen(ALIASNAME_NAS0))) {
					if (strlen(ifname) == strlen(ALIASNAME_NAS0))
						syslog(LOG_NOTICE, "Ethernet WAN(%s) %s\n", ifname,
							(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
				}
				#endif
				else if (!strncmp(ifname, ALIASNAME_PTM0, strlen(ALIASNAME_PTM0))) {
					if (strlen(ifname) == strlen(ALIASNAME_PTM0))
						syslog(LOG_NOTICE, "xDSL PTM WAN(%s) %s\n", ifname,
							(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
				}
				else
				{
#ifndef CONFIG_TELMEX_DEV
					syslog(LOG_NOTICE, "%s %s\n", ifname,
					(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
#else
					if (!strncmp(ifname, ALIASNAME_ELAN_PREFIX, strlen(ALIASNAME_ELAN_PREFIX)))
					{
						char logName[32];

						if (strlen(ifname) == 6)
						{
							snprintf(logName, 32, "LAN%d", ifname[5]-'2');
							syslog(LOG_NOTICE, "%s %s\n", logName,
								(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
						}
					}
					else
					{
						syslog(LOG_NOTICE, "%s %s\n", ifname,
							(ifi->ifi_flags & IFF_RUNNING) ? "up" : "down");
					}
#endif
				}
				link_change_dependency(ifname, ifi->ifi_flags);
#if (defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)) || defined(CONFIG_USER_LANNETINFO)
				if(((ifi->ifi_flags & IFF_UP) && !(ifi->ifi_flags & IFF_RUNNING)) && rtk_check_is_lan_ethernet_interface(ifname))
				{					
					portIdx = check_lanlink(ifname);
					if (portIdx >= 0) 
						set_lanhost_linkchange_port_status(portIdx);
				}
#endif
#if defined(WLAN_SUPPORT)
#ifdef WLAN_11AX
#ifndef WIFI5_WIFI6_COMP
				if(strstr(ifname, "wlan"))
					rtk_wlan_setup_for_driver(ifname, ifi->ifi_flags);
#endif
#endif
#endif //WLAN_SUPPORT
#ifdef _PRMT_X_CT_COM_ALARM_MONITOR_
				if (rtk_check_is_lan_ethernet_interface(ifname))
					check_and_alarm_lan_ports();
#endif
#ifdef CONFIG_USER_DBUS_CTC_IGD
				send_to_ctc_igd(ifname, RTM_NEWLINK, 0);
#endif
#ifdef CONFIG_USER_WIRED_8021X
				if(((ifi->ifi_flags & IFF_UP) && !(ifi->ifi_flags & IFF_RUNNING)))
					rtk_wired_8021x_phyport_linkdown(ifname);
#endif
#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN) //when port link up or link down,update load balance
				if(rtk_get_dynamic_load_balance_enable() != 0)
					setup_load_balance_rules_when_link_change(ifname, ifi->ifi_flags);
#endif
			}
	  	}
		else if(h->nlmsg_type == RTM_DELLINK){
			ifi = NLMSG_DATA (h);
			len = h->nlmsg_len - NLMSG_LENGTH(sizeof(*ifi));
			for (attribute = IFLA_RTA(ifi); RTA_OK(attribute, len); attribute = RTA_NEXT(pre_attribute, len))
			{
				switch(attribute->rta_type)
				{
					case IFLA_IFNAME:
						ifname = (char *) RTA_DATA(attribute);
						break;
					case IFLA_MASTER:
						memcpy(&br_ifindex, RTA_DATA(attribute), 4);
					default:
						break;
				}
				pre_attribute = attribute;
			}

			DBG(LOG_INFO, "[RTM_DELLINK] %s\n", ifname);

			deleteLinkEntry(&link_head, ifname);
		}
#if (defined(CONFIG_IPV6) && (defined(NEW_PORTMAPPING))) || defined(CONFIG_USER_AP_BRIDGE_MODE_QOS)
		else if(h->nlmsg_type == RTM_NEWROUTE
				|| h->nlmsg_type == RTM_DELROUTE)
		{
			char ifname[IFNAMSIZ] = {0};
			struct in6_addr *gateway = NULL;
			struct in6_addr *dst = NULL;
			struct in6_addr zero = {0};
			struct rtmsg *msg= NULL;
			struct rtattr *rth = NULL;
			char str_gateway[INET6_ADDRSTRLEN] = {0};
			char *retIfName = NULL;

			msg = (struct rtmsg *)NLMSG_DATA(h);

#ifdef CONFIG_00R0//iulian, add new route
			/* Add policy route for DHCP option 33/121, and RIPv2 
				 Becuase if add the split ip address such like	81.177.124.94/28,
				 The netlink event will send twice, 
				 the origin RG setting will be cleaned by second netlink
				 so need add RG at here too. IulianWu */

			if( (msg->rtm_family == AF_INET) &&
				(msg->rtm_type == RTN_UNICAST) &&
				(msg->rtm_table == RT_TABLE_MAIN) &&
				(msg->rtm_protocol == RTPROT_BOOT)) { 		
					rth = (struct rtattr *)RTM_RTA(msg);
					rtl = RTM_PAYLOAD(h);

					for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (rth,rtl))
					{
						switch(rth->rta_type)
						{
						case RTA_OIF:
							if_indextoname(*(int *)RTA_DATA(rth), ifname);
							break;
						default:
							printf( "Ignored rta_type: %d\n", rth->rta_type);
							break;
						}
					}				
		  			DBG(LOG_INFO, "[RTM_NEWROUTE] %s add policy route!\n", ifname);
					continue;
			}
#elif defined(CONFIG_USER_AP_BRIDGE_MODE_QOS)
			// 1. ioctl
			// 2. ifconfig br0 x.x.x.x -> rm default route
			if ((getOpMode() == BRIDGE_MODE) && 
			(msg->rtm_family == AF_INET) &&
			(msg->rtm_type == RTN_UNICAST) &&
			(msg->rtm_table == RT_TABLE_MAIN) &&
			((msg->rtm_protocol == RTPROT_BOOT) || (msg->rtm_protocol == RTPROT_KERNEL))) { 
				rth = (struct rtattr *)RTM_RTA(msg);
				rtl = RTM_PAYLOAD(h);

				for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth,rtl)) {
					switch (rth->rta_type) {
					case RTA_OIF:
						if_indextoname(*(int *)RTA_DATA(rth), ifname);
						//printf( "ifname: %s %d %d %d\n", ifname, h->nlmsg_type, msg->rtm_protocol, rth->rta_type);
						break;
					default:
						//printf( "Ignored rta_type: %d\n", rth->rta_type);
						//printf( "ifname: %s %d %d %d\n", ifname, h->nlmsg_type, msg->rtm_protocol, rth->rta_type);
						break;
					}
					pre_rth = rth;
				}

				if (!strcmp(ifname, BRIF)) {
					int uplink_port = rtk_get_bridge_mode_uplink_port();
					int qos_wan_port = rtk_ap_qos_get_wan_port();
				#ifdef CONFIG_RTL_MULTI_PHY_ETH_WAN
					int mib_wan_port = rtk_port_get_wan_phyMask();
				#else
					int mib_wan_port = rtk_port_get_wan_phyID();
				#endif
					printf("[%s:%d] uplink_port:%d, qos_wan_port:%d\n", __FUNCTION__, __LINE__, uplink_port, qos_wan_port);
				
					// 1. uplink port changed
					// 2. uplink port removed
					if ((uplink_port >= 0 && uplink_port != qos_wan_port)
					|| (uplink_port < 0 && qos_wan_port >= 0 && qos_wan_port != mib_wan_port)) {
						take_qos_effect();
					}
				}
				continue;
			}
#elif defined(CONFIG_CMCC)
			//printf("msg->rtm_family=%d msg->rtm_type=%d msg->rtm_table=%d msg->rtm_protocol=%d \n",msg->rtm_family,msg->rtm_type,msg->rtm_table,msg->rtm_protocol);
			if(msg->rtm_family == AF_INET
				&&msg->rtm_type == RTN_UNICAST
				&&msg->rtm_table == RT_TABLE_MAIN
				&&h->nlmsg_type == RTM_NEWROUTE
			){
				struct in_addr *v4dst = NULL;
				struct in_addr *v4gateway = NULL;
				char str_v4dst[32] = {0};
				struct in_addr itf_ip;
				struct in_addr itf_mask;
				uint32 dst_ip=0;
				uint32 itf_ipx=0;
				int metric=0;
				int idx=0;
				MIB_CE_ATM_VC_T Entry;
				int total_wans =  mib_chain_total(MIB_ATM_VC_TBL);
				rth = (struct rtattr *)RTM_RTA(msg);
				rtl = RTM_PAYLOAD(h);

				for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth, rtl))
				{
					switch(rth->rta_type)
					{
					case RTA_OIF:
						retIfName = (char *)if_indextoname(*(int *)RTA_DATA(rth), ifname);
						break;
					case RTA_GATEWAY:
						v4gateway = (struct in_addr *)RTA_DATA(rth);
						break;
					case RTA_PRIORITY:
						metric = *(int *)RTA_DATA(rth);
						break;
					case RTA_DST:
						v4dst = (struct in_addr *)RTA_DATA(rth);
						if(v4dst)
							inet_ntop(AF_INET, v4dst, str_v4dst, INET_ADDRSTRLEN);
						break;
					}
					pre_rth = rth;
				}
				printf("%s %d retIfName=%s metric=%d\n",__FUNCTION__,__LINE__,retIfName,metric);
				if(metric == 0 && getWanEntrybyIfname(ifname, &Entry, &idx) == 0)
				{
					if(Entry.applicationtype==X_CT_SRV_TR069)
					{
						getInAddr(ifname, IP_ADDR, (void *)&itf_ip);
						getInAddr(ifname, SUBNET_MASK, (void *)&itf_mask) ;
						itf_ipx=itf_ip.s_addr&itf_mask.s_addr;
						dst_ip = v4dst->s_addr;
						//printf("v4gateway=%p v4dst=%p str_v4dst=%s\n",v4gateway,v4dst,str_v4dst);
						//printf("retIfName=%s str_v4dst=%s\n",retIfName,str_v4dst);
						if(v4dst&&!v4gateway&&(itf_ipx)==dst_ip)
						{
							int idx = 0;
							int masklength = 0;

							itf_ipx = ntohl(itf_mask.s_addr);
							printf("[Koala] itf_ipx=%08x\n",itf_ipx);
							while(itf_ipx&0x80000000)
							{
								masklength++;
								//printf("%s %d itf_ipx=%08x #########################\n",__FUNCTION__,__LINE__,itf_ipx);
								itf_ipx=itf_ipx<<1;
							}
							//set route metric to avoid route conflict
							char netaddr[64]={0};
							snprintf(netaddr,64,"%s/%d",str_v4dst,masklength);
							va_cmd("/bin/route", 5, 1, "del", "-net",netaddr, "dev", ifname);
							va_cmd("/bin/route", 7, 1,  "add", "-net",netaddr, "dev", ifname,"metric","11");
						}
					}
				}
			}
#endif

			// Only handle IPv6 unicast routing in main table
			if(msg->rtm_family != AF_INET6
				|| msg->rtm_type != RTN_UNICAST
				|| msg->rtm_table != RT_TABLE_MAIN
				|| msg->rtm_protocol == RTPROT_STATIC)
				continue;

			rth = (struct rtattr *)RTM_RTA(msg);
			rtl = RTM_PAYLOAD(h);

			for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth,rtl))
			{
				switch(rth->rta_type)
				{
				case RTA_OIF:
					retIfName = (char *)if_indextoname(*(int *)RTA_DATA(rth), ifname);
					break;

				case RTA_GATEWAY:
					gateway = (struct in6_addr *)RTA_DATA(rth);
					inet_ntop(AF_INET6, gateway, str_gateway, INET6_ADDRSTRLEN);
					break;

				case RTA_DST:
					dst = (struct in6_addr *)RTA_DATA(rth);
					break;
				}
				pre_rth = rth;
			}
			
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
			if (check_is_probe_interface(ifname))
				continue;
#endif
			if(ifname[0] != '\0' && dst == NULL && gateway && retIfName!= NULL)
			{
				int reset = (h->nlmsg_type == RTM_NEWROUTE) ? 0 : 1;

				DBG(LOG_INFO, "[RTM_%sROUTE] Default Gateway %s for %s found\n", (reset)?"DEL":"NEW", str_gateway, ifname);

#if defined(CONFIG_IPV6)
				handle_route_v6(ifname, str_gateway, reset);
#endif

#ifdef CONFIG_USER_DBUS_CTC_IGD
				send_to_ctc_igd(ifname, h->nlmsg_type, AF_INET6);
#endif
			}
		}
#endif
		else if (h->nlmsg_type == RTM_NEWADDR)
		{
			struct in_addr *ifa_local = &inaddr_init;
			char str_ip[64] = {0}, str_local[64] = {0};
#ifdef CONFIG_TR142_MODULE
			char str_broadcast[64] = {0};
#endif
			ifa = (struct ifaddrmsg *) NLMSG_DATA (h);
			ifa_cache = NULL;
			
			if(ifa->ifa_family == AF_INET)
			{

				rth = IFA_RTA (ifa);
				rtl = IFA_PAYLOAD (h);
				for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth,rtl))
				{
					switch(rth->rta_type)
					{
						case IFA_ADDRESS:
							ipaddr = (struct in_addr *)RTA_DATA(rth);
							inet_ntop(AF_INET, (const void *) ipaddr, str_ip, 64);
							//printf("Address got: %s\n", inet_ntoa(*ipaddr));
							break;
						case IFA_LABEL:
							ifname = (char *)RTA_DATA(rth);
							//printf("Interface got: %s\n", ifname);
							break;
						case IFA_LOCAL:
							ifa_local = (struct in_addr *)RTA_DATA(rth);
							inet_ntop(AF_INET, (const void *) ifa_local, str_local, 64);
							break;
#ifdef CONFIG_TR142_MODULE
						case IFA_BROADCAST:
							broadcast_addr = (struct in_addr *)RTA_DATA(rth);
							inet_ntop(AF_INET, (const void *) broadcast_addr, str_broadcast, 64);
							break;
#endif
						case IFA_CACHEINFO:
							ifa_cache = (struct ifa_cacheinfo *)RTA_DATA(rth);
							break;
							
						default:
							//printf( "Ignored rta_type: %d\n", rth->rta_type);
							break;
					}
					pre_rth = rth;
				}
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
				if (check_is_probe_interface(ifname))
					continue;
#endif
				DBG(LOG_INFO, "[RTM_NEWADDR] ifname=%s, address=%s, mask=%u, ifa_local=%s\n", ifname, str_ip, ifa->ifa_prefixlen, str_local);
				if(ifa_cache){
					DBG(LOG_INFO, "[RTM_NEWADDR] ifa_prefered=%u, ifa_valid=%u, cstamp=%u, tstamp=%u\n", 
									ifa_cache->ifa_prefered, ifa_cache->ifa_valid, ifa_cache->cstamp, ifa_cache->tstamp);
				}
#ifdef CONFIG_TR142_MODULE
				PON_OMCI_CMD_T msg;
				if_info_t dhcpInfo;
				MIB_CE_ATM_VC_T vcEntry;
				int ret, entry_idx;
				struct in_addr mask;

				memset(&msg, 0, sizeof(PON_OMCI_CMD_T));
				memset(&dhcpInfo, 0, sizeof(if_info_t));

				msg.cmd = PON_OMCI_CMD_IPHOST_DHCP_SET;
				
				/*Return WAN ip get by DHCP to OLT*/
				//Enable DHCP
				dhcpInfo.if_is_DHCP_B = TRUE;

				ret = getATM_VC_ENTRY_byName(ifname, &vcEntry, &entry_idx);
				if(ret!=0)
				{
					fprintf(stderr,"Find ATM_VC_TBL interface %s Fail!\n", ifname);
				}
				else
				{
					if(vcEntry.omci_configured == 1)
					{
						//IPHost's Entity Id 
						dhcpInfo.if_id = vcEntry.omci_if_id;  

						// IP and netmask of DHCP
						dhcpInfo.ip_addr.ipv4_addr = ipaddr->s_addr;
						if (ipaddr->s_addr - (broadcast_addr->s_addr-255) <= 255)
							mask.s_addr = 0xFFFFFF00; /*255.255.255.0*/
						else if (ipaddr->s_addr - (broadcast_addr->s_addr-255) <= 65535)
							mask.s_addr = 0xFFFF0000; /*255.255.0.0*/
						else  mask.s_addr = 0xFF000000; /*255.0.0.0*/
						dhcpInfo.mask_addr.ipv4_mask_addr = mask.s_addr;

						memcpy(msg.value, &dhcpInfo, sizeof(if_info_t));
						ret = OMCI_SendMsg(OMCI_APPL, OMCI_CMD_MSG, OMCI_MSG_PRI_NORMAL, &msg, sizeof(PON_OMCI_CMD_T));
						if (ret!=0)
							fprintf(stderr,"OMCI send message error, return value is %d\n", ret);
					}
				}
#endif
				ip_change_dependency(ifname, ipaddr, ifa->ifa_prefixlen, ifa_local, h->nlmsg_type, ifa_cache);
#ifdef CONFIG_USER_DBUS_CTC_IGD
				send_to_ctc_igd(ifname, RTM_NEWADDR, AF_INET);
#endif
#ifdef CONFIG_USER_DHCPCLIENT_MODE
				/* only Bridge intf need restart opencawap */
				if(ifname && (strcmp(ifname, ALIASNAME_BR0) == 0)){
#ifdef RTK_SMART_ROAMING
					stop_capwap();
					start_capwap();
#endif
				/* re-init hosts file */
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
					delete_dsldevice_on_hosts();
					add_dsldevice_on_hosts();
#endif
				}
#endif
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined (CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD) || defined(CONFIG_USER_PPTP_CLIENT)
				do_vpn_take_effect(ifname);
#endif
#ifdef CONFIG_USER_MINIUPNPD
				do_upnp_sync(ifname);
#endif
			}
#if defined(CONFIG_IPV6)
			else if(ifa->ifa_family == AF_INET6)
			{
				char str_ip[64] = {0}, str_local[64] = {0};
				struct in6_addr *ip6addr = NULL;
				struct in6_addr *ifa6_local = NULL;
				char ifname[IFNAMSIZ];
				char *retIfName = NULL;

				//printf("ifa->ifa_index=0x%x, ifname=%s\n",ifa->ifa_index,if_indextoname(ifa->ifa_index,(char *)ifname));
				retIfName = (char *)if_indextoname(ifa->ifa_index,(char *)ifname);

				if(retIfName != NULL)
				{
				rth = IFA_RTA (ifa);
				rtl = IFA_PAYLOAD (h);
				for (;rtl && RTA_OK(rth, rtl); rth = RTA_NEXT (pre_rth, rtl))
				{
					switch(rth->rta_type)
					{
						case IFA_ADDRESS:
							 ip6addr = (struct in6_addr *)RTA_DATA(rth);
							 inet_ntop(AF_INET6, (const void *) ip6addr, str_ip, 64);
							 ip6_on_newaddr(ifname);
							 // printf("Address got: %s\n", str_ip);
							 break;
						case IFA_LOCAL:
							ifa6_local = (struct in6_addr *)RTA_DATA(rth);
							break;
										   
						case IFA_CACHEINFO:
							ifa_cache = (struct ifa_cacheinfo *)RTA_DATA(rth);
							break;
							
						default:
							//printf( "Ignored rta_type: %d\n", rth->rta_type);
							break;
					}
					pre_rth = rth;
				}
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
				if (check_is_probe_interface(ifname))
					continue;
#endif
				DBG(LOG_INFO, "[RTM_NEWADDR] ifname=%s, new ipv6 Addr=%s, prefix_len=%u\n",ifname, str_ip, ifa->ifa_prefixlen);
				if(ifa_cache){
					DBG(LOG_INFO, "[RTM_NEWADDR] ifa_prefered=%u, ifa_valid=%u, cstamp=%u, tstamp=%u\n", 
									ifa_cache->ifa_prefered, ifa_cache->ifa_valid, ifa_cache->cstamp, ifa_cache->tstamp);
				}
	
				ipv6_change_dependency(ifname, ip6addr, ifa->ifa_prefixlen, ifa_cache);
#ifdef CONFIG_USER_DBUS_CTC_IGD
				send_to_ctc_igd(ifname, RTM_NEWADDR, AF_INET6);
#endif
				}
			}
#endif
		}
		else if (h->nlmsg_type == RTM_DELADDR)
		{
			ifa = (struct ifaddrmsg *) NLMSG_DATA (h);

			if(ifa->ifa_family == AF_INET)
			{
				rth = IFA_RTA (ifa);
				rtl = IFA_PAYLOAD (h);
				for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth, rtl))
				{
					switch(rth->rta_type)
					{
						case IFA_ADDRESS:
							ipaddr = (struct in_addr *)RTA_DATA(rth);
							//printf("Address got: %s\n", inet_ntoa(*ipaddr));
							break;
						case IFA_LABEL:
							ifname = (char *)RTA_DATA(rth);
							//printf("Interface got: %s\n", ifname);
							break;
						case IFA_CACHEINFO:
							ifa_cache = (struct ifa_cacheinfo *)RTA_DATA(rth);
							break;
						default:
							//printf( "Ignored rta_type: %d\n", rth->rta_type);
							break;
					}
					pre_rth = rth;
				}
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
				if (check_is_probe_interface(ifname))
					continue;
#endif
				DBG(LOG_INFO, "[RTM_DELADDR] ifname=%s, address=%s, mask=%u\n", ifname, (ipaddr == NULL) ? "NULL" : (char *)inet_ntoa(*ipaddr), ifa->ifa_prefixlen);
				if(ifa_cache){
					DBG(LOG_INFO, "[RTM_DELADDR] ifa_prefered=%u, ifa_valid=%u, cstamp=%u, tstamp=%u\n", 
									ifa_cache->ifa_prefered, ifa_cache->ifa_valid, ifa_cache->cstamp, ifa_cache->tstamp);
				}

				ip_removed_dependency(ifname, ipaddr, ifa->ifa_prefixlen, ifa_cache);
#ifdef CONFIG_USER_DBUS_CTC_IGD
				send_to_ctc_igd(ifname, RTM_DELADDR, AF_INET);
#endif
			}
#if defined(CONFIG_IPV6) 
			else if(ifa->ifa_family == AF_INET6)
			{
				char str_ip[64] = {0}, str_local[64] = {0};
				struct in6_addr *ip6addr = NULL;
				struct in6_addr *ifa6_local = NULL;
				char ifname[IFNAMSIZ];
				char *retIfName = NULL;

				//printf("ifa->ifa_index=0x%x, ifname=%s\n",ifa->ifa_index,if_indextoname(ifa->ifa_index,(char *)ifname));
				retIfName = (char *)if_indextoname(ifa->ifa_index,(char *)ifname);
#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
				if (check_is_probe_interface(ifname))
					continue;
#endif
				if(retIfName != NULL)
				{
				rth = IFA_RTA (ifa);
				rtl = IFA_PAYLOAD (h);
				for (;rtl && RTA_OK (rth, rtl); rth = RTA_NEXT (pre_rth,rtl))
				{
					switch(rth->rta_type)
					{
						case IFA_ADDRESS:
							ip6addr = (struct in6_addr *)RTA_DATA(rth);
							inet_ntop(AF_INET6, (const void *) ip6addr, str_ip, 64);
							// printf("Address got: %s\n", str_ip);
							break;
						case IFA_LOCAL:
							ifa6_local = (struct in6_addr *)RTA_DATA(rth);
							break;
						case IFA_CACHEINFO:
							ifa_cache = (struct ifa_cacheinfo *)RTA_DATA(rth);
							break;
						default:
							//printf( "Ignored rta_type: %d\n", rth->rta_type);
							break;
					}
					pre_rth = rth;
				}

				DBG(LOG_INFO, "[RTM_DELADDR] ifname=%s, deleted ipv6 Addr=%s, prefix_len=%u\n",ifname,str_ip,ifa->ifa_prefixlen);
				if(ifa_cache){
					DBG(LOG_INFO, "[RTM_DELADDR] ifa_prefered=%u, ifa_valid=%u, cstamp=%u, tstamp=%u\n", 
									ifa_cache->ifa_prefered, ifa_cache->ifa_valid, ifa_cache->cstamp, ifa_cache->tstamp);
				}

				ipv6_removed_dependency(ifname, ip6addr, ifa->ifa_prefixlen, ifa_cache);
				}
			}
#endif
		}

#if defined(CONFIG_GPON_FEATURE)
		if ((h->nlmsg_type == RTM_NEWADDR) || (h->nlmsg_type == RTM_DELADDR)){
			dumpAllWanToFile(WAN_INFO_FILE);
		}
#endif
	}

	return ret;
}

#ifdef HANDLE_DEVICE_EVENT
int init_device_event()
{		
	int i, j, fd, version;
	unsigned short id[4];
	unsigned long bit[EV_MAX][NBITS(KEY_MAX)];
	char name[256] = "Unknown";
	
	if ((fd = open("/dev/input/event0", O_RDONLY)) < 0) {
		perror("systemd(/dev/input/event0)");
		return -1;
	}
	
	if (ioctl(fd, EVIOCGVERSION, &version)) {
		perror("systemd(EVIOC): can't get version");
		close(fd);
		return -1;
	}
	
	DEVICE_EVENT_DBG(LOG_ALERT,"Input driver version is %d.%d.%d\n",
		version >> 16, (version >> 8) & 0xff, version & 0xff);
	
	if (ioctl(fd, EVIOCGID, id)) {
		DEVICE_EVENT_DBG(LOG_ALERT,"Get device id failed \n");
	} else {
		DEVICE_EVENT_DBG(LOG_ALERT,"Input device ID: bus 0x%x vendor 0x%x product 0x%x version 0x%x\n",
			id[ID_BUS], id[ID_VENDOR], id[ID_PRODUCT], id[ID_VERSION]);
	}
	
	if (ioctl(fd, EVIOCGNAME(sizeof(name)), name)) {
		DEVICE_EVENT_DBG(LOG_ALERT,"Get device name failed \n");
	} else {
		DEVICE_EVENT_DBG(LOG_ALERT,"Input device name: \"%s\"\n", name);
	}
	memset(bit, 0, sizeof(bit));
	if (ioctl(fd, EVIOCGBIT(0, EV_MAX), bit[0])) {
		DEVICE_EVENT_DBG(LOG_ALERT,"Get bit failed \n");
	}
	DEVICE_EVENT_DBG(LOG_ALERT,"Supported events:\n");
	
	for (i = 0; i < EV_MAX; i++)
		if (test_bit(i, bit[0])) {
			DEVICE_EVENT_DBG(LOG_ALERT,"  Event type %d (%s)\n", i, events[i] ? events[i] : "?");
			if (!i) continue;
			if (ioctl(fd, EVIOCGBIT(i, KEY_MAX), bit[i])) {
				DEVICE_EVENT_DBG(LOG_ALERT,"Get bit failed \n");
			}
			for (j = 0; j < KEY_MAX; j++) 
				if (test_bit(j, bit[i])) {
					DEVICE_EVENT_DBG(LOG_ALERT,"    Event code %d \n", j);					
				}
		}
		
	if (ioctl(fd, EVIOCGRAB, 1) == 0)
	{
		DEVICE_EVENT_DBG(LOG_ALERT,"Grab succeeded, ungrabbing.\n");
		if (ioctl(fd, EVIOCGRAB, (void*)0)) {
			DEVICE_EVENT_DBG(LOG_ALERT,"Grab failed \n");
		}
	} else
		perror("Grab failed");
	
	DEVICE_EVENT_DBG(LOG_ALERT,"Testing ... (interrupt to exit)\n");
	return fd;
}

int read_device_event(int fd)
{
	int rd, i, type, diff_time=0;
	struct input_event ev[64];		
	
	rd = read(fd, ev, sizeof(struct input_event) * 64);

	if (rd < (int) sizeof(struct input_event)) {
		perror("\nsystemd: error reading");
		return -1;
	}
	
	type = 0;
	for (i = 0; i < rd / sizeof(struct input_event); i++) {

		if (ev[i].type == EV_SYN) {
			DEVICE_EVENT_DBG(LOG_DEBUG,"Event: time %ld.%06ld, -------------- %s ------------\n",
				ev[i].time.tv_sec, ev[i].time.tv_usec, ev[i].code ? "Config Sync" : "Report Sync" );
		} else if (ev[i].type == EV_MSC && (ev[i].code == MSC_RAW || ev[i].code == MSC_SCAN)) {
			DEVICE_EVENT_DBG(LOG_DEBUG,"Event: time %ld.%06ld, type %d (%s), code %d , value %02x\n",
				ev[i].time.tv_sec, ev[i].time.tv_usec, ev[i].type,
				events[ev[i].type] ? events[ev[i].type] : "?",
				ev[i].code,
				ev[i].value);
		} else {
			DEVICE_EVENT_DBG(LOG_DEBUG,"Event: time %ld.%06ld, type %d (%s), code %d , value %d\n",
				ev[i].time.tv_sec, ev[i].time.tv_usec, ev[i].type,
				(ev[i].type <= EV_MAX) ? (events[ev[i].type] ? events[ev[i].type] : "?") : "out of bounds",
				ev[i].code,
				ev[i].value);
		}
		
		if (ev[i].type != EV_KEY)
			continue;
		
		if (ev[i].code == KEY_RESTART)
			type = RESET_BUTTON;
		if (ev[i].code == KEY_WLAN)
			type = WIFI_ONOFF;
		if (ev[i].code == KEY_LIGHTS_TOGGLE)
			type = LED_BUTTON;
		if (ev[i].code == KEY_WPS_BUTTON)
#ifdef CONFIG_CU
			/*CU use wps keycode for LED*/
			type = LED_BUTTON;
#else
			type = WPS_BUTTON;
#endif

		if (ev[i].value == 1){	// on
			timelatest[type] = ev[i].time.tv_sec;
			diff_time = 0;
		}
				
		if (ev[i].value == 0 || ev[i].value == 2) {	// off
			diff_time = ev[i].time.tv_sec - timelatest[type];
			
			if (ev[i].value == 0) timelatest[type] = 0;
#ifndef CONFIG_E8B
			if (ev[i].value == 2) DEVICE_EVENT_DBG(LOG_DEBUG,"%s do nothing\n", button_label[type]);
#endif
			if(btn_test) printf("%s success!\n", button_label[type]);

			switch (type) {
			case RESET_BUTTON:
				rtk_sys_pushbtn_reset_action(ev[i].value, btn_test, diff_time);
				break;
			case WIFI_ONOFF:
				rtk_sys_pushbtn_wifi_action(ev[i].value, btn_test, diff_time);
#ifdef WLAN_WIFIWPSONOFF_BUTTON
				rtk_sys_pushbtn_wps_action(ev[i].value, btn_test, diff_time);
#endif
				break;
			case WPS_BUTTON:
#ifdef WLAN_WIFIWPSONOFF_BUTTON
				rtk_sys_pushbtn_wifi_action(ev[i].value, btn_test, diff_time);
#endif
#ifdef RTK_MULTI_AP
#if defined(WLAN_WPS_HAPD) || defined(WLAN_WPS_WPAS)
				if(-1 != access("/tmp/virtual_push_button", F_OK)) {
					if(ev[i].value == 0)
					{
						system("echo 1 > /var/wps_gpio");
						break;
					}
				}
#endif
#endif
				rtk_sys_pushbtn_wps_action(ev[i].value, btn_test, diff_time);
				break;
			case LED_BUTTON:
				rtk_sys_pushbtn_ledpwr_action(ev[i].value, btn_test, diff_time);
			 	break;
			default:
				break;
			}
		}
	}
	return 1;
	
}
#endif

/*
 *	A FIFO special file is created by init_fifo() and recv_fifo() is managed
 *	to receive command and process it.
 */
char SYSTEMD_FIFO[]="/var/run/systemd.fifo";
int fifofd;

/*
 * Create a FIFO special file IGMP_FIFO[] and open it for reading with
 * nonblocking mode.
 */
int init_fifo(void)
{
	if (access(SYSTEMD_FIFO, F_OK) == -1)
	{
		if (mkfifo(SYSTEMD_FIFO, 0644) == -1)
			printf("access %s failed: %s\n", SYSTEMD_FIFO, strerror(errno));
	}
	
	fifofd = open(SYSTEMD_FIFO, O_RDWR);
	if (fifofd == -1)
		printf("open %s failed\n", SYSTEMD_FIFO);
	return fifofd;
}

int remove_fifo(void)
{
	if (fifofd >=0) {
		close(fifofd);
		unlink(SYSTEMD_FIFO);
	}
	return 0;
}

static int parse_cmd(char *cmd)
{
	char *s;
	int num;
	
	s = strtok(cmd, " \n");
	while (s) {
		if (!strcmp(s, "log")) {
			s = strtok(NULL, " \n");
			if (s) {
				num = atoi(s);
				if (num > 0) {
					Log2Stderr = num;
					check_debugLevel();
					printf("Set Log2Stderr to %d\n", Log2Stderr);
				}
			}
			else
				printf("Log2Stderr = %d\n", Log2Stderr);
			break;
		}
		else if (!strcmp(s, "btn_test")) {
			s = strtok(NULL, " \n");
			if (s) {
				num = atoi(s);
				if (num == 0) {
					btn_test = 0;
					printf("Disable btn_test\n");
				}
				else
				{
					btn_test = 1;
					printf("Enable btn_test\n");
				}
			}
			else
				printf("btn_test = %d\n", btn_test);
			break;
		}
		else if (!strcmp(s, "led_test")) {
			s = strtok(NULL, " \n");
			if (s) {
				num = atoi(s);
				if (num == 0) {
					led_test = 0;
					printf("Disable led_test\n");
				}
				else
				{
					led_test = 1;
					printf("Enable led_test\n");
				}
			}
			else
				printf("led_test = %d\n", led_test);
			break;
		}
		s = strtok(NULL, " \n");
	}
	return 0;
}

unsigned int signal_action = 0;
void signal_handler(int sig)
{
	signal_action |= 1 << sig;
}

// Read fifo command and process it.
// ex. # echo log 8 > /var/run/systemd.fifo
void recv_fifo(void)
{
	char buffer[256];
	int n;
	
	n = read(fifofd, buffer, sizeof(buffer));
	if (n > 0) {		
		n=(n > sizeof(buffer)-1) ? (sizeof(buffer)-1) : n;
		buffer[n] = 0;
		parse_cmd(buffer);
	}
}

int parse_recv_usock(char *cmd)
{
	int cmd_argc = 1, cmd_argc2 = 0, i = 0, ret = 0;
	char **cmd_argv = NULL;
	char *strtok_token = NULL;
	char *strtok_save = NULL;
	char *cmd_p = NULL;
	wordexp_t p;

	if (cmd[0] == '\0')
		return 0;

	DBG(LOG_DEBUG,"Systemd recv =%s\n", cmd);

	if (wordexp(cmd, &p, 0))
    {
        return 0;
    }
	cmd_argc = p.we_wordc;
	for(i=0; i < cmd_argc; i++){
		DBG(LOG_DEBUG,"i=%d, argv=%s\n", i, p.we_wordv[i]);
	}

	cmd_argv = (char **)calloc(sizeof(char*), cmd_argc);
	for (i = 0; i < cmd_argc; i++)
	{
		if (!(cmd_argv[i] = strdup(p.we_wordv[i])))
		{
			wordfree(&p);
			DBG(LOG_ERR,"Cannot duplicate memory ...\n");
			goto exit;
		}
	}
	wordfree(&p);

	for (i = 0; i< systemd_usock_cmd_table_size; i++)
	{
		systemd_usock_cmd_table_t *handler = &systemd_usock_cmd_table[i];

		if(handler->cmd_name == NULL || handler->cmd_func == NULL)
			continue;
		
		if (!strcmp(cmd_argv[0], handler->cmd_name))
		{
			DBG(LOG_DEBUG,"handle function(%p) for %s ...\n", handler->cmd_func, cmd_argv[0]);
			ret = handler->cmd_func(cmd_argc, cmd_argv);
			break;
		}
	}

	if(ret <=0 &&  systemd_usock_cmd_table[i].cmd_name == NULL)
		DBG(LOG_DEBUG,"Cannot handle command for %s ...\n", cmd_argv[0]);

#if defined(CONFIG_EPON_FEATURE)
	for (i = 0; i< eponoamd_usock_cmd_table_size; i++)
	{
		eponoamd_usock_cmd_table_t *handler = &eponoamd_usock_cmd_table[i];

		if(handler->cmd_name == NULL || handler->cmd_func == NULL)
			continue;
		
		if (!strcmp(cmd_argv[0], handler->cmd_name))
		{
			DBG(LOG_DEBUG,"handle function(%p) for %s ...\n", handler->cmd_func, cmd_argv[0]);
			ret = handler->cmd_func(cmd_argc, cmd_argv);
			break;
		}
	}
	
	if(ret <=0 &&  eponoamd_usock_cmd_table[i].cmd_name == NULL)
		DBG(LOG_DEBUG,"Cannot handle command for %s ...\n", cmd_argv[0]);
#endif

exit:
	if (cmd_argv != NULL)
	{
		for (i = 0; (i < cmd_argc) && (cmd_argv[i] != NULL); i++)
		{
			free(cmd_argv[i]);
		}
		free(cmd_argv);
		cmd_argv = NULL;
	}

	return ret;
}

#ifdef HANDLE_DEVICE_EVENT
static int pushbtn_thread_enabled = 0;

void *thread_setup_pushbtn(void *data)
{
	fd_set rfds;
	int retval;
	int devicefd=-1;

	pushbtn_thread_enabled=1;

	while(1) {
		FD_ZERO(&rfds);

		if(devicefd < 0){
			if((devicefd=init_device_event())<0){
				perror ("systemd(init_device_event Fail)");
			}
		}
		
		if(devicefd >=0){
			FD_CLR(devicefd, &rfds);
			FD_SET(devicefd, &rfds);
		}
		else{
			sleep(1);
			continue;
		}

		retval = select (FD_SETSIZE, &rfds, NULL, NULL, NULL);
		if (retval == -1)
			printf ("Error select() \n");
		else if (retval) {
			if(devicefd >=0 && FD_ISSET(devicefd,&rfds))
				read_device_event(devicefd);
		}
	}

	pushbtn_thread_enabled=0;
}

void setup_pushbtn_thread()
{
	pthread_t id;

	//printf("[%s:%d] ",__func__,__LINE__);
	if(pushbtn_thread_enabled==0){
		printf("[%s:%d] Create new theread for pushbtn\n",__func__,__LINE__);
		pthread_create(&id, NULL, thread_setup_pushbtn, NULL);
	}
	else{
		printf("[%s:%d] pushbtn thread already existed!!!! Should not entry here again!\n",__func__,__LINE__);
		return;
	}
	
	pthread_detach(id);
}
#endif

#define WIFI_EZMESH_ARP_LOOP				25
#define WIFI_SA_EQUAL_BR0_MAC				30
#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
#define WIFI_DUT_DISCONNECT				14
#define WIFI_PEER_EXPIRE_DISCONNECT			15
#define RSN_MIC_FAIL					14
#define WLAN_PSK_AUTH_FAILED_STAT_FOLDER 		"/tmp/wlan_psk_auth_stat"
#define WLAN_RESET_COUNTER				"/tmp/wlan_reset_counter"

struct wlan_event{
	int eventID;
	unsigned char mac[6];
	char reason;
	char if_name[IFNAMSIZ];
};

void recordWlanPskAuthFailNum(char *wlan_if_name)
{
	FILE *pFile;
	char path[64], count[16];
	unsigned int totalNum=0;

	memset( path, 0, sizeof(path) );
	memset( count, 0, sizeof(count) );
	if( access( WLAN_PSK_AUTH_FAILED_STAT_FOLDER , 0 )) {
		if (mkdir( WLAN_PSK_AUTH_FAILED_STAT_FOLDER , S_IRWXU|S_IRWXG|S_IRWXO )) {
			DBG(LOG_ERR, "mkdir fail.");
			return;
		}
	}
	sprintf( path, "%s/%s", WLAN_PSK_AUTH_FAILED_STAT_FOLDER, wlan_if_name );
	pFile = fopen( path , "r" );
	if( NULL!=pFile )
	{
		if(fgets( count, 12, pFile )!=NULL)
			totalNum = atoi(count);
		totalNum++;
		fclose( pFile );
	}
	else if(totalNum==0)
		totalNum++;

	pFile = fopen( path , "w" );
	if( NULL!=pFile )
	{
		fprintf( pFile, "%u", totalNum );
		fclose( pFile );
	}
}

#ifdef CONFIG_CWMP_TR181_SUPPORT
void updateWlanResetNum(void)
{
	FILE *pFile;
	char count[16];
	unsigned int totalNum=0;

	memset( count, 0, sizeof(count) );

	pFile = fopen( WLAN_RESET_COUNTER, "r" );
	if( NULL!=pFile )
	{
		if(fgets( count, 12, pFile )!=NULL)
			totalNum = atoi(count);
		totalNum++;
		fclose( pFile );
	}
	else if(totalNum==0)
		totalNum++;

	pFile = fopen( WLAN_RESET_COUNTER , "w" );
	if( NULL!=pFile )
	{
		fprintf( pFile, "%u", totalNum );
		fclose( pFile );
	}
}
#endif
void recvWlanEvent(int sock_fd)
{
	struct sockaddr_nl dest_addr;
	struct nlmsghdr *nh=NULL;
#ifdef CONFIG_RTK_GENERIC_NETLINK_API
	struct genlmsghdr *glh=NULL;
	struct nlattr *nla=NULL;
	int nla_len=0, i=0;
#endif	/* CONFIG_RTK_GENERIC_NETLINK_API */
	char buf[MAX_PAYLOAD];
	struct iovec iov = { buf, sizeof buf };
	struct msghdr msg;
	struct wlan_event *wlan_event_data = (struct wlan_event *)buf;
	int len;
	FILE *fp;

	memset(&dest_addr, 0, sizeof(dest_addr));
	dest_addr.nl_family = AF_NETLINK;
	dest_addr.nl_pid = 0; /* For Linux Kernel */
	dest_addr.nl_groups = 0; /* unicast */

	memset(&msg, 0, sizeof(msg));
	msg.msg_name = (void *)&dest_addr;
	msg.msg_namelen = sizeof(dest_addr);
	msg.msg_iov = &iov;
	msg.msg_iovlen = 1;

	/* Read message from kernel */
	len = recvmsg(sock_fd, &msg, 0);
	if(len>0){
		for (nh = (struct nlmsghdr *) buf; NLMSG_OK (nh, len);
				nh = NLMSG_NEXT (nh, len)) {
			/* The end of multipart message. */
			if (nh->nlmsg_type == NLMSG_DONE)
				return;
			if (nh->nlmsg_type == NLMSG_ERROR)
				return;

#ifdef CONFIG_RTK_GENERIC_NETLINK_API
			glh = (struct genlmsghdr *)NLMSG_DATA(nh);
			nla = (struct nlattr *)GENLMSG_DATA(glh);	//the first attribute
			nla_len = nh->nlmsg_len - GENL_HDRLEN;		  //len of attributes
			wlan_event_data = NULL;
			for (i = 0; NLA_OK(nla, nla_len); nla = NLA_NEXT(nla, nla_len), ++i)
			{
				DBG(LOG_DEBUG,"%d. nla->nla_type = %d\n", i, nla->nla_type);
				/* Match the family ID, copy the data to user */
				if (RTL_WLAN_INDICATE_ATTR_MSG == nla->nla_type)
				{
					wlan_event_data = NLA_DATA(nla);
					break;
				}
			}
#else	/* CONFIG_RTK_GENERIC_NETLINK_API */
			wlan_event_data = NLMSG_DATA(nh);
#endif	/* CONFIG_RTK_GENERIC_NETLINK_API */
		}

		if( wlan_event_data->eventID==WIFI_PEER_CONNECT_FAIL&&wlan_event_data->reason==RSN_MIC_FAIL)
			recordWlanPskAuthFailNum(wlan_event_data->if_name);

#ifdef CONFIG_CWMP_TR181_SUPPORT
		if (wlan_event_data->eventID == WIFI_PEER_DISCONNECT || wlan_event_data->eventID == WIFI_DUT_DISCONNECT 
		|| wlan_event_data->eventID == WIFI_PEER_EXPIRE_DISCONNECT) 
			updateWlanResetNum();
#endif

		DBG(LOG_INFO, "Received message: %d %d %02X%02X%02X%02X%02X%02X %s\n", wlan_event_data->eventID, wlan_event_data->reason,
				wlan_event_data->mac[0], wlan_event_data->mac[1], wlan_event_data->mac[2],
				wlan_event_data->mac[3], wlan_event_data->mac[4], wlan_event_data->mac[5], wlan_event_data->if_name);

		if(wlan_event_data->eventID == WIFI_PEER_DISCONNECT){
			DBG(LOG_DEBUG, "Recv WIFI_DISCONNECT event\n");
		}
		else if (wlan_event_data->eventID == WIFI_PEER_CONNECT_SUCCESS) {
			DBG(LOG_DEBUG, "Recv WIFI_PEER_CONNECT_SUCCESS event\n");
			if (!(fp = fopen("/var/tmp/wlan_netlink_active", "w"))) {
				DBG(LOG_WARNING, "Error: cannot open %s\n", "/var/wlan_netlink_active");
				return;
			}
			fprintf(fp, "1");
			fclose(fp);
		}
	}
}
#endif

#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
#ifdef CONFIG_USER_CTCAPD
#define MBSSID
#define UNIVERSAL_REPEATER
extern int set_wlan_idx_by_wlanIf(unsigned char * ifname,int *vwlan_idx);
void process_roaming_sta_info_report(DOT11_ROAMING_REPORT *rm_event)
{
	unsigned char roam_switch=0, roam_qos=0, roam_start_time=0, roam_start_rssi=0;
	int rssi_value = 0;
	char intfname[16]={0}, cmdBuf[400]={0};
	int vwlan_idx=0;
	MIB_CE_MBSSIB_T WlanEntry;
	
	if(rm_event == NULL)
		return;
	
	mib_get_s(MIB_RTL_LINK_ROAMING_SWITCH, (void *)&roam_switch, sizeof(roam_switch));
	mib_get_s(MIB_RTL_LINK_ROAMING_QOS, (void *)&roam_qos, sizeof(roam_qos));

	if(roam_switch && roam_qos)
	{
		memcpy(intfname,&(rm_event->beacon_report_support)+1,strlen(&(rm_event->beacon_report_support)+1));
		mib_save_wlanIdx();
		if((set_wlan_idx_by_wlanIf(intfname,&vwlan_idx))==-1){ 
			mib_recov_wlanIdx();
			return;
		}
		
		if (!mib_chain_get(MIB_MBSSIB_TBL, vwlan_idx, (void *)&WlanEntry)){
			mib_recov_wlanIdx();
			return;
		}
#ifdef CONFIG_USER_ADAPTER_API_ISP
		if(rm_event->rssi < WlanEntry.rtl_link_rssi_th)
		{		
			mib_get_s(MIB_RTL_LINK_ROAMING_START_TIME, (void *)&roam_start_time, sizeof(roam_start_time));
			mib_get_s(MIB_RTL_LINK_ROAMING_START_RSSI, (void *)&roam_start_rssi, sizeof(roam_start_rssi));	

			if(rm_event->link_time >= roam_start_time ||  rm_event->rssi > roam_start_rssi)
			{
				rssi_value = rm_event->rssi - 100;
				snprintf(cmdBuf, sizeof(cmdBuf), "ubus send \"notification\" \'{\"roamingreport\":[{\"mac\": \"%02X%02X%02X%02X%02X%02X\",\"connecttime\":%ld,\"rssi\":%d,\"ifname\":\"%s\",\"channel\":%d,\"support11k\":%d,\"support11v\":%d}]}\'",
					rm_event->hwaddr[0],rm_event->hwaddr[1],rm_event->hwaddr[2],rm_event->hwaddr[3],rm_event->hwaddr[4],rm_event->hwaddr[5],rm_event->link_time,rssi_value,intfname,rm_event->channel,rm_event->beacon_report_support,rm_event->BSS_transmit_support);
				system(cmdBuf);
			}
			
		}
#endif

		mib_recov_wlanIdx();
	}

}
#endif

int rtk_set_lock(int fd, int lock_type)
{
	int ret;

	if(lock_type==F_WRLCK)
		lock_type=LOCK_EX;
	else if(lock_type==F_UNLCK)
		lock_type=LOCK_UN;
	else if(lock_type==F_RDLCK)
		lock_type=LOCK_SH;

	if(lock_type!=LOCK_EX && lock_type!=LOCK_UN && lock_type!=LOCK_SH)
	{
		printf("\n%s:%d Invalid argument!!!\n",__FUNCTION__,__LINE__);
		return -1;
	}

try_again:

	ret=flock(fd, lock_type);
	if(ret == -1)
	{
		//printf("\n%s:%d errno:%d\n",__FUNCTION__,__LINE__,errno);
		if (errno == EINTR)
		{
			usleep(1000);
			//printf("\n%s:%d try again\n",__FUNCTION__,__LINE__);
			goto try_again;
		}
	}

	return 0;
}

int write_rtl_link_roam(unsigned char *ifname, ROAMING_INFO_RPT roam_info)
{
	int fd = 0, i;
	unsigned char filename[100]={0};
	char line_buffer[200]={0};
	ONE_STA one_sta;

	snprintf(filename, sizeof(filename), VAR_ROAMING_INFO_FILE, ifname);
	if((fd = open(filename, O_RDWR|O_CREAT|O_TRUNC))<0){
		printf("(%s)open %s fail !!!\n", __FUNCTION__, filename);
		return -1;
	}

	rtk_set_lock(fd, F_WRLCK);

	snprintf(line_buffer, sizeof(line_buffer), "-- STA info table -- (active: %d)\n", roam_info.sta_num);
	write(fd, line_buffer, strlen(line_buffer));
	for(i=0; i<roam_info.sta_num; ++i)
	{
		memset(&one_sta, 0, sizeof(ONE_STA));
		memcpy(&one_sta, (ONE_STA *)&(roam_info.sta_info[i]), sizeof(ONE_STA));
		snprintf(line_buffer, sizeof(line_buffer), "%d: stat_info...\n", i+1);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "hwaddr: %02x%02x%02x%02x%02x%02x\n",
			one_sta.addr[0],one_sta.addr[1],one_sta.addr[2],one_sta.addr[3],one_sta.addr[4],one_sta.addr[5]);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "rssi: %d\n", one_sta.rssi);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "channel: %d\n", one_sta.channel);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "bw: %d\n", one_sta.bw);
		write(fd, line_buffer, strlen(line_buffer));
		//snprintf(line_buffer, sizeof(line_buffer), "wlanid: %d\n", one_sta.wlanid);
		//write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "tx_pkts: %d\n", one_sta.tx_pkts);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "low_qos: %d\n", one_sta.low_qos);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "fail_ratio: %d\n", one_sta.fail_ratio);
		write(fd, line_buffer, strlen(line_buffer));
		snprintf(line_buffer, sizeof(line_buffer), "retry_ratio: %d\n", one_sta.retry_ratio);
		write(fd, line_buffer, strlen(line_buffer));
	}

	rtk_set_lock(fd, F_UNLCK);

	close(fd);
	return 0;
}

int parse_rtl_link_roaming(unsigned char *payload)
{
	ROAMING_INFO_RPT roam_info;
	ONE_STA one_info;
	unsigned char ifname[20]={0};
	int len=0, offset=0, i;

	memset(&roam_info, 0, sizeof(ROAMING_INFO_RPT));
	
	len = sizeof(roam_info.eventID);
	memcpy(&roam_info.eventID, payload+offset, len);
	offset += len;

	len = sizeof(roam_info.sta_num);
	memcpy(&roam_info.sta_num, payload+offset, len);
	offset += len;

	len = sizeof(ONE_STA)*(roam_info.sta_num);
	memcpy((char *)&(roam_info.sta_info[0]), payload+offset, len);
	offset += len;

	memcpy(ifname, payload+offset, 6);

#if 0
	printf("Recv EVENT_ROAMING_INFO_RPT event\n");
	printf("**************************************\n");
	printf("	from %s\n", ifname);
	printf("	sta_num:%d\n", roam_info.sta_num);
	for(i=0; i<roam_info.sta_num; ++i){
		printf("=================[%d]===================\n", i+1);
		printf("	mac:%02x%02x%02x%02x%02x%02x\n",
			roam_info.sta_info[i].addr[0],roam_info.sta_info[i].addr[1],roam_info.sta_info[i].addr[2],
			roam_info.sta_info[i].addr[3],roam_info.sta_info[i].addr[4],roam_info.sta_info[i].addr[5]);
		printf("	rssi:%d\n", roam_info.sta_info[i].rssi);
		printf("	channel:%d\n", roam_info.sta_info[i].channel);
		printf("	bw:%d\n", roam_info.sta_info[i].bw);
		printf("	retry_ratio:%d\n", roam_info.sta_info[i].retry_ratio);
		printf("	fail_ratio:%d\n", roam_info.sta_info[i].fail_ratio);
		printf("	tx_pkts:%d\n", roam_info.sta_info[i].tx_pkts);
		//printf("	wlanid:%d\n", roam_info.sta_info[i].wlanid);
	}
	printf("\n**************************************\n");
#endif

	if(roam_info.sta_num)
	{
		write_rtl_link_roam(ifname, roam_info);
	}

	return offset;
}

int parse_neighbor_sta_info(unsigned char *payload)
{
	MONITOR_STA monitor_sta;
	unsigned char ifname[20]={0};
	int len=0, offset=0, i, sta_num=0;

	memset(&monitor_sta, 0, sizeof(MONITOR_STA));

	len = sizeof(monitor_sta.eventID);
	memcpy(&monitor_sta.eventID, payload+offset, len);
	offset += len;

	len = sizeof(monitor_sta.sta_entry_num);
	memcpy(&monitor_sta.sta_entry_num, payload+offset, len);
	offset += len;

	len = sizeof(MONITOR_STA_ENTRY)*(monitor_sta.sta_entry_num);
	memcpy((char *)&(monitor_sta.monitor_sta_ent[0]), payload+offset, len);
	offset += len;

	memcpy(ifname, payload+offset, 6);
#if 0
	printf("Recv EVENT_UNASSOC_STA_RPT event\n");
	printf("\n**************************************\n");
	printf("	from %s\n", ifname);
	printf("	sta_num:%d\n", monitor_sta.sta_entry_num);
	for(i=0; i<monitor_sta.sta_entry_num; ++i)
	{
		printf("=================[%d]===================\n", i+1);
		//printf("	valid:%d\n", monitor_sta.monitor_sta_ent[i].valid);
		printf("	isAP:%d\n", monitor_sta.monitor_sta_ent[i].isAP);
		printf("	mac:%02x%02x%02x%02x%02x%02x\n",
			monitor_sta.monitor_sta_ent[i].mac[0],monitor_sta.monitor_sta_ent[i].mac[1],monitor_sta.monitor_sta_ent[i].mac[2],
			monitor_sta.monitor_sta_ent[i].mac[3],monitor_sta.monitor_sta_ent[i].mac[4],monitor_sta.monitor_sta_ent[i].mac[5]);
		printf("	rssi:%d\n", monitor_sta.monitor_sta_ent[i].rssi);
		printf("	sec:%lu\n", monitor_sta.monitor_sta_ent[i].sec);
		//printf("	wlanid:%d\n", monitor_sta.monitor_sta_ent[i].wlanid);
	}
	printf("\n**************************************\n");
#endif

	return offset;
}

/* receive info from wlan driver */
void rec_Wlan_Event_info(int sock_fd)
{
	struct nlmsghdr *nlh = NULL;
	struct iovec iov;
	struct msghdr msg;
	int data_len=0, wlan_mode=0;
	rtkEventHdr *pEventdHdr=NULL;
	char wlan_ifname[16]={0}, cmdBuf[1500]={0}, tmp[10]={0};
	int pid, i=0;
#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN) 
	unsigned char mac_tmp[20];
#endif
	int offset=0, len=0;
	char *payload;

	nlh=(struct nlmsghdr *)malloc(NLMSG_SPACE(MAX_PAYLOAD));	
	if(nlh==NULL)
		return;	
	nlh->nlmsg_len = NLMSG_SPACE(MAX_PAYLOAD);

	memset(&msg, 0, sizeof(msg));
	memset(&iov, 0, sizeof(iov));	
	iov.iov_base = (void *)nlh;
	iov.iov_len = nlh->nlmsg_len;	
	msg.msg_iov = &iov;
	msg.msg_iovlen = 1;
	
	memset(nlh, 0, NLMSG_SPACE(MAX_PAYLOAD));
	if (recvmsg(sock_fd, &msg, 0) == -1) {
		printf("[%s %d] receive message failed!!!\n",__FUNCTION__,__LINE__);
	}

	pEventdHdr=NLMSG_DATA(nlh); 

	data_len=nlh->nlmsg_len-NLMSG_HDRLEN-sizeof(rtkEventHdr);
	pEventdHdr->data[data_len]='\0';

	switch(pEventdHdr->eventID)
	{
		case WIFI_PEER_CONNECT_SUCCESS:
    	{
			struct wlan_with_reason_event *wlan_event_data_with_reason = (struct wlan_with_reason_event *)pEventdHdr->data;

			snprintf(wlan_ifname, sizeof(wlan_ifname), "%s", wlan_event_data_with_reason->if_name);

			if(rtk_wlan_is_vxd_ifname(wlan_ifname))
			{

				trigger_lan_dhcpcv4_renew(wlan_ifname);
			}
			
			#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN) 
			if(rtk_get_dynamic_load_balance_enable() != 0)
			{
				sprintf(mac_tmp, "%02x:%02x:%02x:%02x:%02x:%02x", wlan_event_data_with_reason->mac[0],wlan_event_data_with_reason->mac[1],wlan_event_data_with_reason->mac[2],wlan_event_data_with_reason->mac[3],wlan_event_data_with_reason->mac[4],wlan_event_data_with_reason->mac[5]);
				rtk_set_load_balance_mac_iptables(wlan_ifname, mac_tmp, 1);
			}
			#endif
			
			break;
    	}
#ifdef ARP_LOOP_DETECTION
		case WIFI_EZMESH_ARP_LOOP:
		{
			struct wlan_with_reason_event *wlan_event_data_with_reason = (struct wlan_with_reason_event *)pEventdHdr->data;			
			snprintf(wlan_ifname, sizeof(wlan_ifname), "%s", wlan_event_data_with_reason->if_name);
			printf("[%s %d] receive WIFI_EZMESH_ARP_LOOP, ifname:%s!!!\n",__FUNCTION__,__LINE__,wlan_ifname);
			trigger_map_checker_down_vxd(wlan_ifname);
		}
		case WIFI_SA_EQUAL_BR0_MAC:
		{
			struct wlan_with_reason_event *wlan_event_data_with_reason = (struct wlan_with_reason_event *)pEventdHdr->data;
			snprintf(wlan_ifname, sizeof(wlan_ifname), "%s", wlan_event_data_with_reason->if_name);
			printf("[%s %d] receive WIFI_SA_EQUAL_BR0_MAC, ifname:%s!!!\n",__FUNCTION__,__LINE__,wlan_ifname);
			link_change_notify_to_map_checker(wlan_ifname);
		}
#endif
		case WIFI_PEER_DISCONNECT:
		{
			struct wlan_with_reason_event *wlan_event_data_with_reason = (struct wlan_with_reason_event *)pEventdHdr->data;
#ifdef CONFIG_USER_CTCAPD
			snprintf(cmdBuf,sizeof(cmdBuf),"ubus send \"passworderror\" \'{\"stamac\": \"%02X%02X%02X%02X%02X%02X\"}\'",
				wlan_event_data_with_reason->mac[0],wlan_event_data_with_reason->mac[1],wlan_event_data_with_reason->mac[2],
				wlan_event_data_with_reason->mac[3],wlan_event_data_with_reason->mac[4],wlan_event_data_with_reason->mac[5]);
			system(cmdBuf);
#endif
			#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
			if(rtk_get_dynamic_load_balance_enable() != 0)
			{
				sprintf(mac_tmp, "%02x:%02x:%02x:%02x:%02x:%02x", wlan_event_data_with_reason->mac[0],wlan_event_data_with_reason->mac[1],wlan_event_data_with_reason->mac[2],wlan_event_data_with_reason->mac[3],wlan_event_data_with_reason->mac[4],wlan_event_data_with_reason->mac[5]);
				rtk_set_load_balance_mac_iptables(wlan_event_data_with_reason->if_name, mac_tmp, 0);
			}
			#endif
			break;
		}
			
		case WIFI_PEER_CONNECT_FAIL:
		{
			struct wlan_with_reason_event *wlan_event_data_with_reason = (struct wlan_with_reason_event *)pEventdHdr->data;
#ifdef CONFIG_USER_CTCAPD
			snprintf(cmdBuf,sizeof(cmdBuf),"ubus send \"passworderror\" \'{\"stamac\": \"%02X%02X%02X%02X%02X%02X\"}\'",
				wlan_event_data_with_reason->mac[0],wlan_event_data_with_reason->mac[1],wlan_event_data_with_reason->mac[2],
				wlan_event_data_with_reason->mac[3],wlan_event_data_with_reason->mac[4],wlan_event_data_with_reason->mac[5]);
			system(cmdBuf);
#endif
			break;
		}

		case WIFI_EVENT_WITH_INFO:	
		{
			// pEventdHdr->data:
			// B0~B5     B6-B(len+6-1)        B(len+6)~
			// Sta Addr  info           Interface Name
			
			struct wlan_with_info_event *wlan_event_data_with_info= (struct wlan_with_info_event *)pEventdHdr->data;
			int event_type = wlan_event_data_with_info->info[0];
			if(event_type == EVENT_PROBE_RX_VSIE)
			{

				DBG(LOG_DEBUG, "Recv EVENT_PROBE_RX_VSIE event\n");

				PROBE_VSIE_RECORD *pb_event = (PROBE_VSIE_RECORD *)wlan_event_data_with_info->info;
#ifdef CONFIG_USER_CTCAPD
				snprintf(cmdBuf, sizeof(cmdBuf), "ubus send \"newrecord\" \'{\"mac\": \"%02X%02X%02X%02X%02X%02X\",\"ifname\":\"%s\",\"vsie_len\":%d,\"vsie\":[%d",pb_event->hwaddr[0],pb_event->hwaddr[1],pb_event->hwaddr[2],pb_event->hwaddr[3],pb_event->hwaddr[4],pb_event->hwaddr[5],&(pb_event->ie_data[pb_event->data_len-1])+1,pb_event->data_len,pb_event->ie_data[0]);

				for(i=1;i<pb_event->data_len;i++)
				{
					strcat(cmdBuf,",");
					sprintf(tmp,"%d",pb_event->ie_data[i]);
					strcat(cmdBuf,tmp);
				}
				strcat(cmdBuf,"]");
				strcat(cmdBuf,"}");
				strcat(cmdBuf,"\'");
				system(cmdBuf);
#endif				
			}
			else if(event_type == DOT11_EVENT_ROAMING_STA_INFO_REPORT)
			{
				DBG(LOG_DEBUG, "Recv DOT11_EVENT_ROAMING_STA_INFO_REPORT event\n");
				DOT11_ROAMING_REPORT *rm_event = (DOT11_ROAMING_REPORT *)wlan_event_data_with_info->info;
#ifdef CONFIG_USER_CTCAPD
				process_roaming_sta_info_report(rm_event);
#endif
			}
			else if(event_type == DOT11_EVENT_ROAMING_BSS_TRANSMIT_RESP)
			{
				DBG(LOG_DEBUG, "Recv DOT11_EVENT_ROAMING_BSS_TRANSMIT_RESP event\n");
				DOT11_ROAMING_BSS_TRANSMIT_RESP *bss_tramsnit_resp = (DOT11_ROAMING_BSS_TRANSMIT_RESP *)wlan_event_data_with_info->info;
			}
			else if(event_type == EVENT_ROAMING_INFO_RPT) //andlink roaming
			{
				DBG(LOG_DEBUG, "Recv EVENT_ROAMING_INFO_RPT event\n");
				payload = wlan_event_data_with_info->info;
				parse_rtl_link_roaming(payload);
			}
			else if(event_type == EVENT_UNASSOC_STA_RPT)
			{
				DBG(LOG_DEBUG, "Recv EVENT_UNASSOC_STA_RPT event\n");
				payload = wlan_event_data_with_info->info;
				parse_neighbor_sta_info(payload);
			}
			break; //break WIFI_EVENT_WITH_INFO
		}
		
	}		

}

#endif

static int usock_thread_enabled = 0;

void *thread_setup_usock(void *data)
{
	fd_set rfds;
	int retval;
	usock_entry_t systemd_usock_entry;
#if defined(CONFIG_EPON_FEATURE)
	usock_entry_t eponoamd_usock_entry;
#endif
	int systemd_usock_fd = 0;
#if defined(CONFIG_EPON_FEATURE)
	int eponoamd_usock_fd = 0;
#endif
	int usock_ret = 0;
	char usock_buf[256] = {0};
	struct timeval req_timeout; 	/* timeval for select */

	usock_thread_enabled=1;

	/* Add unix socket domain IPC to connect with other program. */
	unlink(SYSTEMD_USOCK_SERVER);
	usock_ret = unixsock_open(1, &systemd_usock_entry, SYSTEMD_USOCK_SERVER);
	if (usock_ret < 0)
	{
		printf("%s: Create Systemd Unix Socket failed!!!\n", __func__);
		unlink(SYSTEMD_USOCK_SERVER);
		return NULL;
	}
	systemd_usock_fd = systemd_usock_entry.sock;
	DBG(LOG_INFO,"Systemd usock fd =%d\n", systemd_usock_fd);

#if defined(CONFIG_EPON_FEATURE)
	unlink(EPONOAMD_USOCK_SERVER);
	usock_ret = unixsock_open(1, &eponoamd_usock_entry, EPONOAMD_USOCK_SERVER);
	if (usock_ret < 0)
	{
		printf("%s: Create Eponoamd Unix Socket failed!!!\n", __func__);
		unlink(EPONOAMD_USOCK_SERVER);
		return NULL;
	}
	eponoamd_usock_fd = eponoamd_usock_entry.sock;
	DBG(LOG_INFO,"Eponoamd usock fd =%d\n", eponoamd_usock_fd);
#endif

	while(1) {
		FD_ZERO(&rfds);

		if (systemd_usock_fd > 0)
		{
			FD_CLR(systemd_usock_fd, &rfds);
			FD_SET(systemd_usock_fd, &rfds);
		}
#if defined(CONFIG_EPON_FEATURE)
		if (eponoamd_usock_fd > 0)
		{
			FD_CLR(eponoamd_usock_fd, &rfds);
			FD_SET(eponoamd_usock_fd, &rfds);
		}
#endif

		req_timeout.tv_sec = 1;
		req_timeout.tv_usec = 0;

		retval = select (FD_SETSIZE, &rfds, NULL, NULL, &req_timeout);
		if (retval == -1)
			printf ("Error select() \n");
		else if (retval) {
			if (FD_ISSET(systemd_usock_fd, &rfds))
			{
				if (unixsock_recv(&systemd_usock_entry, usock_buf, sizeof(usock_buf) - 1, 0) > 0)
				{
					DBG(LOG_DEBUG, "unixsock recv buf = %s\n", usock_buf);
					/* parser unixsock message to do callback function */
					usock_ret = parse_recv_usock(usock_buf);

					if (usock_ret > 0)
					{
						//if (systemd_usock_entry.client.sun_path[0] != '\0')
						//	printf("client_path = %s\n", systemd_usock_entry.client.sun_path);
						usock_ret = unixsock_send(&systemd_usock_entry, UNSOCK_CALLBACK_OK, strlen(UNSOCK_CALLBACK_OK) + 1, 0);
						if (usock_ret < 0)
							DBG(LOG_DEBUG, "Systemd send reply to client failed ret = %d!\n", usock_ret);
					}
					else
					{
						DBG(LOG_ERR, "Systemd do usock callback function failed!\n");
						usock_ret = unixsock_send(&systemd_usock_entry, UNSOCK_CALLBACK_FAIL, strlen(UNSOCK_CALLBACK_OK) + 1, 0);
						if (usock_ret < 0)
							DBG(LOG_DEBUG, " %s:Systemd send to client failed ret = %d!\n", usock_ret);
					}
				}
				else
					perror("Systemd recv_unix_sock msg failed!");
			} 
#if defined(CONFIG_EPON_FEATURE)
			else if (FD_ISSET(eponoamd_usock_fd, &rfds))
			{
				if (unixsock_recv(&eponoamd_usock_entry, usock_buf, sizeof(usock_buf) - 1, 0) > 0)
				{
					DBG(LOG_DEBUG, "unixsock recv buf = %s\n", usock_buf);
					/* parser unixsock message to do callback function */
					usock_ret = parse_recv_usock(usock_buf);

					if (usock_ret > 0)
					{
						//if (systemd_usock_entry.client.sun_path[0] != '\0')
						//	printf("client_path = %s\n", systemd_usock_entry.client.sun_path);
						usock_ret = unixsock_send(&eponoamd_usock_entry, UNSOCK_CALLBACK_OK, strlen(UNSOCK_CALLBACK_OK) + 1, 0);
						if (usock_ret < 0)
							DBG(LOG_DEBUG, "Eponoamd send reply to client failed ret = %d!\n", usock_ret);
					}
					else
					{
						DBG(LOG_ERR, "Eponoamd do usock callback function failed!\n");
						usock_ret = unixsock_send(&eponoamd_usock_entry, UNSOCK_CALLBACK_FAIL, strlen(UNSOCK_CALLBACK_OK) + 1, 0);
						if (usock_ret < 0)
							DBG(LOG_DEBUG, " %s:Systemd send to client failed ret = %d!\n", usock_ret);
					}
				}
				else
					perror("Eponoamd recv_unix_sock msg failed!");
			} 
#endif
		}
	}

	usock_thread_enabled=0;
}

void setup_usock_thread()
{
	pthread_t id;

	//printf("[%s:%d] ",__func__,__LINE__);
	if(usock_thread_enabled==0){
		printf("[%s:%d] Create new theread for usock\n",__func__,__LINE__);
		pthread_create(&id, NULL, thread_setup_usock, NULL);
	}
	else{
		printf("[%s:%d] usock thread already existed!!!! Should not entry here again!\n",__func__,__LINE__);
		return;
	}
	
	pthread_detach(id);
}

int main(int argc, char *argv[])
{
	fd_set rfds;
	int retval;
	int sock;
	struct sockaddr_nl nl_local;
	int maxfdp = 0;
	struct timeval req_timeout; 	/* timeval for select */
	
	
#ifdef DDNS_SYNC_INTERVAL
	unsigned int ddns_interval=AUTO_STARTDDNS_INTERVAL;
#endif

	setpriority(PRIO_PROCESS, getpid(), -17);

	log_pid();
	openlog("systemd", 0, LOG_DAEMON);
	
	check_debugLevel();

	/*when those processes created by parent are killed,
	  they will be zombie processes,*/
	signal(SIGCHLD, SIG_IGN);
	signal(SIGUSR1, signal_handler);
	signal(SIGUSR2, signal_handler);
	signal(SIGHUP, signal_handler);
	
	/* Generic heartbeat timer */
	TIMEOUT_F(sys_heartbeat_fn, 0, HEARTBEAT_INTERVAL, heartbeat_ch);
	#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
	/* Schedule timeout handler for drop vm cache. */
	TIMEOUT_F(drop_vm_cache_fn, 0, DROPCACHE_T1, drop_vm_cache_ch);
	#endif
#if defined(CONFIG_CMCC_ENTERPRISE)
	TIMEOUT_F(check_led_fn, 0, CHECKLED_INTERVAL, check_led_ch);
#endif
	#ifdef CONFIG_USER_DDNS
#ifdef DDNS_SYNC_INTERVAL
	mib_get(MIB_DDNS_SYNC_INTERVAL,&ddns_interval);
	TIMEOUT_F(auto_startDDNSC_fn, 0, ddns_interval, auto_startDDNSC_ch);
#else
	TIMEOUT_F(auto_startDDNSC_fn, 0, AUTO_STARTDDNS_INTERVAL, auto_startDDNSC_ch);
#endif
	#endif
#ifdef CONFIG_USER_MAP_E
	mape_mutex_init();
#endif
	setup_usock_thread();

	if ((sock = socket(PF_NETLINK, SOCK_RAW, NETLINK_ROUTE)) == -1)
    {
		perror ("socket failure\n");
		unlink(SYSTEMD_USOCK_SERVER);
        return -1;
    }
	memset (&nl_local,0,sizeof(nl_local));
	nl_local.nl_family = AF_NETLINK;
	nl_local.nl_pad = 0;
	nl_local.nl_pid = getpid();
	// Mason Yu. t123
	//nl_local.nl_groups = RTMGRP_LINK;
	nl_local.nl_groups = RTMGRP_IPV4_IFADDR | RTMGRP_LINK | RTNLGRP_LINK;
#if defined(CONFIG_IPV6) 
	nl_local.nl_groups |= RTMGRP_IPV6_IFADDR;
#if defined(NEW_PORTMAPPING)
	nl_local.nl_groups |= RTMGRP_IPV6_ROUTE;
#endif
#endif
#if defined(CONFIG_00R0) || defined(CONFIG_USER_AP_BRIDGE_MODE_QOS) || defined(CONFIG_CMCC)
	nl_local.nl_groups |= RTMGRP_IPV4_ROUTE;
#endif

	/* Netlink is not a reliable protocol. It tries its best to deliver
	 * a message to its destination(s), but may drop messages when an
	 * out-of-memory condition or other error occurs. */
	int buffersize = 0, bufflen = 0;
	bufflen=sizeof(buffersize);
	if (getsockopt(sock, SOL_SOCKET, SO_RCVBUF, &buffersize, &bufflen) == -1) {
		perror ("getsockopt failure");
		unlink(SYSTEMD_USOCK_SERVER);
		close(sock);
		return -1;
	}
	buffersize *= 2;	/* set rcv buff to "current rcv buff size" times 2 */
	if (setsockopt(sock, SOL_SOCKET, SO_RCVBUFFORCE, &buffersize, bufflen) == -1) {
		perror ("setsockopt failure");
		unlink(SYSTEMD_USOCK_SERVER);
		close(sock);
		return -1;
	}
	if (getsockopt(sock, SOL_SOCKET, SO_RCVBUF, &buffersize, &bufflen) == -1) {
		perror ("getsockopt failure");
		unlink(SYSTEMD_USOCK_SERVER);
		close(sock);
		return -1;
	}
	DBG(LOG_DEBUG, "change default netlink rcv buff to %d\n", buffersize);

	if (bind(sock, (struct sockaddr *)&nl_local, sizeof(nl_local)) == -1)
    {
		perror ("bind failure\n");
		unlink(SYSTEMD_USOCK_SERVER);
        close(sock);
        return -1;
    }

	maxfdp = sock+1;

#if defined(CONFIG_GPON_FEATURE)
#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
	int gIntrSocketFd=0;
	struct sockaddr_nl sa;

	if (-1 == (gIntrSocketFd = socket(PF_NETLINK, SOCK_RAW, INTR_BCASTER_NETLINK_TYPE)))
	{
			printf("Create Interrupt Socket Fail!\n");
			return -1;
	}

	memset(&sa, 0, sizeof(sa));
	sa.nl_family = AF_NETLINK;
	sa.nl_groups =	(1<<MSG_TYPE_OMCI_EVENT) | (1<<MSG_TYPE_ONU_STATE) | (1<<MSG_TYPE_EPON_STATE) | (1<<MSG_TYPE_EPON_EVENT) | (1<<MSG_TYPE_PPPOE_EVENT);
	if (-1 == bind(gIntrSocketFd, (struct sockaddr*)&sa, sizeof(struct sockaddr)))
	{
		perror ("Bind Interrupt Socket Fail!\n");
	}
	maxfdp = sock>gIntrSocketFd?sock+1:gIntrSocketFd+1;
#endif
#endif

#if defined(CONFIG_RTK_WLAN_EVENT_INDICATE) && !defined(CONFIG_RTK_DEV_AP)
	FILE *fp;
	if (!(fp = fopen("/var/tmp/wlan_netlink_active", "w"))) {
		printf("Error: cannot open %s\n", "/var/tmp/wlan_netlink_active");
		return -1;
	}
	fprintf(fp, "0");
	fclose(fp);
#endif

#ifdef HANDLE_DEVICE_EVENT
	setup_pushbtn_thread();
#endif

	// use fifo to read running commands
	init_fifo();
#ifdef SUPPORT_FON_GRE
	if(init_nfqueue()<0)
		return -1;
	printf("after init_nfqueue\n");
	sleep(1);
	if (nfq > maxfdp)
		maxfdp = nfq;
#endif//SUPPORT_FON_GRE

	while(1) {

		calltimeout();

		FD_ZERO(&rfds);
		FD_CLR(sock, &rfds);
		FD_SET(sock, &rfds);
#if defined(CONFIG_GPON_FEATURE)
#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
		FD_CLR(gIntrSocketFd, &rfds);
		FD_SET(gIntrSocketFd, &rfds);
#endif
#endif
		
#ifdef SUPPORT_FON_GRE
		FD_CLR(nfq, &rfds);
		FD_SET(nfq, &rfds);
#endif//SUPPORT_FON_GRE
#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
	if(wlan_event_sock > 0)
	{
		FD_CLR(wlan_event_sock, &rfds);
		FD_SET(wlan_event_sock, &rfds);
	}
#endif


		if (fifofd >= 0)
			FD_SET(fifofd, &rfds);

		req_timeout.tv_sec = 1;
		req_timeout.tv_usec = 0;

		retval = select (FD_SETSIZE, &rfds, NULL, NULL, &req_timeout);
		if (retval == -1) {
			if (errno != EINTR)
				fprintf(stderr, "[%s %d] Error select(): %s\n", __func__, __LINE__, strerror(errno));
		}
		else if (retval) {
			if(FD_ISSET(sock,&rfds))
				read_event(sock);
#if defined(CONFIG_GPON_FEATURE)
#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
			else if (FD_ISSET(gIntrSocketFd,&rfds))
				read_omci_and_oam_event(gIntrSocketFd);
#endif
#endif
#ifdef CONFIG_RTK_WLAN_EVENT_INDICATE
			else if (FD_ISSET(wlan_event_sock,&rfds))
#ifdef CONFIG_RTK_DEV_AP
				rec_Wlan_Event_info(wlan_event_sock);
#else
				recvWlanEvent(wlan_event_sock);
#endif			
#endif

			else if (FD_ISSET(fifofd, &rfds))
				recv_fifo();
#ifdef SUPPORT_FON_GRE
			else if (FD_ISSET(nfq, &rfds))
				process_nf_queue();
#endif//SUPPORT_FON_GRE
		}
		
		if(signal_action & (1 << SIGUSR1)){
			setup_dnsmasq(NULL);	
			signal_action &= ~(1 << SIGUSR1);
		}

		if(signal_action & (1 << SIGHUP)){
#if defined(CONFIG_IPV6)
#ifdef CONFIG_IP6_NF_TARGET_NPT
			set_v6npt_config(NULL);
#endif
#ifdef CONFIG_USER_NDPPD
			ndp_proxy_clean();
			ndp_proxy_setup_conf();
			ndp_proxy_start();
#endif
#endif
			signal_action &= ~(1 << SIGHUP);
		}
	}

	return 0;
}

#define INTERFACE_UPTIME_FILE "/var/interface/uptime/"

void unlink_interface_uptime(char *ifname)
{
	char intf_file_buf[100]={0};

	if(!ifname){
		printf("Error! %s\n",__FUNCTION__);
		return;
	}
	sprintf(intf_file_buf,"%s%s",INTERFACE_UPTIME_FILE,ifname);

	printf("unlink %s\n",intf_file_buf);
	unlink(intf_file_buf);
}

void update_interface_uptime(char *ifname)
{
	struct sysinfo info={0};
	char intf_file_buf[100]={0},cmd[150]={0};

	if(!ifname){
		printf("Error! %s\n",__FUNCTION__);
		return;
	}
	sprintf(intf_file_buf,"%s%s",INTERFACE_UPTIME_FILE,ifname);

	if (sysinfo(&info) == 0){
		va_cmd("/bin/mkdir", 2, 1, "-p", INTERFACE_UPTIME_FILE);
		sprintf(cmd,"echo %lu > %s",info.uptime,intf_file_buf);
	}
	
	printf("cmd:%s\n",cmd);
	system(cmd);
}

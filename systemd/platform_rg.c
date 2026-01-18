#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <rtk/sysconfig.h>
#include <rtk/utility.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>	
#include <signal.h>
#include <sys/msg.h>

/* RTK libraries*/
#if defined(CONFIG_LUNA) && defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
#include <rtk/sockmark_define.h>
#endif

#ifdef CONFIG_SUPPORT_AUTO_DIAG
#include <fcntl.h>
#endif
#include <arpa/inet.h>
#include <pthread.h>
#include "platform_rg.h"

#define DBG(...) ((void)0)
//#define DBG(fmt, ...) fprintf(stderr, "<%s:%d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
extern int check_pppoe_wan_exist();
#ifdef CONFIG_USER_PPPOMODEM
extern int check_34G_status(char *ifn, int state);
#endif
#ifdef CONFIG_SUPPORT_PON_LINK_DOWN_PROMPT	
extern void setup_dnsmasq(char* ifname);
#endif

#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
int pre_omci_configure_change=0, cur_omci_configure_change=0;
rtk_gpon_fsm_status_t previous_omci_link_state = 0;
rtk_gpon_fsm_status_t current_omci_link_state = 0;
int omci_disable_flag = 0;

#if defined(CONFIG_EPON_FEATURE)
rtk_epon_fsm_status_t previous_oam_state = 0;
rtk_epon_fsm_status_t current_oam_state = 0;
#endif

const char FW_OMCI_ACL[] = "omci_aclblock";

void handle_pon_configure_start()
{
#ifdef CONFIG_00R0
	unsigned char status;
	status = 0;
	mib_set(RS_OMCI_CONFIG_STATUS, &status);
#endif
	unsigned int pon_mode = 0;
	unsigned int portMask=0;
	char buf[200]={0};

	mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode)); 
	if(pon_mode == GPON_MODE) {
		//flow egress learnning
		portMask = (rtk_port_get_wan_phyMask()|rtk_port_get_all_lan_phyMask());
		snprintf(buf, sizeof(buf), "echo 1 0x%x > /proc/fc/ctrl/l2_macEgrLearning", portMask);
		system(buf);
	}
}

void handle_pon_configure_complete()
{
#ifdef CONFIG_00R0
	unsigned char status;
	status = 1;
	mib_set(RS_OMCI_CONFIG_STATUS, &status);
#endif
	unsigned int pon_mode = 0;
	unsigned int portMask=0;
	char buf[200]={0};

	mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode)); 
	if(pon_mode == GPON_MODE) {
		//flow ingress learnning
		portMask = (rtk_port_get_wan_phyMask()|rtk_port_get_all_lan_phyMask());
		snprintf(buf, sizeof(buf), "echo 0 0x%x > /proc/fc/ctrl/l2_macEgrLearning", portMask);
		system(buf);
	}
}
#endif

#if defined(CONFIG_IPV6)
//Save the IPv6 address into ATM_VC_TBL entry, since RG need all the information to set
//together
int saveIPv6Address(MIB_CE_ATM_VC_T *pEntry, int index, struct in6_addr *ip6addr, int prefixlen, int kindOfAddr)
{
	if(pEntry == NULL)
		return -1;
	
	if(pEntry->AddrMode == IPV6_WAN_STATIC) //If wan is static , no need to save, only need if DHCP/PPPoE/SLAAC
		return 1;

	if(kindOfAddr==WANIF_IPV6_ADDR){	
		if(memcmp(&pEntry->Ipv6Addr[0], ip6addr, sizeof(struct in6_addr)) == 0 && 
			pEntry->Ipv6AddrPrefixLen == prefixlen)
			return 0;
			
		memcpy(&pEntry->Ipv6Addr[0], ip6addr, sizeof(struct in6_addr));
		pEntry->Ipv6AddrPrefixLen = prefixlen;
	}
	else if(kindOfAddr==GATEWAY_IPV6_ADDR){
		if(memcmp(&pEntry->RemoteIpv6Addr[0], ip6addr, sizeof(struct in6_addr)) == 0)
			return 0;
			
		memcpy(&pEntry->RemoteIpv6Addr[0], ip6addr, sizeof(struct in6_addr));
	}

	//Save this the mib entry
	mib_chain_update(MIB_ATM_VC_TBL, (void *)pEntry, index);	
	return 1;
}

int clearIPv6Address(MIB_CE_ATM_VC_T *pEntry, int index, struct in6_addr *ip6addr, int prefixlen, int kindOfAddr)
{
	if(pEntry == NULL)
		return -1;
	
	if(pEntry->AddrMode == IPV6_WAN_STATIC) //If wan is static , no need to save, only need if DHCP/PPPoE/SLAAC
		return 1;

	if(kindOfAddr==WANIF_IPV6_ADDR){	
		if(memcmp(&pEntry->Ipv6Addr[0], ip6addr, sizeof(struct in6_addr)) != 0)
			return 0;
			
		memset(&pEntry->Ipv6Addr[0], 0, sizeof(struct in6_addr));
		pEntry->Ipv6AddrPrefixLen = 0;
	}
	else if(kindOfAddr==GATEWAY_IPV6_ADDR){
		if(memcmp(&pEntry->RemoteIpv6Addr[0], ip6addr, sizeof(struct in6_addr)) != 0)
			return 0;
			
		memset(&pEntry->RemoteIpv6Addr[0], 0, sizeof(struct in6_addr));
	}

	//Save this the mib entry
	mib_chain_update(MIB_ATM_VC_TBL, (void *)pEntry, index);	
	return 1;
}

#if defined(DUAL_STACK_LITE)
int getATM_VC_ENTRY_enable_dslite(MIB_CE_ATM_VC_T *pEntry, int *entry_index)
{
	char ifname[IFNAMSIZ];
	int entryNum,i;

	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	for (i=0; i<entryNum; i++) {
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)pEntry))
		{
  			printf("Get chain record error!\n");
			return -1;
		}

		if (pEntry->dslite_enable == 0)
			continue;
		else{
			printf("Found entry %d enable dslite\n",i);
			break;
		}
	}
	
	if(i==entryNum)
		return 0;

	*entry_index =i;
	return 1;
}
#endif//defined(DUAL_STACK_LITE)
#endif//defined(CONFIG_IPV6)


#if (defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE))
int intr_socket_recv(int fd, intrBcasterMsg_t *pMsgData)
{
    int recvLen;
    int nlmsgLen;
    struct nlmsghdr     *pNlh = NULL;
    struct iovec                iov;
    struct sockaddr_nl  da;
    struct msghdr               msg;

    if (!pMsgData){
		printf("[%s] pMsgData not valid\n", __FUNCTION__);
        return -1;
    }

    // allocate memory
    nlmsgLen = NLMSG_SPACE(MAX_BYTE_PER_INTR_BCASTER_MSG);
    pNlh = (struct nlmsghdr *)malloc(nlmsgLen);
    if (!pNlh){
		printf("[%s] get pNlh fail\n", __FUNCTION__);
        return -1;
    }

    // fill struct nlmsghdr
    memset(pNlh, 0, nlmsgLen);

    // fill struct iovec
    memset(&iov, 0, sizeof(struct iovec));
    iov.iov_base = (void *)pNlh;
    iov.iov_len = nlmsgLen;

    // fill struct sockaddr_nl
    memset(&da, 0, sizeof(struct sockaddr_nl));
    da.nl_family = AF_NETLINK;

    // fill struct msghdr
    memset(&msg, 0x0, sizeof(struct msghdr));
    msg.msg_name = (void *)&da;
    msg.msg_namelen = sizeof(da);
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;

    // receive message
    recvLen = recvmsg(fd, &msg, 0);
    if (!NLMSG_OK(pNlh, recvLen)){
		printf("[%s]receive message fail\n", __FUNCTION__);
        return -1;
    }

    memcpy(pMsgData, NLMSG_DATA(pNlh), MAX_BYTE_PER_INTR_BCASTER_MSG);
    free(pNlh);

    return 0;
}

#endif

#if defined(CONFIG_EPON_FEATURE)
void tr069_wan_vlan_config(unsigned short tagVlan, unsigned char tagPriority, unsigned char status)
{
	int i = 0, total = mib_chain_total(MIB_ATM_VC_TBL);
	MIB_CE_ATM_VC_T entry, oldEntry;
	unsigned char enable;

#ifdef CONFIG_E8B
	//mib_get(PROVINCE_OAMCTRL_TR069WAN, (void *)&enable);
	if(enable == 0)
		return;  //not enable, do nothing
#endif

	for(i = 0 ; i < total ; i++)
	{
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&oldEntry))
			continue;

		if(oldEntry.applicationtype & X_CT_SRV_TR069)
		{
			memcpy(&entry, &oldEntry, sizeof(oldEntry));
			entry.enable = status;
			if(tagVlan)
				entry.vlan = 1;
			else
				entry.vlan = 0;
			entry.vid = tagVlan;
			entry.vprio = tagPriority;

			deleteConnection(CONFIGONE, &oldEntry); // Modify
			mib_chain_update(MIB_ATM_VC_TBL, (void *)&entry, i);
			restartWAN(CONFIGONE, &entry);                  // Modify
			break;
		}
	}
}
#endif


#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
static int put_omci_complete_event_shm(const char *ptr, int len)
{
	key_t shm_key;
	int shm_id; // shared memory ID
	char *shm_start; // attaching address


	if (len > 32)
		return -1;
	
	shm_key = ftok("/proc/omci", 'o');
			
	if ((shm_id = shmget((key_t)shm_key, 32, 0644 | IPC_CREAT)) == -1) {
		perror("shmget");
		return -1;
	}
	if ((shm_start = (char *)shmat ( shm_id , NULL , 0 ) )==(char *)(-1)) {
		perror("shmat");
		return -1;
	}
	//printf("initShm: shm_id=%d, shm_start=0x%x\n", shm_id, shm_start);

	memcpy((void *)shm_start, ptr, len);
	// Detach shared memory segment.
	shmdt(shm_start);
	
	return 0;
}
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
static int msg2boaQId=0;
typedef struct omci_msg2boaData_s {
    long mtype;
    char msgqData[32]; 
} omci_msg2boaData_t;
#define OMCI_COMPLETE_CONFIG 1
static int omci_complete_msg2boa()
{
	//according with CATV spec,only set the internet type interface vlan tag
	//if (RT_ERR_OK == ctc_clf_rule_for_vlanTag_create(port, pTagCfg))
	//	return EPON_OAM_ERR_OK;
	key_t msgQKey = ftok("/bin/omci_app", 's');

	
	   /* Get message queue to send event to state keeper */
	   /* S_IRUSR | S_IWUSR | State keeper can read/write message
		* S_IRGRP | S_IWGRP | All others can read/write message
		* S_IROTH | S_IWOTH   All others can read/write message
		*/
	unsigned int permits = 00666;
    omci_msg2boaData_t event;
	int ret = 0;
	permits |= IPC_CREAT;
	if(!msg2boaQId){
		msg2boaQId = msgget(msgQKey, permits);
		if(-1 == msg2boaQId){
			   printf("[OAM:%s:%d] msgq create failed %d\n", __FILE__, __LINE__, errno);
			   return -1;
		}
	}

	printf("%s %d send OMCI_COMPLETE_CONFIG to boa!\n",__FUNCTION__,__LINE__);
    event.mtype = OMCI_COMPLETE_CONFIG;
	do{
	    ret = msgsnd(msg2boaQId, (void *)&event, sizeof(event.msgqData), IPC_NOWAIT);
	    if(-1 == ret)
	    {
	    	if(errno==EAGAIN||errno==EINTR){
				continue;
	    	}
	       	 printf("[OAM:%s:%d] msgsnd failed %d\n", __FILE__, __LINE__, errno);
	       	 return -1;	    	
	    }else
	    	break;
	}while(1);

	return 1;
	
}

#endif

int read_omci_and_oam_event(int gIntrSocketFd)
{
    intrBcasterMsg_t    msgData;
    struct data_to_pass_st msg;
	char tmpBuf[64], parameter[20], value[20], start_src_ip[20], end_src_ip[20];
	FILE *fp;
	int mode = 0, protocol = 0;
    
    if (!intr_socket_recv(gIntrSocketFd, &msgData))
    {

#if defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT)	
        if (MSG_TYPE_OMCI_EVENT == msgData.intrType)
        {
        	if(OMCI_EVENT_TYPE_LOID_AUTHENTICATION == msgData.intrSubType){
				//printf("###################################################\n");
				//printf("%s() loid auth=%u\n", __FUNCTION__, msgData.intrStatus);
				printf("[RTM_OMCI] OMCI loid auth=%u \n", msgData.intrStatus);	
			}
			else if (OMCI_EVENT_TYPE_REBOOT == msgData.intrSubType)
			{
				printf("[RTM_OMCI] Do reboot\n");
				cmd_reboot();
			}
			else if (OMCI_EVENT_TYPE_RESTORE == msgData.intrSubType)
        	{
        		printf("[RTM_OMCI] Do flash restore \n");
				reset_cs_to_default(1);
				cmd_reboot();
			}else if (OMCI_EVENT_TYPE_SET_PORT80_MODE == msgData.intrSubType)
			{
				printf("[RTM_OMCI] Do ME305 Proprietary \n");
				if (!(fp = fopen("/tmp/omci_port80_mode.conf", "r"))) {
					printf("Error: cannot open /tmp/omci_port80_mode.conf - continuing...\n");
					return 0;
				}
				while (fgets(tmpBuf, sizeof(tmpBuf), fp) != NULL) {
					sscanf(tmpBuf,"%[^=]=%s",parameter,value);
					if(strstr(parameter,"Mode")){
						mode = atoi(value);
					}else if(strstr(parameter,"Protocol")){
						protocol = atoi(value);
					}else if(strstr(parameter,"Start-src-ip")){
						strncpy(start_src_ip,value,20);
					}else if(strstr(parameter,"End-src-ip")){
						strncpy(end_src_ip,value,20);
					}
				}
				fclose(fp);
				va_cmd(IPTABLES, 2, 1, "-F", (char *)FW_OMCI_ACL);
				va_cmd(IPTABLES, 4, 1, (char *)FW_DEL, (char *)FW_INPUT, "-j", (char *)FW_OMCI_ACL);
				va_cmd(IPTABLES, 4, 1, (char *)FW_DEL, (char *)FW_FORWARD, "-j", (char *)FW_OMCI_ACL);
				va_cmd(IPTABLES, 2, 1, "-X", (char *)FW_OMCI_ACL);
				if(msgData.intrStatus == 1 || mode == OMCI_MODE_DISCARD)
				{
					sprintf(tmpBuf,"%s-%s",start_src_ip,end_src_ip);
					va_cmd(IPTABLES, 2, 1, "-N", (char *)FW_OMCI_ACL);
					va_cmd(IPTABLES, 4, 1, (char *)FW_ADD, (char *)FW_INPUT, "-j", (char *)FW_OMCI_ACL);
					va_cmd(IPTABLES, 4, 1, (char *)FW_ADD, (char *)FW_FORWARD, "-j", (char *)FW_OMCI_ACL);
					if(protocol == OMCI_PROTOCOL_HTTP)
					{
						va_cmd(IPTABLES, 12, 1, (char *)FW_ADD, (char *)FW_OMCI_ACL, "-p", "TCP", "--dport", "80",  "-m", "iprange", "--src-range", tmpBuf, "-j", "DROP");
					}
				}
			}
			else{
				/* intrType = 0 OMCI stop sending msg, intrType=1 OMCI start sending msg*/
				pre_omci_configure_change = cur_omci_configure_change;
				cur_omci_configure_change = msgData.intrStatus;
				
				switch (cur_omci_configure_change) {
					case 0: //change from 1 -> 0, omci configuration completed
						if (pre_omci_configure_change == 1) {
							/*Iulian Wu,  OLT stop to sending configuration, timeout is 10s, 
							 restartWan in case of some statemachine error case 
							 such like PPPoE & IPv6 RS ..etc							*/
							printf("[RTM_OMCI] OMCI configuration is completed!\n");						
							//put_omci_complete_event_shm(OMCI_CONFIG_COMPELETE_STR, strlen(OMCI_CONFIG_COMPELETE_STR));
							handle_pon_configure_complete();
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
							omci_complete_msg2boa();
#endif
						}
						break;
					case 1: //change from 0 -> 1, omci start configuring
						if (pre_omci_configure_change == 0) {	
							printf("[RTM_OMCI] OMCI start to configure!\n");
							handle_pon_configure_start();
						}				
						break;
					default:
						//DBG("[RTM_OMCI] MSG_TYPE_OMCI_EVENT unsupport type = %d  !\n",msgData.intrType); 
						break;
				}
			}
        }
#endif

#if defined(CONFIG_RTL9600_SERIES) && defined(CONFIG_GPON_FEATURE)
	if(MSG_TYPE_PPPOE_EVENT == msgData.intrType)
	{
		printf("[GPON] Got PPPoE EVENT!\n");
		unsigned char province_trap_pppoe_traffic;
		switch(msgData.intrSubType)
		{
			case GPON_PPPOE_SUBTYPE_SW:
				printf("[GPON] GPON_PPPOE_SUBTYPE_SW\n");
				system("echo 1 > /proc/rg/gpon_pppoe_status");
				province_trap_pppoe_traffic = 1;
				mib_set(PROVINCE_TRAP_PPPOE_TRAFFIC, (void *)&province_trap_pppoe_traffic);
#ifdef COMMIT_IMMEDIATELY
				Commit();
#endif // of #if COMMIT_IMMEDIATELY
				break;
			case GPON_PPPOE_SUBTYPE_SW_OFFLOAD:
				printf("[GPON] GPON_PPPOE_SUBTYPE_SW_OFFLOAD\n");
				system("echo 2 > /proc/rg/gpon_pppoe_status");
				province_trap_pppoe_traffic = 2;
				mib_set(PROVINCE_TRAP_PPPOE_TRAFFIC, (void *)&province_trap_pppoe_traffic);
#ifdef COMMIT_IMMEDIATELY
				Commit();
#endif // of #if COMMIT_IMMEDIATELY
				break;
			case GPON_PPPOE_SUBTYPE_RECOVER:
				printf("[GPON] GPON_PPPOE_SUBTYPE_RECOVER=%u \n", msgData.intrStatus);
				province_trap_pppoe_traffic = 1;
				mib_set(PROVINCE_TRAP_PPPOE_TRAFFIC, (void *)&province_trap_pppoe_traffic);
#ifdef COMMIT_IMMEDIATELY
				Commit();
#endif // of #if COMMIT_IMMEDIATELY
				cmd_reboot();
				break;
			default:
				break;
		}
	}
#endif

#if defined(CONFIG_PON_LINKCHANGE_EVENT)
		if (MSG_TYPE_ONU_STATE == msgData.intrType)
		{
			previous_omci_link_state = current_omci_link_state;
			current_omci_link_state = msgData.intrSubType;
			printf("[RTM_OMCI] Line change from O%d to O%d !\n", previous_omci_link_state, current_omci_link_state);
	
			switch(current_omci_link_state)
			{
				case GPON_STATE_O5:
					 if (omci_disable_flag) { // enter O7 in last state, re-init SPPPD & dhcp clienet
						omci_disable_flag = FALSE;
					 }
					 break;
				 case GPON_STATE_O7:
				 case GPON_STATE_O6:
				 case GPON_STATE_O2:
				 case GPON_STATE_O1:
					 if (previous_omci_link_state == GPON_STATE_O5) {
#ifdef CONFIG_SUPPORT_PON_LINK_DOWN_PROMPT	
						setup_dnsmasq(NULL);
#endif		 	
						omci_disable_flag = TRUE;
					 }
#ifdef CONFIG_00R0
					  if(current_omci_link_state == GPON_STATE_O2)
					  {
						  if (previous_omci_link_state == GPON_STATE_O1 || previous_omci_link_state == GPON_STATE_UNKNOWN) {
							 printf(" [RTM_OMCI] setSignal1490_end_timer update timer\n");
							 setSignal1490_end_timer();
						 }
					  }
					  if(current_omci_link_state == GPON_STATE_O6 || current_omci_link_state == GPON_STATE_O7)
						 handle_pon_configure_start();
#endif

					 break;
				 default: //Didn't need to handle other link change right now
					 break;
			}
		}
#endif	

#if defined(CONFIG_EPON_FEATURE)
		if (MSG_TYPE_EPON_STATE == msgData.intrType)
		{
			previous_oam_state = current_oam_state;
			current_oam_state = msgData.intrSubType;
			printf("[EPON_OAM] Line change from O%d to O%d !\n", previous_oam_state, current_oam_state);

			if(current_oam_state == RTK_EPON_STATE_OAM_AUTH_SUCC)
				clear_oam_max_state();
			else{
				if(previous_oam_state < current_oam_state && current_oam_state > get_oam_max_state())
					set_oam_max_state(current_oam_state);
			}

			switch(current_oam_state)
			{
				case RTK_EPON_STATE_OAM_COMPLETE:
					if(previous_oam_state < RTK_EPON_STATE_OAM_COMPLETE)
					{
						printf("[EPON_OAM] OAM compelete!\n");
						handle_pon_configure_complete();
					}
					break;
				case RTK_EPON_STATE_OAM_AUTH_SUCC:
					printf("[EPON_OAM] loid auth successfully!\n");
#ifdef CONFIG_SUPPORT_PON_LINK_DOWN_PROMPT
					setup_dnsmasq(NULL);
#endif					
					break;
				case RTK_EPON_STATE_LOS:
				case RTK_EPON_STATE_MPCP_INIT:
					if((previous_oam_state == RTK_EPON_STATE_OAM_COMPLETE) || (previous_oam_state == RTK_EPON_STATE_OAM_AUTH_SUCC))
					{
						printf("[EPON_OAM] OAM lost!\n");
						handle_pon_configure_start();
#ifdef CONFIG_SUPPORT_PON_LINK_DOWN_PROMPT
						setup_dnsmasq(NULL);
#endif						
					}
					break;
				default:
					break;
			}
		}
		if (MSG_TYPE_EPON_EVENT == msgData.intrType)
		{
			unsigned int subType = msgData.intrSubType;
			printf("[EPON_OAM] oam event subtype[%d]\n", subType);
			switch(subType)
			{
				case 0: /* tr069 wan vlan config */
				{
					typedef struct oamTr069VlanConfig_s{
						unsigned short tagVlan;
						unsigned char tagPriority;
						unsigned char status;
					}oamTr069VlanConfig_t;
					oamTr069VlanConfig_t vlanconfig;
					memcpy(&vlanconfig, &msgData.intrBitMask, sizeof(oamTr069VlanConfig_t));
					printf("[EPON_OAM] tr069 wan config vlanId[%d] vlanPrio[%d] status[%d]\n", vlanconfig.tagVlan, vlanconfig.tagPriority, vlanconfig.status);
					tr069_wan_vlan_config(vlanconfig.tagVlan, vlanconfig.tagPriority, vlanconfig.status);
				}
					break;
				default:
					break;
			}
		}
#endif
    }
	return 0;
}
#endif


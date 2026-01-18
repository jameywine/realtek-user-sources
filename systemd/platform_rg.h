#ifndef PLATFORM_H
#define PLATFORM_H

#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
#include <module/gpon/gpon.h>
#include <module/intr_bcaster/intr_bcaster.h>
#include <sys/types.h>
#include <sys/ipc.h> 
#include <sys/shm.h> 
#include <rtk/epon.h>
#include <module/gpon_pppoe_adv/gpon_pppoe_adv.h>

extern int pre_omci_configure_change;
extern int cur_omci_configure_change;
extern rtk_gpon_fsm_status_t previous_omci_link_state;
extern rtk_gpon_fsm_status_t current_omci_link_state;
extern int omci_disable_flag;
#if defined(CONFIG_EPON_FEATURE)
extern rtk_epon_fsm_status_t previous_oam_state;
extern rtk_epon_fsm_status_t current_oam_state;
#endif

#endif

#ifdef CONFIG_TR142_MODULE
#include <rtk/rtk_tr142.h>
#endif

#if defined(CONFIG_IPV6)
typedef enum { WANIF_IPV6_ADDR , GATEWAY_IPV6_ADDR, LANIF_IPV6_ADDR} IPV6_ADDR_KIND;
int saveIPv6Address(MIB_CE_ATM_VC_T *pEntry, int index, struct in6_addr *ip6addr, int prefixlen, int kindOfAddr);
int clearIPv6Address(MIB_CE_ATM_VC_T *pEntry, int index, struct in6_addr *ip6addr, int prefixlen, int kindOfAddr);
#if defined(DUAL_STACK_LITE)
int getATM_VC_ENTRY_enable_dslite(MIB_CE_ATM_VC_T *pEntry, int *entry_index);
#endif
#endif

#if defined(CONFIG_PON_LINKCHANGE_EVENT) || defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT) || defined(CONFIG_EPON_FEATURE)
unsigned int get_omci_complete_event_shm( void );
int intr_socket_recv(int fd, intrBcasterMsg_t *pMsgData);
int read_omci_and_oam_event(int gIntrSocketFd);
#endif

#if defined(CONFIG_PON_CONFIGURATION_COMPLETE_EVENT)
//copy form OMCI 
// define event type
typedef enum {
	OMCI_EVENT_TYPE_CFG_CHANGE	= 0,
	OMCI_EVENT_TYPE_SW_DOWNLOAD,
	OMCI_EVENT_TYPE_LOID_AUTHENTICATION,
	OMCI_EVENT_TYPE_NTP_DATETIME,
	OMCI_EVENT_TYPE_RESTORE,
	OMCI_EVENT_TYPE_SET_PORT80_MODE,
	OMCI_EVENT_TYPE_REBOOT,
} omci_event_type_t;
#endif

typedef enum {
	OMCI_MODE_DISCARD = 0,
	OMCI_MODE_FORWARD
} 	ME65305_MODE;
typedef enum {
	OMCI_PROTOCOL_HTTP = 1
} 	ME65305_PROTOCOL;

#if defined(CONFIG_SECONDARY_IP)
int handle_ip_alias_for_RG(char *ifname, int ipver, int set);
#endif
#endif // PLATFORM_H


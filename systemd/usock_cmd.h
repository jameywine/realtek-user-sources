#ifndef INCLUDE_CMD_H
#define INCLUDE_CMD_H
#include <rtk/utility.h>
#include <time.h>
#include <signal.h>

#define DBG(level, fmt, ...) if (Log2Stderr>level) fprintf(stderr, "<%s:%d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

typedef struct {
	char *cmd_name;
	int (*cmd_func)(int argc, char *argv[]); /* return value should > 0, if callback function done success! */
	char *opt_str;
	char *desc_str;
} systemd_usock_cmd_table_t;

extern systemd_usock_cmd_table_t systemd_usock_cmd_table[];
extern int systemd_usock_cmd_table_size;

#if defined(CONFIG_EPON_FEATURE)
typedef struct {
	char *cmd_name;
	int (*cmd_func)(int argc, char *argv[]); /* return value should > 0, if callback function done success! */
	char *opt_str;
	char *desc_str;
} eponoamd_usock_cmd_table_t;

extern eponoamd_usock_cmd_table_t eponoamd_usock_cmd_table[];
extern int eponoamd_usock_cmd_table_size;
#endif

extern int Log2Stderr;

enum timer_table_event{
	TIMER_TBL_MIB_UPDATE_DELAY=0,
	TIMER_TBL_RESTART_SAMBA,
	TIMER_TBL_RESTART_OSGI_PERMISSION,
	TIMER_TBL_RESTART_DNS
};

typedef struct {
	timer_t timerid;
	enum timer_table_event eid;
	void (*handle)(union sigval v);
	int interval;
}timer_table_t;


#define 	TIMER_DELAY_MIB_CONFIG 5
#define 	TIMER_DELAY_SMBD 5
#define 	TIMER_DELAY_OSGI_PERMISSION 5
#define 	TIMER_DELAY_DNS 5

#ifdef CONFIG_USER_DHCP_ISC
int check_iapd_lan(char *iapd_addr, int plen, char *wanif);
#ifdef CONFIG_USER_RADVD
int doDelegation(const char *dhclient6_lease_file);
#endif
#endif

#ifdef CONFIG_USER_PHDDNS
void startDdnsc(struct ddns_info tinfo);
void stopDdnsc(struct ddns_info tinfo);
#endif
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
int do_restart_dnsrelay_func(void);
#endif
void setup_dnsmasq(char* ifname);

#ifndef MAX_SEND_SIZE
#define MAX_SEND_SIZE	4096
#endif

#if defined(CONFIG_USER_PPPD)
#include <netinet/if_ether.h>
#include <errno.h>
#include <sys/ioctl.h>
int do_update_ppp_session_id(int argc, char *argv[]);
int do_disconn_old_ppp_session(int argc, char *argv[]);
#if defined(CONFIG_USER_RTK_SYSCONF) && defined(CONFIG_USER_PPPOMODEM)
int do_dialup_modem(int argc, char *argv[]);
int do_modem_link_down(int argc, char *argv[]);
#endif
#if defined(CONFIG_SUPPORT_AUTO_DIAG)
int do_update_simu_result_file(int argc, char *argv[]);
#ifdef CONFIG_IPV6
int do_update_simu_result_file_ipv6(int argc, char *argv[]);
#endif
#endif
int do_update_ppp_error_code(int argc, char *argv[]);
int do_reserved_ppp_last_error_file(int argc, char *argv[]);
#if defined(CONFIG_USER_PPTP_CLIENT) || defined(CONFIG_USER_XL2TPD)
int do_update_vpn_def_rt(int argc, char *argv[]);
#endif
#endif
#ifdef ARP_LOOP_DETECTION
void link_change_notify_to_map_checker(char *ifname);
#endif

#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
int do_restart_interface_group_dhcpd(int argc, char *argv[]);
#endif
#ifdef EMBED
int do_killproc(int argc, char *argv[]);
int do_file2xml(int argc, char *argv[]);
int do_xml2file(int argc, char *argv[]);
#endif
#endif //INCLUDE_CMD_H

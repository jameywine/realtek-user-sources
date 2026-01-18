#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "usock_cmd.h"
#include <rtk/utility.h>
#include <rtk/subr_net.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#if defined(CONFIG_00R0) && defined(USER_WEB_WIZARD)
#include "rtk/gpon.h"
#endif
#include <pthread.h>
#include <crypt.h>
#ifdef CONFIG_USER_SAMBA
#include <time.h>
#endif
#ifdef CONFIG_NET_IPGRE
#include <linux/route.h>
#endif

#if defined(CONFIG_USER_RTK_RAMONITOR) && defined(CONFIG_USER_RTK_IPV6_WAN_AUTO_DETECT)
int do_ipv6_auto_detect(int argc, char *argv[]);
#endif
#ifdef CONFIG_USER_DHCP_ISC
int do_ipv6_iapd(int argc, char *argv[]);
int do_rm_ipv6_iapd(int argc, char *argv[]);
#ifdef CONFIG_USER_DHCPV6_ISC_DHCP411
int do_ipv6_iapd_by_leasefile(int argc, char *argv[]);
int do_rm_ipv6_iapd_by_leasefile(int argc, char *argv[]);
#endif

#if 0
#ifdef CONFIG_USER_WIDE_DHCPV6
int do_restart_multi_wide_dhcp6s(int argc, char *argv[]);
#endif
#endif

#endif /* end of CONFIG_USER_DHCP_ISC */
#ifdef CONFIG_USER_RADVD
int do_ipv6_radvd(int argc, char *argv[]);
#endif
#ifdef CONFIG_IPV6
int do_LanV6Server(int argc, char *argv[]);
#endif
#ifdef DUAL_STACK_LITE
int do_ipv6_aftr(int argc, char *argv[]);
#endif

#ifdef CONFIG_USER_DDNS
int do_ddns_ctrl(int argc, char *argv[]);
#endif
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
int do_restart_dnsrelay_delay(char* intf);
#endif
int do_restart_dnsrelay(int argc, char *argv[]);
#ifdef CONFIG_NET_IPGRE
int do_set_gre(int argc, char *argv[]);
#endif
#ifdef CONFIG_USER_MAP_E
int do_mape_static_mode(int argc, char *argv[]);
int do_mape_dhcp_mode(int argc, char *argv[]);
#endif
#ifdef CONFIG_USER_MAP_T
int do_mapt_static_mode(int argc, char *argv[]);
int do_mapt_dhcp_mode(int argc, char *argv[]);
#endif
int do_update_user_account(int argc, char *argv[]);
int do_write_boa_passwd_file(int argc, char *argv[]);
int do_mib_update_delay(int argc, char *argv[]);
#ifdef CONFIG_USER_SAMBA
int do_restart_samba(int argc, char *argv[]);
#endif
#if defined(CONFIG_APACHE_FELIX_FRAMEWORK)
int do_restart_osgi_permission(int argc, char *argv[]);
#endif
#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
int do_web_change_process(int argc, char *argv[]);
#endif
#if defined(CONFIG_IPV6) &&(defined(CONFIG_USER_RADVD)||defined(CONFIG_USER_DHCP_ISC))
int do_rm_ipv6_config(int argc, char *argv[]);
#endif
#if defined(CONFIG_USER_IP_QOS)
int do_ipqos_restart(int argc, char *argv[]);
#endif

extern int getATM_VC_ENTRY_byName(char *pIfname, MIB_CE_ATM_VC_T *pEntry, int *entry_index);

#if defined(CONFIG_USER_RTK_RAMONITOR) && defined(CONFIG_USER_RTK_IPV6_WAN_AUTO_DETECT)
int trigger_ipv6_start(int wan_ifindex, char *wan_inf)
{

	MIB_CE_ATM_VC_Tp ret=NULL;
	MIB_CE_ATM_VC_T vc_entry = {0};
	unsigned  char  dhcpv6_type=0;
	unsigned  char  dhcpv6_mode=0;
	
	ret = getATMVCEntryByIfIndex(wan_ifindex, &vc_entry);
	if (ret==NULL)
	{
		DBG(LOG_ERR, "%s: with wan %s failed!!!\n", __FUNCTION__, wan_inf);
		return -1;
	}

	if (!mib_get_s(MIB_DHCPV6_MODE, (void *)&dhcpv6_mode, sizeof(dhcpv6_mode))){
		DBG(LOG_ERR, "[%s:%d] Error!! Get LAN  DHCPv6 server  mode failed\n",__func__,__LINE__);
		return -1;
	}

	if (!mib_get_s(MIB_DHCPV6S_TYPE, (void *)&dhcpv6_type, sizeof(dhcpv6_type)) ){
		DBG(LOG_ERR, "[%s:%d] Error!! Get LAN  DHCPv6 server  type failed\n",__func__,__LINE__);
		return -1;
	}
	
	if ((vc_entry.AddrMode == IPV6_WAN_AUTO_DETECT_MODE)
#ifdef CONFIG_USER_RTK_RA_DELEGATION
		|| ((vc_entry.AddrMode == IPV6_WAN_AUTO) && (!(vc_entry.Ipv6DhcpRequest & M_DHCPv6_REQ_IAPD))&&
			(dhcpv6_mode == DHCP_LAN_SERVER ) && (dhcpv6_type == DHCPV6S_TYPE_RA_DELEGATION))
#endif
	)
	{
		if (startIPv6AutoDetect(&vc_entry) < 0)
		{
			DBG(LOG_ERR, "%s:startIPv6AutoDetect failed!!!\n", __FUNCTION__);
			return -1;
		}
	}
	else
		DBG(LOG_ERR, "%s: %s not IPV6_WAN_AUTO_DETECT_MODE!!!\n", __FUNCTION__, wan_inf);

	return 1;
}
#ifdef CONFIG_USER_RTK_BRIDGE_MODE 
int trigger_br_ipv6_start(char *br_inf)
{
	startBR_IP_for_V6(br_inf);
	return 0;
}
#endif
#endif

int do_ipv6_auto_detect(int argc, char *argv[])
{
#if defined(CONFIG_USER_RTK_RAMONITOR) && defined(CONFIG_USER_RTK_IPV6_WAN_AUTO_DETECT)
	int wan_ifIndex;

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	if((getOpMode()==BRIDGE_MODE) && (strncmp(BRIF,argv[1], 3) ==0))
	{
		trigger_br_ipv6_start(argv[1]);
		return 1;
	}
#endif
	wan_ifIndex = getIfIndexByName(argv[1]);
	if (wan_ifIndex != DUMMY_IFINDEX)
		trigger_ipv6_start(wan_ifIndex, argv[1]);
	else
		return -1;
#endif
	return 1;
}

#ifdef CONFIG_USER_DHCP_ISC
int do_ipv6_iapd(int argc, char *argv[])
{
	char dhcpv6_client_lease_path[64] = {0};

	if (argc < 3)
		return -1;

	snprintf(dhcpv6_client_lease_path, 64, "%s.%s", PATH_DHCLIENT6_LEASE, argv[2]);
	/* Update the latest lease file to /var/prefix_info */
	va_cmd("/bin/cp", 2, 1, dhcpv6_client_lease_path, "/var/prefix_info");
	DBG(LOG_DEBUG,"lease_path =%s\n", dhcpv6_client_lease_path);
#if defined(CONFIG_USER_RADVD)
	doDelegation(dhcpv6_client_lease_path);
#endif
	return 1;
}

/*
 * Check if the wan IAPD is used by LAN servers.
 * 0: not used by LAN IPv6 servers
 * 1: is used by LAN IPv6 servers
 */
int check_iapd_lan(char *iapd_addr, int plen, char *wanif)
{
	unsigned char ipv6PrefixMode=0;
	unsigned int wanconn=DUMMY_IFINDEX;
	DLG_INFO_T dlgInfo={0};
	char ifname[IFNAMSIZ];
	unsigned char leasefile[64];
	struct in6_addr addr6;

	/* printf("%s(%d): iapd=%s/%d, wanif=%s\n", __FUNCTION__, __LINE__, iapd_addr, plen, wanif); */
	mib_get_s(MIB_PREFIXINFO_PREFIX_MODE, (void *)&ipv6PrefixMode, sizeof(ipv6PrefixMode));
	if (ipv6PrefixMode != IPV6_PREFIX_DELEGATION)
		return 0;
	mib_get_s(MIB_PREFIXINFO_DELEGATED_WANCONN, (void *)&wanconn, sizeof(wanconn));
	if (wanconn == DUMMY_IFINDEX) { // auto mode, get lease from most-recently leasefile.
		if (!(getLeasesInfo("/var/prefix_info", &dlgInfo) & LEASE_GET_IAPD))
			return 0;
		strncpy(ifname, dlgInfo.wanIfname, IFNAMSIZ);
		ifname[IFNAMSIZ-1] = '\0';
	}
	else { // get lease of selected wan
		ifGetName(wanconn, ifname, sizeof(ifname));
	}
	/* printf("%s(%d): This wan is %s, and LAN servers use %s IAPD\n", __FUNCTION__, __LINE__, wanif, ifname); */
	if (strcmp(wanif, ifname))
		return 0; // not for LAN servers
	snprintf(leasefile, 64, "%s.%s", PATH_DHCLIENT6_LEASE, wanif);
	/* Checking leasefile for IAPD */
	if (getLeasesInfo(leasefile,&dlgInfo) & LEASE_GET_IAPD) {
		inet_pton(PF_INET6, iapd_addr, &addr6);
		/* compare 64 prefix-bit */
		if (memcmp(dlgInfo.prefixIP, &addr6, 8))
			return 0;
	}
	else
		return 0;
	return 1;
}

/*
 *	Deprecate old DHCPc6 iapd.
 *	# sysconf rm_ipv6_iapd [ip6_prefix] [inf]
 */
int do_rm_ipv6_iapd(int argc, char *argv[])
{
	char *pStr;
	struct in6_addr targetIp;
	int i;
	unsigned char devAddr[MAC_ADDR_LEN];
	unsigned char meui64[8];
	unsigned char s_prefix[64];
	unsigned char ip6Addr[INET6_ADDRSTRLEN] = { 0 };

	int prefixlen;
#ifdef CONFIG_RTK_IPV6_LOGO_TEST
	unsigned char logoTestMode = 0;
#endif

	/* Delete LAN IPv6 IP */
	pStr = strchr(argv[1], '/');
	if (pStr==NULL)
		return -1;
	*pStr=0;
	prefixlen = atoi(pStr+1);
	inet_pton(PF_INET6, argv[1], &targetIp);
	mib_get(MIB_ELAN_MAC_ADDR, (void *)devAddr);
	mac_meui64(devAddr, meui64);
	for (i=0; i<8; i++)
		targetIp.s6_addr[i+8] = meui64[i];
	inet_ntop(PF_INET6, &targetIp, ip6Addr, sizeof(ip6Addr));
	snprintf(s_prefix, sizeof(s_prefix), "%s/64", ip6Addr);
	printf("Delete the LAN IP associated with old Prefix Delegation: %s\n", s_prefix);
	/* ip -6 addr del [old_iapd] dev [inf] */
	va_cmd("/bin/ip", 6, 1, "-6", "addr", "del", s_prefix, "dev", LANIF);

	/* check LAN-side IPv6 configuration for this IAPD */
	if (check_iapd_lan(argv[1], prefixlen, argv[2])) {
		// Kill LAN RA for iapd
		kill_by_pidfile((const char *)RADVD_PID, SIGTERM);

#if defined(CONFIG_RTK_IPV6_LOGO_TEST)  && defined(CONFIG_USER_DHCPV6_ISC_DHCP441)
		/*WAN-RFC3633 Test CERouter 1.2.9 : Reception of A Reply Message for Prefix Delegation	28	Part C : Prefix Lifetime
		* LAN-RFC7084 Test CERouter 2.7.3 : No Prefix Delegated  8	Part B : IA_PD Prefix time out
		* WAN PD lifetime expired, need re-delegate lan device, and LAN RA lifetime should be 0 
		*/			
		DNS_V6_INFO_T dnsV6Info = {0};
		PREFIX_V6_INFO_T prefixInfo = {0};
		if( mib_get_s( MIB_V6_LOGO_TEST_MODE, (void *)&logoTestMode, sizeof(logoTestMode))){
			if(logoTestMode == 3){ //CE_ROUTER mode
				setup_radvd_conf_by_lan_ifname((char *)BRIF, &dnsV6Info, &prefixInfo);
				if(rename(RADVD_CONF_TMP, RADVD_CONF) != 0) /* change /var/radvd.conf.tmp --> /var/radvd.conf */
					printf("Unable to rename the file: %s %d\n", __func__, __LINE__);
				kill_and_do_radvd();
			}
		}
#else
		// Kill LAN Dhcpv6 server for iapd
		kill_by_pidfile((const char*)DHCPSERVER6PID, SIGTERM);
#endif
	}
	return 1;
}

#ifdef CONFIG_USER_DHCPV6_ISC_DHCP411
int do_ipv6_iapd_by_leasefile(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

	DBG(LOG_DEBUG,"lease_path =%s\n", argv[1]);
	/* Update the latest lease file to /var/prefix_info */
	va_cmd("/bin/cp", 2, 1, argv[1], "/var/prefix_info");
	doDelegation(argv[1]);
	return 1;
}

int do_rm_ipv6_iapd_by_leasefile(int argc, char *argv[])
{
	char wan_inf[IFNAMSIZ] = {0};
	char *tmp_ptr = NULL;
	MIB_CE_ATM_VC_T Entry = {0};

	if (argc < 2)
		return -1;
	DBG(LOG_DEBUG,"lease_path =%s\n", argv[1]);

	if ((tmp_ptr = strstr(argv[1], PATH_DHCLIENT6_LEASE)) == NULL)
	{
		DBG(LOG_ERR, "%s: parser lease file %s failed!!!\n", __FUNCTION__,  argv[1]);
		return -1;
	}
	snprintf(wan_inf, sizeof(wan_inf), "%s", tmp_ptr + strlen(PATH_DHCLIENT6_LEASE) + 1); // . need to pass
	if (!(getATMVCEntryByIfName(wan_inf, &Entry)))
	{
		printf("Error! Could not get MIB entry info from wanconn %s!\n", wan_inf);
		DBG(LOG_ERR, "%s: Error! Could not get Entry info from %s!!!\n", __FUNCTION__, wan_inf);
		return -1;
	}

	del_ipv6_global_lan_ip_by_wan(BRIF, &Entry);

	return 1;
}

#endif

#if 0
#ifdef CONFIG_USER_WIDE_DHCPV6
int do_restart_multi_wide_dhcp6s(int argc, char *argv[])
{
	DBG(LOG_DEBUG,"%s\n", __FUNCTION__);
	restart_multi_wide_Dhcp6sService(1);
	return 1;
}
#endif
#endif
#endif /* end of CONFIG_USER_DHCP_ISC */
#if defined(CONFIG_IPV6) &&(defined(CONFIG_USER_RADVD)||defined(CONFIG_USER_DHCP_ISC))
int isGetPDfromThisWan(char *ifname)
{
	FILE *fp;
	char temps[0x100];
	char *str, *endStr;
	char ifIndex_str[16]={0};
	int ret=0;
	int offset=0;

	if ((fp = fopen("/var/prefix_info", "r")) == NULL)
	{
		printf("Open /var/prefix_info fail!\n");
		return 0;
	}

	while (fgets(temps,0x100,fp))
	{
		if (temps[strlen(temps)-1]=='\n')
			temps[strlen(temps)-1] = 0;

		// Get interface
		if ( str=strstr(temps, "interface") )
		{
			offset = strlen("interface")+2;
			if ( endStr=strchr(str+offset, '"')) {
				*endStr=0;
				sscanf(str+offset, "%s", &ifIndex_str);
			}
		}

		if(strcmp(ifname,ifIndex_str)==0)
		{
			ret=1;
		}
		else
		{
			ret=0;
		}

	}
	fclose(fp);

	return ret;
}

int do_rm_ipv6_config(int argc, char *argv[])
{
	unsigned char vChar;
	MIB_CE_ATM_VC_T Entry = {0};

	if(isGetPDfromThisWan(argv[1])==0)
		return 0;

	if (!(getATMVCEntryByIfName(argv[1], &Entry)))
	{
		DBG(LOG_ERR, "%s: Error! Could not get Entry info from %s!!!\n", __FUNCTION__, argv[1]);
		return -1;
	}

	del_ipv6_global_lan_ip_by_wan(BRIF, &Entry);

#ifdef DHCPV6_ISC_DHCP_4XX
	//del dhcpd info
	mib_get_s(MIB_DHCPV6_MODE, (void *)&vChar, sizeof(vChar));
	if(vChar == DHCP_LAN_SERVER)
	{
		if (access(DHCPDV6_CONF, F_OK) == 0)
			unlink(DHCPDV6_CONF);

		kill_by_pidfile((const char *)DHCPSERVER6PID, SIGTERM);
	}
#endif

#ifdef CONFIG_USER_RADVD
	//del radvd info
	mib_get_s(MIB_V6_RADVD_PREFIX_MODE, (void *)&vChar, sizeof(vChar));
	if ( vChar == RADVD_MODE_AUTO )
	{
		if (access("/var/prefix_info", F_OK) == 0)
			unlink("/var/prefix_info");
		kill_by_pidfile((const char *)RADVD_PID, SIGTERM);
	}
#endif

	return 1;
}
#endif

#ifdef CONFIG_USER_RADVD
int do_ipv6_radvd(int argc, char *argv[])
{
	if (argc < 1)
		return -1;
	DBG(LOG_DEBUG, "Restart radvd!\n");

	kill_and_do_radvd();
	return 1;
}
#endif

#ifdef CONFIG_IPV6
void do_cleanLanV6Server(void);
void do_restartLanV6Server(void)
{
	unsigned char IPv6Enable=0,radvdEnable=0;
	char tmpBuf[100]= {0};
#ifdef CONFIG_RTK_IPV6_LOGO_TEST
	unsigned char logoTestMode = 0;
#endif

	printf("%s - %d\n", __FUNCTION__, __LINE__);

	do_cleanLanV6Server();

#ifdef CONFIG_RTK_IPV6_LOGO_TEST
	if( mib_get_s( MIB_V6_LOGO_TEST_MODE, (void *)&logoTestMode, sizeof(logoTestMode))){
		if(logoTestMode == 3){ //CE_ROUTER mode
			clear_CERouter_firewall();
			setup_CERouter_firewall();
		}
	}
#endif

	mib_get_s(MIB_V6_IPV6_ENABLE, (void *)&IPv6Enable, sizeof(IPv6Enable));
	if(IPv6Enable){
		if (mib_get_s(MIB_IPV6_LAN_LLA_IP_ADDR, (void *)tmpBuf, sizeof(tmpBuf)) != 0) {
			char cmdBuf[48];
			if (tmpBuf[0] != '\0') {  // It is static config LLA IP
				delOrgLanLinklocalIPv6Address();
				setLanLinkLocalIPv6Address();
			}
		}
	}
#ifdef CONFIG_USER_RADVD
	restartRadvd();
#endif
#ifdef DHCPV6_ISC_DHCP_4XX
	restart_default_dhcpv6_server();
#endif
#ifdef CONFIG_USER_MINIUPNPD
	// If no HTTP IPv6 address, miniupnpd will disable IPv6.
	// After set global address for br0, in order to HTTP IPv6 address given to control points. The miniupnpd must be restarted.
	restart_upnp(CONFIGALL, 0, 0, 0);
#endif
}

#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
void flush_interface_group_br_address()
{
	int i = 0, total = 0;
	MIB_L2BRIDGE_GROUP_T entry = {0};
	MIB_L2BRIDGE_GROUP_Tp pEntry = &entry;
	char brname[16] = {0};


	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++) {
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)pEntry))
			continue;
		if (pEntry->enable ==0 ) continue;
		if (pEntry->groupnum !=0 ) {
			sprintf(brname, "br%d", pEntry->groupnum);
			va_cmd("/bin/ip", 7, 1, "-6", "address", "flush" , "dev", brname, "scope",  "global");
		}
	}
}
#endif

void do_cleanLanV6Server(void)
{
	printf("%s - %d\n", __FUNCTION__, __LINE__);

#ifdef CONFIG_USER_RADVD
	clean_radvd();
#endif
#ifdef DHCPV6_ISC_DHCP_4XX
	clean_dhcpd6();
#endif

	/* when flush br0 global ipaddr, it will trgger radvd send RA
	 * if br0 enable autoconf, kernel will assign SLAAC address
	 * So, it should shutdown radvd server first */
	va_cmd("/bin/ip", 7, 1, "-6", "address", "flush" , "dev", LANIF, "scope",  "global");
#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
	flush_interface_group_br_address();
#endif
}

int do_LanV6Server(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

	DBG(LOG_DEBUG, "%s LanV6Server!\n", argv[1]);
	if(!strncasecmp(argv[1], "restart", strlen("restart")+1))
	{
		do_restartLanV6Server();
	}
	else if(!strncasecmp(argv[1], "clean", strlen("clean")+1))
	{
		do_cleanLanV6Server();
	}
	else
	{
		DBG(LOG_ERR, "unknown parameter(%s)!\n", argv[1]);
	}

	return 1;
}
#endif

#if defined(CONFIG_USER_DHCP_ISC) && defined(CONFIG_USER_RADVD)
int doDelegation(const char *dhclient6_lease_file)
{
	int ret = 0, entry_index = 0;
	char IPv6Enable = 0;
	char *temp_wan_inf_p = NULL;
	char wan_infname[IFNAMSIZ] = {0};
	char cmd[128] = {0};
	MIB_CE_ATM_VC_T Entry;

	mib_get_s(MIB_V6_IPV6_ENABLE, (void *)&IPv6Enable, sizeof(IPv6Enable));
	if (IPv6Enable == 0)
		return 0;

	printf("[%s:%d] for lease file = %s\n",__func__,__LINE__, dhclient6_lease_file);
	/* RFC 7084 G-3, before acquired DHCPv6 reply, we can't do forwarding. */
	if ((temp_wan_inf_p = strstr(dhclient6_lease_file, PATH_DHCLIENT6_LEASE)))
	{
		temp_wan_inf_p += (strlen(PATH_DHCLIENT6_LEASE) + 1); // . need to pass
		snprintf(wan_infname, IFNAMSIZ, "%s", temp_wan_inf_p);
	}

	//update new lan global IP with this lease file's PD 
	//And this IP also will be deleted in del_ipv6_global_lan_ip_by_wan() which called by stopIP_PPP_for_V6()
	save_lan_global_ip_by_lease_file((char *)dhclient6_lease_file, (char *)BRIF);

	restartLanV6Server();

	//Because we need to handle this wan PD route for each wan of policy route. 
	ret = getATM_VC_ENTRY_byName(wan_infname, &Entry, &entry_index);
	if (!ret)
	{
		set_ipv6_policy_route(&Entry, 2);
	}
	return 1;
}
#endif

int rtk_util_check_kill_process()
{
	if(!access("/tmp/killprocess", F_OK)){
		return 1;
	}
	return 0;
}

#ifdef CONFIG_USER_PHDDNS
void stop_phddns_service(char *ifname)
{
	char buf[500] = {0};
	char *intf = NULL;

	if(ifname == NULL || !strcmp(ifname, "all")){
		intf = "*";
	}
	else intf = ifname;

	sprintf(buf, "/bin/sh -c 'for i in `/bin/ls /var/run/ddns_oray.*.%s.pid 2> /dev/null`; \
				do p=`/bin/cat $i`; echo \"kill phddns($p)\"; kill -9 $p; rm $i; done'"
				, intf);
	system(buf);
}

void ddnsC_phddns(MIB_CE_DDNS_Tp pEntry)
{
	char pid_file[256] = {0}, host[64]={0};
	const char *intf;
	int pid;
	if(pEntry == NULL) return;
	// Check all variables that updatedd need
	if ( pEntry->username[0] == 0 ) {
		printf("ddnsC_phddns: username/email is NULL!!\n");
		return;
	}

	if ( pEntry->password[0] == 0 ) {
		printf("ddnsC_phddns: password/key is NULL!!\n");
		return;
	}
	intf = (pEntry->interface[0] == 0 || strcmp("Any", pEntry->interface) == 0) ? "any": (const char *)pEntry->interface;
	sprintf(pid_file, "/var/run/ddns_oray.%s.%s.pid", pEntry->username, intf);

	if((pid = read_pid(pid_file)) > 0)
	{
		//printf("ddnsC_phddns: service already exists\n");
		kill(pid, SIGKILL);
		unlink(pid_file);
	}

	if(pEntry->ServicePort)
		sprintf(host, "phddns60.oray.net:%d", pEntry->ServicePort);
	else
		sprintf(host, "phddns60.oray.net");

	va_niced_cmd("/bin/phddns", 11, 0, "-H", host, "-U", pEntry->username, "-P", pEntry->password,
				"-I", intf, "-PD", pid_file, "-d");
}
#endif

#ifdef CONFIG_USER_DDNS
void ddnsC(struct ddns_info *tinfo)
{
	unsigned int entryNum, i, j;
	char account[70];
	MIB_CE_DDNS_T Entry;
	struct in_addr inAddr;    // Mason Yu. Specify IP Address
	char *itfIP;
	char provider[10] = {0};
	FILE *fp=NULL;
	char statusFile[32], servicePortStr[8]={0};
	
#ifdef CONFIG_IPV6
	struct ipv6_ifaddr ip6_addr[6];
	unsigned char itfIPv6[64];
#endif

	entryNum = mib_chain_total(MIB_DDNS_TBL);

	for (i=0; i<entryNum; i++) {
		char getV4IP=0;
#ifdef CONFIG_IPV6
		char count=0, getV6IP=0;
		int num=0;
#endif

		if (!mib_chain_get(MIB_DDNS_TBL, i, (void *)&Entry))
		{
			printf("ddnsC:Get chain record error!\n");
			continue;
		}
#ifdef CONFIG_USER_PHDDNS
		if(!strcasecmp(Entry.provider, "oray") &&
			(strcmp(tinfo->ifname, Entry.interface) == 0 || strcmp(tinfo->ifname, "all") == 0)
		){
			if(Entry.Enabled) ddnsC_phddns(&Entry);
			continue;
		}
#endif
		// Check all variables that updatedd need
		if ( strlen(Entry.username) == 0 ) {
			printf("ddnsC: username/email is NULL!!\n");
			continue;
		}

		if ( strlen(Entry.password) == 0 ) {
			printf("ddnsC: password/key is NULL!!\n");
			continue;
		}

		if ( strlen(Entry.hostname) == 0 ) {
			printf("ddnsC: Hostname is NULL!!\n");
			continue;
		}

		if ( strlen(Entry.interface) == 0 ) {
			printf("ddnsC: Interface is NULL!!\n");
			continue;
		}

		if ( Entry.Enabled != 1 ) {
			printf("ddnsC: The account is disabled!!\n");
			continue;
		}

		for(j = 0 ; Entry.provider[j] ; j++)
			provider[j] = tolower(Entry.provider[j]);
		if ( strcmp(Entry.provider, "dyndns") == 0 || strcmp(Entry.provider, "tzo") == 0 || strcmp(Entry.provider, "noip") == 0
			|| strcmp(provider, "oray") == 0) {
			sprintf(account, "%s:%s", Entry.username, Entry.password);
		}else {
			//sprintf(account, "%s:%s", Entry.email, Entry.key);
			printf("ddnsC: Not support this provider\n");
			syslog(LOG_INFO, "ddnsC: Not support this provider %s\n", Entry.provider);
			continue;
		}

		if(Entry.ServicePort == 0){
			sprintf(servicePortStr, "%d", 80);
		}
		else{
			sprintf(servicePortStr, "%d", Entry.ServicePort);
		}

		if (strcmp("Any", Entry.interface) == 0) {
			if ( rtk_util_check_kill_process()==0 ) {
				// updatedd dyndns yufc:663333 mason2.dyndns.info
				va_niced_cmd("/bin/updatedd", 3, 0, Entry.provider, account, Entry.hostname);
			}
		}
		else { // Specify IP Address
			if ( (strcmp(tinfo->ifname, Entry.interface) != 0) && (strcmp(tinfo->ifname, "all") != 0) ) {
				printf("ddnsC: This rule is for %s not for %s rule!!\n", Entry.interface, tinfo->ifname);

				//delete the last update status
				snprintf(statusFile, sizeof(statusFile), "/var/%s.txt", Entry.hostname);
				fp = fopen(statusFile, "r");
				if(fp){
					fclose(fp);
					unlink(statusFile);
				}
				continue;
			}
			
			// For IPv4
			if ( tinfo->ipversion & IPVER_IPV4 ) {
				if (getInAddr(Entry.interface, IP_ADDR, (void *)&inAddr) == 1) {
					itfIP = inet_ntoa(inAddr);
					getV4IP = 1;
					printf("ddnsC: The %s IPv4 address is %s\n", Entry.interface, itfIP);
				}
				else {
					printf("ddnsC: Can not get IPv4 address for %s interface\n", Entry.interface);
					//continue;
				}
			}

#ifdef CONFIG_IPV6
			// For IPv6
			// only support IPv6 DDNS on dual stack(must go ipv4 connection).		
			if (tinfo->ipversion == IPVER_IPV4_IPV6 ) {
				// for IPv6 PPP dynamically
				if (strncmp(tinfo->ifname, ALIASNAME_PPP, strlen(ALIASNAME_PPP)) == 0) {
					while ((getifip6(Entry.interface, IPV6_ADDR_UNICAST, ip6_addr, 6) ==0) && (num < 5))
					{
						printf("ddnsC: Can not get IPv6 PPP address for %s interface\n", Entry.interface);
						sleep(3);
						num++;
					}
					if ( num != 5) {
						inet_ntop(PF_INET6, &ip6_addr[0].addr, itfIPv6, INET6_ADDRSTRLEN);
						getV6IP = 1;
						printf("ddnsC: The %s IPv6 address is %s\n", Entry.interface, itfIPv6);
					}
				}
				// For static link or  all interface update
				else
				{
					count=getifip6(Entry.interface, IPV6_ADDR_UNICAST, ip6_addr, 6);
					if (count) {
							inet_ntop(PF_INET6, &ip6_addr[0].addr, itfIPv6, INET6_ADDRSTRLEN);
							getV6IP = 1;
							printf("ddnsC: The %s IPv6 address is %s\n", Entry.interface, itfIPv6);
					}
					else {
						printf("ddnsC: Can not get IPv6 address for %s interface\n", Entry.interface);
						//continue;
					}
				}
			}
#endif

			if ( rtk_util_check_kill_process()==0 ) {
#ifdef CONFIG_IPV6
				if (getV4IP || getV6IP) {
					printf("ddnsC: Start updatedd with %s interface\n", Entry.interface);
					syslog(LOG_INFO, "ddnsC: %s Start updatedd - provider is %s\n", tinfo->ifname, Entry.provider);
				}
				//printf("ddnsC:getV4IP %d, getV6IP %d, itfIP %s, provider %s, account %s, servicePortStr %s, hostname %s \n", getV4IP, getV6IP, itfIP, Entry.provider, account, servicePortStr, Entry.hostname);
				if (getV4IP && getV6IP) {
					// updatedd dyndns -- -4 61.11.22.33 -6 2001:b010:7030:1a00:90:1a00:a2:8506 yufc:663333 mason2.dyndns.info
					if (strcmp(Entry.provider, "tzo") == 0)
						va_niced_cmd("/bin/updatedd", 8, 0, Entry.provider, "--", "-4", itfIP, "-6", itfIPv6, account, Entry.hostname);
					else
						va_niced_cmd("/bin/updatedd", 10, 0, Entry.provider, "--", "-4", itfIP, "-6", itfIPv6, "-p", servicePortStr, account, Entry.hostname);
				}
				else if (getV4IP) {
					// updatedd dyndns -- -4 61.11.22.33 yufc:663333 mason2.dyndns.info
					if (strcmp(Entry.provider, "tzo") == 0)
						va_niced_cmd("/bin/updatedd", 6, 0, Entry.provider, "--", "-4", itfIP, account, Entry.hostname);
					else
						va_niced_cmd("/bin/updatedd", 8, 0, Entry.provider, "--", "-4", itfIP, "-p", servicePortStr, account, Entry.hostname);
				}
#else
				if (getV4IP) {
					printf("ddnsC: Start updatedd with %s interface\n", Entry.interface);
					syslog(LOG_INFO, "ddnsC: %s Start updatedd - provider is %s\n", tinfo->ifname, Entry.provider);
				}
				if (getV4IP) {
					// updatedd dyndns -- -4 61.11.22.33 yufc:663333 mason2.dyndns.info
					if (strcmp(Entry.provider, "tzo") == 0)
						va_niced_cmd("/bin/updatedd", 6, 0, Entry.provider, "--", "-4", itfIP, account, Entry.hostname);
					else
						va_niced_cmd("/bin/updatedd", 8, 0, Entry.provider, "--", "-4", itfIP, "-p", servicePortStr, account, Entry.hostname);
				}
#endif
			}
		}
	}
}

void startDdnsc(struct ddns_info tinfo)
{
#ifdef CONFIG_E8B
	unsigned char ddnsEnable;
#endif

	//printf("startDdnsc: tinfo.ifname is %s. tinfo.ipversion is %d.\n", tinfo.ifname, tinfo.ipversion);
	ddnsC(&tinfo);
}

void stopDdnsc(struct ddns_info tinfo)
{
	char buf[500] = {0};
	char *intf = tinfo.ifname;
#ifdef CONFIG_USER_PHDDNS
	stop_phddns_service(intf);
#endif

	if(intf == NULL || !strcmp(intf, "all")){
		intf = "*";
	}
	
	sprintf(buf, "/bin/sh -c 'for i in `/bin/ls %s.*.%s.* 2> /dev/null`; \
				do p=`/bin/cat $i`; echo \"kill updatedd($p)\"; kill -9 $p; rm $i; done'"
				, DDNSC_PID, intf);
	system(buf);
}

int do_ddns_ctrl(int argc, char *argv[])
{
	struct ddns_info tinfo;
	memset(tinfo.ifname, 0, IFNAMSIZ);
	strncpy(tinfo.ifname, argv[1], IFNAMSIZ-1);
	tinfo.ipversion= atoi(argv[2]);

	if(atoi(argv[3]) == 1){ //start
		startDdnsc(tinfo);
	}
	else if(atoi(argv[3]) == 2){ //stop
		stopDdnsc(tinfo);
	}
	else{ //restart
		stopDdnsc(tinfo);
		startDdnsc(tinfo);
	}
	return 1;
}
#endif

#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
void send_restart_dnsmasq_msg(void)
{
	int client_sock;
	int enable=0;
	unsigned char send_buffer[WAN_PORT_AUTO_SELECTION_BUFFER_SIZE];

	mib_get_s(MIB_WAN_PORT_AUTO_SELECTION_ENABLE, (void *)&enable, sizeof(enable));
	if(enable==0)
		return;

	client_sock=rtk_create_unix_domain_socket(0, (const char *)WAN_PORT_AUTO_SELECTION_USOCKET, 0);
	if(client_sock<0)
		return;

	memset(send_buffer, 0, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE);
	snprintf(send_buffer, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE, "restart dnsmasq");

	send(client_sock, send_buffer, WAN_PORT_AUTO_SELECTION_BUFFER_SIZE, 0);

	close(client_sock);

	return;
}
#endif


#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
int do_restart_dnsrelay_func(void)
{
	unsigned char value[32];
	int dnsrelaypid=0, i;


#ifdef CONFIG_USER_MONITORD
	update_monitor_list_file((char *)DNSRELAY_PROCESS, 0);
#endif

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
		if(getOpMode()==BRIDGE_MODE)
		{
			//printf("\n%s:%d Don't start dnsmasq on bridge mode!\n",__FUNCTION__,__LINE__);
			return 0;
		}
#endif

	dnsrelaypid = read_pid((char*)DNSRELAYPID);

	//printf("\ndnsrelaypid=%d\n",dnsrelaypid);

	if(dnsrelaypid > 0)
        {
		kill(dnsrelaypid, SIGTERM);
		// Kaohj -- wait for process termination
                i = 0;
                while (kill(dnsrelaypid, 0) == 0 && i < 10) {
                        usleep(100000); i++;
						//printf("wait for DNSmasq process termination\n");
                }
                if(i >= 10 )
                        kill(dnsrelaypid, SIGKILL);
	}

	//waitpid(dnsrelaypid, &i, WNOHANG);

	if (startDnsRelay() == -1)
	{
		printf("restart DNS relay failed !\n");
		return -1;
	}

	// Mason Yu. We should exit this function until dnsmasq process is created.
	// in order to prevent double run dnsmasq. (dnsmasq: failed to create listening socket: Address already in use)
	i = 0;
	while (read_pid((char*)DNSRELAYPID) < 0 && i < 10) {
		usleep(10000); i++;
		//printf("wait for dnsmasq process is created\n");
	}

#ifdef CONFIG_USER_MONITORD
	update_monitor_list_file((char *)DNSRELAY_PROCESS, 1);
#endif

#ifdef CONFIG_USER_WAN_PORT_AUTO_SELECTION
	send_restart_dnsmasq_msg();
#endif

	return 1;
}
#endif

#ifdef CONFIG_USER_RTK_BRIDGE_MODE

#ifdef CONFIG_USER_RTK_RAMONITOR
struct callout_s del_Ipv6BrRDNSS_ch[MAX_RDNSS_NUM];
struct callout_s del_IPv6BrDNSSL_ch;

//Del dns server && search domain from /etc/resolv.conf
void delBrDNS_fn(void *dummy)
{
	char *key = dummy;
	char cmdBuf[128]={0};
	unsigned char op_mode=0;

	if (dummy ==NULL){
		DBG(LOG_DEBUG, "%s-%d arg err!\n",__func__,__LINE__);
		return;
	}

	mib_get_s(MIB_OP_MODE, (void *)&op_mode, sizeof(op_mode));
	if(op_mode==BRIDGE_MODE)
	{
		DBG(LOG_DEBUG, "[%s:%d]Del DNS info %s in %s\n", __func__,__LINE__, key,RESOLV);
		snprintf(cmdBuf, sizeof(cmdBuf), "sed -i '/%s/d' %s", key, RESOLV);
		va_cmd("/bin/sh", 2, 0, "-c", cmdBuf);
	}
	if (dummy)
	{
		free(dummy);
		dummy =NULL;
	}

	return;
}
#endif

int updateBridgeDns(char * br_ifname)
{	
	int retVal=0;
	FILE *fp=NULL, *dnsfp=NULL;
	unsigned char op_mode=0;
	char dns_line[64]={0};	
	char *pchar=NULL;
	char resolv_file_name[100]={0};
#ifdef CONFIG_USER_RTK_RAMONITOR
	//Birdge Mode, store RDNSS/DNSSL info to /etc/resolv.conf
	char *malloc_rdnss,*malloc_dnssl=NULL;
	unsigned int rdnss_lt= 0, dnssl_lt = 0;
	char rdnss[INET6_ADDRSTRLEN]={0}, dnssl[MAX_DNS_STRING_LEN]={0};
	char *pos = NULL;
	int index=0,j=0;
	int M_bit = -1, O_bit = -1;
	char rainfo_file_name[100]={0};
	FILE *fp_rainfo=NULL;
#endif

	mib_get_s(MIB_OP_MODE, (void *)&op_mode, sizeof(op_mode));	
	if(op_mode==BRIDGE_MODE)
	{
		if (strcmp(br_ifname, "all") == 0)
			br_ifname = (char *)BRIF;
		
		if (strcmp(br_ifname, BRIF) != 0) {
			return retVal;
		}

		if((dnsfp=fopen(RESOLV,"w"))!=NULL)
		{
			//IPv4 dns server
			snprintf(resolv_file_name, sizeof(resolv_file_name), "%s.%s",DNS_RESOLV,br_ifname );
			if((fp=fopen(resolv_file_name, "r"))!=NULL)
			{
				while(fgets(dns_line,sizeof(dns_line),fp))
				{
					if((pchar=strchr(dns_line, '@'))!=NULL)
					{
						*pchar='\0';						
						fprintf(dnsfp, "nameserver %s\n",dns_line);
					}
				}
				fclose(fp);
			}

			//IPv6 DNS
#ifndef CONFIG_USER_RTK_RAMONITOR
			memset(resolv_file_name, 0, sizeof(resolv_file_name));
			snprintf(resolv_file_name, sizeof(resolv_file_name), "%s.%s",DNS6_RESOLV,br_ifname );
			if((fp=fopen(resolv_file_name, "r"))!=NULL)
			{
				while(fgets(dns_line,sizeof(dns_line),fp))
				{
					if (strlen(dns_line)!=0)
					{
						fprintf(dnsfp, "nameserver %s",dns_line);
					}
				}
				fclose(fp);
			}
#else
			memset(rainfo_file_name, 0, sizeof(rainfo_file_name));
			snprintf(rainfo_file_name, sizeof(rainfo_file_name), "%s_%s",RA_INFO_FILE,br_ifname);
			if((fp_rainfo=fopen(rainfo_file_name, "r"))!=NULL){
				/* First get M O flag info. */
				while (fgets(dns_line, sizeof(dns_line), fp_rainfo) != NULL)
				{
					if ((pos = strstr(dns_line, RA_INFO_M_BIT_KEY)) != NULL)
					{
						M_bit = atoi(pos + strlen(RA_INFO_M_BIT_KEY));
						continue;
					}
					if ((pos = strstr(dns_line, RA_INFO_O_BIT_KEY)) != NULL)
					{
						O_bit = atoi(pos + strlen(RA_INFO_O_BIT_KEY));
						break;
					}
				}
				DBG(LOG_DEBUG, "[%s:%d] M_bit=%d, O_bit=%d\n",__func__,__LINE__,M_bit, O_bit);
				/* RFC4861 -- If the M flag is set, the O flag is redundant and
					can be ignored because DHCPv6 will return all
					available configuration information. */
				if (M_bit == 1)
					O_bit = 1;

				if (O_bit == 0){/* Trying to get DNS from RDNSS. */
					fseek(fp_rainfo, 0L, SEEK_SET);
					while(fgets(dns_line,sizeof(dns_line),fp_rainfo))
					{
						if (((pos = strstr(dns_line, RA_INFO_RDNSS_KEY)) != NULL)&&(index<MAX_RDNSS_NUM))
						{
							pos += strlen(RA_INFO_RDNSS_KEY);
							sscanf(pos, "%s %u", rdnss, &rdnss_lt);

							//In case paramter will be clear during TIMEOUT_F, and it will be free in callout_s->c_func
							malloc_rdnss = (char*)malloc(INET6_ADDRSTRLEN*sizeof(char));
							snprintf(malloc_rdnss,INET6_ADDRSTRLEN, "%s", rdnss);
							DBG(LOG_DEBUG, "[%s:%d]RDNSS %s, lifetime  %u sec, (malloc_rdnss=%s)\n", __func__,__LINE__, rdnss, rdnss_lt,malloc_rdnss);

							if (rdnss_lt >0)
							{
								fprintf(dnsfp, "nameserver %s\n",rdnss);
								TIMEOUT_F(delBrDNS_fn, (void*)malloc_rdnss, rdnss_lt, del_Ipv6BrRDNSS_ch[index]);
								index++;
							}
							else
							{
								delBrDNS_fn((void*)malloc_rdnss);
							}
						}
						if ((pos = strstr(dns_line, RA_INFO_DNSSL_KEY)) != NULL)
						{
							snprintf(dnssl, sizeof(dnssl), "%s", pos + strlen(RA_INFO_DNSSL_KEY));
							//Note that the end of the catched string will be '\n', so we need to let '\n' to be '\0'
							dnssl[strlen(dnssl)-1] = '\0';

							fgets(dns_line,sizeof(dns_line),fp_rainfo);
							if ((pos = strstr(dns_line, RA_INFO_DNSSL_LIFETIME_KEY)) != NULL)
							{
								dnssl_lt = (unsigned int)atoi(pos+strlen(RA_INFO_DNSSL_LIFETIME_KEY));

								//In case paramter will be clear during TIMEOUT_F, and it will be free in callout_s->c_func
								malloc_dnssl = strdup(dnssl);
								DBG(LOG_DEBUG, "[%s:%d]DNSSL %s, lifetime %u sec.\n", __func__,__LINE__, dnssl, dnssl_lt);

								if (dnssl_lt>0)
								{
									fprintf(dnsfp, "search %s\n",dnssl);
									TIMEOUT_F(delBrDNS_fn, (void*)malloc_dnssl, dnssl_lt, del_IPv6BrDNSSL_ch);
								}
								else
								{
									delBrDNS_fn((void*)malloc_dnssl);
								}
							}
						}
					}
				}
				else
				{
					 /* Trying to get DNS from dhcpv6. */
					 memset(resolv_file_name, 0, sizeof(resolv_file_name));
					 snprintf(resolv_file_name, sizeof(resolv_file_name), "%s.%s",DNS6_RESOLV,br_ifname );
					 if((fp=fopen(resolv_file_name, "r"))!=NULL)
					{
						while(fgets(dns_line,sizeof(dns_line),fp)){
							 if (strlen(dns_line)!=0){
								fprintf(dnsfp, "nameserver %s",dns_line);
							 }
						}
						fclose(fp);
					 }
				}
				fclose(fp_rainfo);
			}
#endif
			fclose(dnsfp);
		}
		retVal=1;
	}
	return retVal;
}
#endif

#if defined(CONFIG_E8B) && defined(TIME_ZONE)
extern inline unsigned int getNTPChannelIfindex();
inline unsigned int getNTPChannelIfindex()
{
	unsigned int if_wan = DUMMY_IFINDEX;

	//get interface name by if_wan
	mib_get_s(MIB_NTP_IF_WAN, (void*)&if_wan, sizeof(if_wan));

	return if_wan;
}
#endif

int get_internet_dgw_ifname()
{
#ifdef CONFIG_USER_RTK_WAN_CTYPE
	int total = mib_chain_total(MIB_ATM_VC_TBL);
	int i;
	MIB_CE_ATM_VC_T entry;
	struct in_addr inAddr;
	int flags = 0;
	char ifname[IFNAMSIZ];

	for(i = 0 ; i < total ; i++)
	{
		if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry))
			continue;
		if((entry.applicationtype & X_CT_SRV_INTERNET) && (entry.dgw!=0))
		{
			if(ifGetName( entry.ifIndex, ifname, IFNAMSIZ) == 0)
				continue;

			if (getInFlags( ifname, &flags) == 1 && flags & IFF_UP)
			{
				if (getInAddr(ifname, IP_ADDR, (void *)&inAddr) == 1) {
					//printf("***** Find a active TR069 on %s interface.\n", ifname);
					return 1;
				}
			}
		}
	}
	return 0;
#else
	return 0;
#endif
}

int get_tr069_ifname()
{
#ifdef CONFIG_USER_RTK_WAN_CTYPE
	int total = mib_chain_total(MIB_ATM_VC_TBL);
	int i;
	MIB_CE_ATM_VC_T entry;
	struct in_addr inAddr;
	int flags = 0;
	char ifname[IFNAMSIZ];

	for(i = 0 ; i < total ; i++)
	{
		if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry))
			continue;

		if(entry.applicationtype & X_CT_SRV_TR069)
		{
			if(ifGetName( entry.ifIndex, ifname, IFNAMSIZ) == 0)
				continue;

			if (getInFlags( ifname, &flags) == 1 && flags & IFF_UP)
			{
				if (getInAddr(ifname, IP_ADDR, (void *)&inAddr) == 1) {
					//printf("***** Find a active TR069 on %s interface.\n", ifname);
					return 1;
				}
			}
		}
	}
	return 0;
#else
	return 0;
#endif
}

#ifdef VOIP_SUPPORT
int get_voip_ifname()
{
#ifdef CONFIG_USER_RTK_WAN_CTYPE
	int total = mib_chain_total(MIB_ATM_VC_TBL);
	int i;
	MIB_CE_ATM_VC_T entry;
	struct in_addr inAddr;
	int flags = 0;
	char ifname[IFNAMSIZ];

	for(i = 0 ; i < total ; i++)
	{
		if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry))
		//if(mib_chain_get(MIB_ATM_VC_TBL, i, &entry)!=1)
			continue;

		if(entry.applicationtype & X_CT_SRV_VOICE)
		{
			if(ifGetName( entry.ifIndex, ifname, IFNAMSIZ) == 0)
				continue;

			if (getInFlags( ifname, &flags) == 1 && flags & IFF_UP)
			{
				if (getInAddr(ifname, IP_ADDR, (void *)&inAddr) == 1) {
					//printf("***** Find a active VoIP on %s interface.\n", ifname);
					return 1;
				}
			}
		}
	}
	return 0;
#else
	return 0;
#endif
}

int set_VoIP_proxy_dnscfg(FILE *dnsfp,char *dns_str, char activeVOIP)
{
	unsigned int totalEntry = 0;
	voipCfgParam_t pCfg;
	voipCfgPortParam_t *VoIPport;
	int i,val=0;
	int x;

	totalEntry = mib_chain_total(MIB_VOIP_CFG_TBL);
	if(totalEntry == 0)
		return 0;

	if(!mib_chain_get(MIB_VOIP_CFG_TBL, 0,(void *)&pCfg)){
		printf("%s-%d get MIB_VOIP_CFG_TBL fail\n",__func__,__LINE__);
		val = -1;
		goto GET_ERROR;
	}
	//printf("voip_flash get ok\n");

	for ( i=0; i<VOIP_PORTS; i++){
		VoIPport = &pCfg.ports[i];
		//printf("[%d] \n",i);
		for (x=0; x<MAX_PROXY; x++){
			/* sip proxy */
			if(VoIPport->proxies[x].enable & PROXY_ENABLED){
				//printf("server is %s\n",VoIPport->proxies[x].addr);
				if(strlen(VoIPport->proxies[x].addr)!=0){
					//write to file
					if(dns_str!=NULL)
						fprintf(dnsfp, "server=/%s/%s\n", VoIPport->proxies[x].addr, dns_str);
					else if (activeVOIP == HAVED)
						fprintf(dnsfp, "local=/%s/\n", VoIPport->proxies[x].addr);
#if defined(CONFIG_00R0) && !defined(VOIP_DNS_GET_THROUGH_ANY_INTF)
					else if (activeVOIP == HAVE_NONE)
						fprintf(dnsfp, "local=/%s/\n", VoIPport->proxies[x].addr);
#endif//end of defined(CONFIG_00R0) && !defined(VOIP_DNS_GET_THROUGH_ANY_INTF)
				}

				/*sip outbound proxy */
				if(VoIPport->proxies[x].outbound_enable ==1){
					//printf("outbound server is %s\n",VoIPport->proxies[x].outbound_addr);
					if(strlen(VoIPport->proxies[x].outbound_addr)!=0){
					//write to file
						if(dns_str!=NULL)
							fprintf(dnsfp, "server=/%s/%s\n", VoIPport->proxies[x].outbound_addr, dns_str);
						else if (activeVOIP == HAVED)
							fprintf(dnsfp, "local=/%s/\n", VoIPport->proxies[x].outbound_addr);
#if defined(CONFIG_00R0) && !defined(VOIP_DNS_GET_THROUGH_ANY_INTF)
						else if (activeVOIP == HAVE_NONE)
							fprintf(dnsfp, "local=/%s/\n", VoIPport->proxies[x].outbound_addr);
#endif//end of defined(CONFIG_00R0) && !defined(VOIP_DNS_GET_THROUGH_ANY_INTF)
					}
				}

			}

		}
   }
GET_ERROR:
	return val;
}
#endif

#if defined(CONFIG_E8B) && defined(TIME_ZONE)
//ipv6
//inet_pton(AF_INET6, "2001:db8:8714:3a90::12", &(sa.sin6_addr));
//inet_ntop(AF_INET6, &(sa.sin6_addr), str, INET6_ADDRSTRLEN);
//ipv4
//inet_pton(AF_INET, "192.0.2.33", &(sa.sin_addr));
//inet_ntop(AF_INET, &(sa.sin_addr), str, INET_ADDRSTRLEN);
//check if input dns is ip or not, if dns is IPv6 addr --> do not write it into
//dnsmasq.conf, or it would have problem in voip service.
static void check_dnsIP(FILE *dnsfp, char *path, char *dns, char *buf, char *IP)
{
	struct sockaddr_in sa;
	struct sockaddr_in6 sa6;

	if( (inet_pton(AF_INET, dns, &(sa.sin_addr)) != 1) && (inet_pton(AF_INET6, dns, &(sa6.sin6_addr)) != 1))
	{
		//AUG_PRT("===> %s\%s\n",dns, buf);
		if(NULL != IP)
			fprintf(dnsfp, path, dns, buf, IP);
		else
			fprintf(dnsfp, path, dns, buf);
	}
}
#endif

/* Add one dns server IP into config file
 * dnsfp: file stream of config file
 * buf: DNS server IP
 * pEntry: wan interface the DNS is obtained
 */
static int add_dnsv4_dnsmasq(FILE *dnsfp, char *dnsip, MIB_CE_ATM_VC_T *pEntry)
{
	unsigned int entryNum, i;
	char wanif[IFNAMSIZ];
	char vStr[256+1];
	char acsurl[256+1]={0};
	char cwmp_dl_domain[256+1] = {0};
	unsigned int ntpItf;
	char ntpURL1[MAX_V6_IP_LEN] = {0};
	char ntpURL2[MAX_V6_IP_LEN] = {0};
	char ntpURL3[MAX_V6_IP_LEN] = {0};
	char ntpURL4[MAX_V6_IP_LEN] = {0};
	char ntpURL5[MAX_V6_IP_LEN] = {0};
	char activeTR069=HAVE_NONE, activeVOIP=HAVE_NONE, activeInterDgwWAN=HAVE_NONE;
	char default_route_for_tr069 = 0;
#if defined(CONFIG_RTL_MULTI_ETH_WAN) && defined(CONFIG_USER_DNSMASQ_DNSMASQ280)
	char* p = NULL;
	char dns[16]={0};
#endif
	char str_ipaddr[128] = {0};
	char str_netmask[10] = {0};
	char str_gateway[128] = {0};
	int isIP_acs=0, isIP_ntpURL1=0, isIP_ntpURL2=0, isIP_ntpURL3=0, isIP_ntpURL4=0, isIP_ntpURL5=0;
	unsigned int ping_intf = 0;
	char ping_host[256+1] = {0};
	unsigned int traceroute_intf = 0;
	char traceroute_host[256+1] = {0};
	struct in_addr ina;

	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));
#if defined(CONFIG_RTL_MULTI_ETH_WAN) && defined(CONFIG_USER_DNSMASQ_DNSMASQ280)
	if (dnsip == NULL || strlen(dnsip) == 0)
		return 0;
	
	p = strchr(dnsip, '@');
	if (p && (p-dnsip < sizeof(dns))) {
		memcpy(dns, dnsip, p-dnsip);
		dns[p-dnsip] = '\0';
	}
	else
		return 0;
	//for dnsmasq-2.80 lan wan bind, it use the format such as server=dns_ip@wan_ifname
	sprintf(dnsip, "%s@%s",dns, wanif);
#endif

	printf("[%s:%d] dnsip =%s\n",__func__,__LINE__, dnsip);

#ifdef CONFIG_SUPPORT_AUTO_DIAG
	char auto_diag_url[128];
	mib_get_s(MIB_AUTO_DIAG_URL, (void *)auto_diag_url, sizeof(auto_diag_url));
#endif
		
#ifdef _PRMT_X_CT_COM_QOE_
	unsigned char inform_type = 0;
	mib_get_s(PROVINCE_CWMP_INFORM_TYPE, &inform_type, sizeof(inform_type));
	unsigned int qoe_applicationtype = 0;

	if (inform_type == CWMP_INFORM_TYPE_GUD) {
		qoe_applicationtype = X_CT_SRV_TR069;
	}
	else if (inform_type == CWMP_INFORM_TYPE_JSU) {
		qoe_applicationtype = X_CT_SRV_INTERNET;
	}
	else { // default
		qoe_applicationtype = X_CT_SRV_TR069;
	}

	char qoe_url[64+1] = {0};
	mib_get_s(CWMP_CT_QOE_TESTDOWNLOADURL, (void *)qoe_url, sizeof(qoe_url));
#endif

#ifdef _CWMP_MIB_
	unsigned char dynamic_acs_url_selection = 0;
	mib_get_s(CWMP_DYNAMIC_ACS_URL_SELECTION, (void *)&dynamic_acs_url_selection, sizeof(dynamic_acs_url_selection));
	int acs_url_mib_id = CWMP_ACS_URL;
	if (dynamic_acs_url_selection)
	{
		acs_url_mib_id = RS_CWMP_USED_ACS_URL;
	}
	mib_get_s(acs_url_mib_id, (void *)vStr, sizeof(vStr));
	isIP_acs = set_endpoint(acsurl,vStr);

	// must be domain name
	mib_get(RS_CWMP_DL_DOMAIN, cwmp_dl_domain);

#if defined(_DEFAULT_ROUTE_AS_TR069_INTERFACE_)
	default_route_for_tr069 = 1;
#endif
#endif

#ifdef TIME_ZONE
#ifdef CONFIG_E8B
	ntpItf = getNTPChannelIfindex();
	mib_get_s(MIB_NTP_SERVER_HOST1, (void *)ntpURL1, sizeof(ntpURL1));
	mib_get_s(MIB_NTP_SERVER_HOST2, (void *)ntpURL2, sizeof(ntpURL2));
	mib_get_s(MIB_NTP_SERVER_HOST3, (void *)ntpURL3, sizeof(ntpURL3));
	mib_get_s(MIB_NTP_SERVER_HOST4, (void *)ntpURL4, sizeof(ntpURL4));
	mib_get_s(MIB_NTP_SERVER_HOST5, (void *)ntpURL5, sizeof(ntpURL5));
#else
	mib_get_s(MIB_NTP_EXT_ITF, (void *)&ntpItf, sizeof(ntpItf));
	mib_get_s(MIB_NTP_SERVER_HOST1, (void *)ntpURL1, sizeof(ntpURL1));
	if(inet_pton(AF_INET, ntpURL1, &ina) > 0)
		isIP_ntpURL1 = 1;
	
	mib_get_s(MIB_NTP_SERVER_HOST2, (void *)ntpURL2, sizeof(ntpURL2));
	if(inet_pton(AF_INET, ntpURL2, &ina) > 0)
		isIP_ntpURL2 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST3, (void *)ntpURL3, sizeof(ntpURL3));
	if(inet_pton(AF_INET, ntpURL3, &ina) > 0)
		isIP_ntpURL3 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST4, (void *)ntpURL4, sizeof(ntpURL4));
	if(inet_pton(AF_INET, ntpURL4, &ina) > 0)
		isIP_ntpURL4 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST5, (void *)ntpURL5, sizeof(ntpURL5));
	if(inet_pton(AF_INET, ntpURL5, &ina) > 0)
		isIP_ntpURL5 = 1;
#endif //CONFIG_E8B
#endif

	activeInterDgwWAN = get_internet_dgw_ifname();
	activeTR069 = get_tr069_ifname();
#ifdef VOIP_SUPPORT
	activeVOIP = get_voip_ifname();
#endif

	mib_get_s(MIB_RS_PING_INTF, (void *)&ping_intf, sizeof(ping_intf));
	mib_get_s(MIB_RS_PING_HOST, (void *)ping_host, sizeof(ping_host));
	mib_get_s(MIB_RS_TRACEROUTE_INTF, (void *)&traceroute_intf, sizeof(traceroute_intf));
	mib_get_s(MIB_RS_TRACEROUTE_HOST, (void *)traceroute_host, sizeof(traceroute_host));

	if(strlen(dnsip) != 0)//buf have value, intf is ready
	{
#ifdef TIME_ZONE
		// NTP bind this interface.
#ifdef CONFIG_E8B
		if (ntpItf == pEntry->ifIndex)
		{
			if(ntpURL1[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL1, dnsip, NULL);
			if(ntpURL2[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL2, dnsip, NULL);
			if(ntpURL3[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL3, dnsip, NULL);
			if(ntpURL4[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL4, dnsip, NULL);
			if(ntpURL5[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL5, dnsip, NULL);
		}
#else
#if defined(CONFIG_00R0) // NTP DNS requests should not be blocked during Initial start
		if (ntpItf == pEntry->ifIndex || ntpItf == 65535)
#else
		if (ntpItf == pEntry->ifIndex)
#endif
		{
			if (!isIP_ntpURL1) fprintf(dnsfp, "server=/%s/%s\n", ntpURL1, dnsip);
			if (!isIP_ntpURL2) fprintf(dnsfp, "server=/%s/%s\n", ntpURL2, dnsip);
			if (!isIP_ntpURL3) fprintf(dnsfp, "server=/%s/%s\n", ntpURL3, dnsip);
			if (!isIP_ntpURL4) fprintf(dnsfp, "server=/%s/%s\n", ntpURL4, dnsip);
			if (!isIP_ntpURL5) fprintf(dnsfp, "server=/%s/%s\n", ntpURL5, dnsip);
		}
#endif //CONFIG_E8B
#endif
	
	// ping & traceroute
		if ((ping_intf == pEntry->ifIndex) && strlen(ping_host)) {
			fprintf(dnsfp, "server=/%s/%s\n", ping_host, dnsip);
		}

		if ((traceroute_intf == pEntry->ifIndex) && strlen(traceroute_host)) {
			fprintf(dnsfp, "server=/%s/%s\n", traceroute_host, dnsip); //dnsip = dns@intf
		}

#ifdef CONFIG_USER_RTK_WAN_CTYPE
#ifdef CONFIG_00R0
		if((activeInterDgwWAN ==HAVE_NONE && pEntry->applicationtype&X_CT_SRV_INTERNET)
			||((activeInterDgwWAN != HAVE_NONE) && (pEntry->applicationtype&X_CT_SRV_INTERNET) && (pEntry->dgw !=0)))
			fprintf(dnsfp, "server=%s\n", dnsip);
#else
#ifndef CONFIG_USER_DNSMASQ_DNSMASQ280
		if (pEntry->applicationtype&X_CT_SRV_INTERNET)
#endif
			fprintf(dnsfp, "server=%s\n", dnsip);
#endif

		if (pEntry->applicationtype&X_CT_SRV_TR069 || (default_route_for_tr069 == 1 && activeTR069 == HAVE_NONE && (pEntry->dgw)))
		{
			if(acsurl[0] != 0 && !isIP_acs)
				fprintf(dnsfp, "server=/%s/%s\n", acsurl, dnsip);

			if(cwmp_dl_domain[0] != 0 && strcmp(acsurl, cwmp_dl_domain) != 0)
				fprintf(dnsfp, "server=/%s/%s", cwmp_dl_domain, dnsip);

#ifdef CONFIG_SUPPORT_AUTO_DIAG
			if(auto_diag_url[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", auto_diag_url, dnsip, NULL);
#endif
		}

#ifdef VOIP_SUPPORT
		if (pEntry->applicationtype&X_CT_SRV_VOICE) {
			set_VoIP_proxy_dnscfg(dnsfp,dnsip,activeVOIP);
		}
#endif
#ifdef _PRMT_X_CT_COM_QOE_
		if (pEntry->applicationtype & qoe_applicationtype) {
			if(qoe_url[0] != '\0')
				check_dnsIP(dnsfp, "server=/%s/%s\n", qoe_url, dnsip, NULL);
		}
#endif
#if defined(DNSQUERY_PORT_BINDING)// DNS port binding
#if !defined(DNSQUERY_PORT_BINDING_IGNORE_WAN_APPTYPE)
		if (pEntry->applicationtype & (X_CT_SRV_INTERNET | X_CT_SRV_SPECIAL_SERVICE_ALL | X_CT_SRV_OTHER))
#endif
		{
			if (pEntry->itfGroup) {
				int j = 0, ret = 0;
				unsigned char pmap[64] = {0};
#ifdef WLAN_SUPPORT
				for (j = 0; j < PMAP_WLAN1_VAP_END; j++)
				{
					if (((pEntry->itfGroup >> j) & 1)) {
						if (j <= PMAP_ETH0_SW3) {
							//handle lan port mapping itfGroup bit 0~3
							//use logical port instead of phyport to seprate wifi 2.4g, 5g
							sprintf(pmap, "%s%d,",pmap, j);
						}
						else {
							//handle wlan0 port mapping itfGroup bit 4~8,
							//handle wlan1 port mapping itfGroup bit 9~13
#ifdef CONFIG_COMMON_RT_API
							//use logical port instead of phyport to seprate wifi 2.4g, 5g
							sprintf(pmap, "%s%d,", pmap, j);
#endif
						}
					}
				}
				pmap[strlen(pmap) - 1] = '\0';
				printf("\033[1;33;40m @@@@@@@@@@@@@@@@@########### [%s:%d]write dns => $%s$%s\033[m\n", __func__, __LINE__,pmap,dnsip);
				fprintf(dnsfp, "server=$%s$%s\n", pmap, dnsip);
#else
				for (j = 0; j < SW_LAN_PORT_NUM; j++)
				{
					if (((pEntry->itfGroup >> j) & 1)) {
						//use logical port instead of phyport to seprate wifi 2.4g, 5g
						sprintf(pmap, "%s%d,", pmap, j);
					}
				}
				pmap[strlen(pmap) - 1] = '\0';
				fprintf(dnsfp, "server=$%s$%s\n", pmap, dnsip);
#endif
			}//itfGroup
		}
#endif
#else
		fprintf(dnsfp, "server=%s\n", dnsip);
#endif
	}
	else if(strlen(dnsip) == 0)//intf is not ready
	{
	//when internet wan has no dns server and has port binding, we also need to give 0.0.0.0 dns server to this wan
#if defined(DNSQUERY_PORT_BINDING)// DNS port binding
#if !defined(DNSQUERY_PORT_BINDING_IGNORE_WAN_APPTYPE)
		if (pEntry->applicationtype & (X_CT_SRV_INTERNET | X_CT_SRV_SPECIAL_SERVICE_ALL))
#endif
		{
			if (pEntry->itfGroup) {
				int j = 0, ret = 0;
				unsigned char pmap[64] = {0};

				getIPaddrInfo(pEntry, str_ipaddr, str_netmask, str_gateway);
#ifdef WLAN_SUPPORT
				for (j = 0; j < PMAP_WLAN1_VAP_END; j++)
				{
					if (((pEntry->itfGroup >> j) & 1)) {
						if (j <= PMAP_ETH0_SW3) {
								//handle lan port mapping itfGroup bit 0~3
							//use logical port instead of phyport to seprate wifi 2.4g, 5g
							sprintf(pmap, "%s%d,",pmap, j);
						}
						else {
							//handle wlan0 port mapping itfGroup bit 4~8,
							//handle wlan1 port mapping itfGroup bit 9~13
#ifdef CONFIG_COMMON_RT_API
							//use logical port instead of phyport to seprate wifi 2.4g, 5g
							sprintf(pmap, "%s%d,", pmap, j);
#endif
						}
					}
				}
				pmap[strlen(pmap) - 1] = '\0';
				sprintf(dnsip, "0.0.0.1@%s", str_ipaddr);
				dnsip[strlen(dnsip)] = '\0';
				//printf("\033[1;33;40m @@@@@@@@@@@@@@@@@########### pmap %s, buf %s, str_ipaddr %s\033[m\n", pmap, buf, str_ipaddr);
				if(str_ipaddr[0] != 0){
					printf("\033[1;33;40m @@@@@@@@@@@@@@@@@########### [%s:%d]write dns => $%s$%s\033[m\n", __func__, __LINE__,pmap,dnsip);
					fprintf(dnsfp, "server=$%s$%s\n", pmap, dnsip);
				}
#else
				for (j = 0; j < SW_LAN_PORT_NUM; j++)
				{
					if (((pEntry->itfGroup >> j) & 1)) {
						//use logical port instead of phyport to seprate wifi 2.4g, 5g
						sprintf(pmap, "%s%d,", pmap, j);
					}
				}
				pmap[strlen(pmap) - 1] = '\0';
				sprintf(dnsip, "0.0.0.1@%s", str_ipaddr);
				dnsip[strlen(dnsip) ] = '\0';
				//printf("\033[1;33;40m @@@@@@@@@@@@@@@@@########### pmap %s, buf %s, str_ipaddr %s\033[m\n", pmap, buf, str_ipaddr);
				if(str_ipaddr[0] != 0){
					printf("\033[1;33;40m @@@@@@@@@@@@@@@@@########### [%s:%d]write dns => $%s$%s\033[m\n", __func__, __LINE__,pmap,dnsip);
					fprintf(dnsfp, "server=$%s$%s\n", pmap, dnsip);
				}
#endif
			}//itfGroup
		}
#endif
#ifdef CONFIG_USER_RTK_WAN_CTYPE
		// If the TR069 interface is not ready but Inernet interface is ready, the DNS query from TR069 will go Internet channle.
		// So we should drop the DNS query from TR069.
		if ((activeTR069 == HAVE_NONE) && (pEntry->applicationtype&X_CT_SRV_TR069 || (default_route_for_tr069 == 1 && (pEntry->dgw))))
		{
			if(acsurl[0] != 0 && !isIP_acs)
				fprintf(dnsfp, "local=/%s/\n", acsurl);
			if(cwmp_dl_domain[0] != 0 && strcmp(acsurl, cwmp_dl_domain) != 0)
				fprintf(dnsfp, "local=/%s/\n", cwmp_dl_domain);
#ifdef CONFIG_SUPPORT_AUTO_DIAG
			if(auto_diag_url[0] != '\0')
				fprintf(dnsfp, "local=/%s/\n", auto_diag_url);
#endif
		}

#ifdef VOIP_SUPPORT
	/* QL 20160201 There should be more than one voice wans existed,
	 * dns query should not be dropped because of one down wan.
	 * modify note: If sip dns query can not be sent on voip wan, it should
	 * be sent to any other Internet wan.
	 */
	#if defined(CONFIG_00R0)
			if (pEntry->applicationtype&X_CT_SRV_VOICE){
			//printf("fixUpDnsServer: DROP DNS query for Voice.\n");
			set_VoIP_proxy_dnscfg(dnsfp,NULL,activeVOIP);
		}
	#endif
#endif
#ifdef _PRMT_X_CT_COM_QOE_
		if (pEntry->applicationtype & qoe_applicationtype) {
			if(qoe_url[0] != '\0')
				fprintf(dnsfp, "local=/%s/\n", qoe_url);
		}
#endif
#endif
#ifdef TIME_ZONE
		// NTP bind this interface.
		// If the NTP interface is not ready but Inernet interface is ready, the DNS query from NTP will go Internet channle.
		// So we should drop the DNS query from NTP.
#ifdef CONFIG_E8B
		if (ntpItf == pEntry->ifIndex) {
			fprintf(dnsfp, "local=/%s/\n", ntpURL1);
			fprintf(dnsfp, "local=/%s/\n", ntpURL2);
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
			fprintf(dnsfp, "local=/%s/\n", ntpURL3);
			fprintf(dnsfp, "local=/%s/\n", ntpURL4);
			fprintf(dnsfp, "local=/%s/\n", ntpURL5);
#endif
		}
#else
		if (ntpItf == pEntry->ifIndex) {
			if (!isIP_ntpURL1) fprintf(dnsfp, "local=/%s/\n", ntpURL1);
			if (!isIP_ntpURL2) fprintf(dnsfp, "local=/%s/\n", ntpURL2);
		}
#endif //CONFIG_E8B
#endif
	}
	return 1;
}

/* ipv4 dns processing for request dns mode.
 * dns_cnf_fp: file stream of dns config file
 * dns_bak_fp: file stream of dns backup file
 * pEntry: wan interface the DNS is obtained
 */
static int fixUpDns4_auto(FILE *dns_cnf_fp, FILE *dns_bak_fp, MIB_CE_ATM_VC_T *pEntry)
{
	char wanif[IFNAMSIZ];
	char file[64] = {0};
	char value[64];
	char dns[16]={0};
	char buf[MAX_SPACE_LEGNTH]={0};
	char* p = NULL;
	FILE* infdns;
	char *new_line = NULL;
	
	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));
	
	if ((DHCP_T)pEntry->ipDhcp == DHCP_CLIENT)
		snprintf(file, 64, "%s.%s", (char *)DNS_RESOLV, wanif);
	if (pEntry->cmode == CHANNEL_MODE_PPPOE || pEntry->cmode == CHANNEL_MODE_PPPOA)
		snprintf(file, 64, "%s.%s", (char *)PPP_RESOLV, wanif);

	infdns=fopen(file,"r");
	if(infdns){
		while(!feof(infdns))
		{
			memset(buf,0,sizeof(buf));
			fgets(buf,sizeof(buf),infdns);

			if((strlen(buf)==0))
				break;
			
			new_line = strrchr(buf, '\n');
			if(new_line)
				*new_line = '\0';
				
			// Backup to /var/resolv_backup.conf
			if (isDefaultRouteWan(pEntry)) {
				p = strchr(buf, '@');
				if (p && (p - buf < sizeof(dns))) {
					memcpy(dns, buf, p-buf);
					dns[p-buf] = '\0';
					fprintf(dns_bak_fp, "%s\n", dns);
				}
			}
			printf("[%s:%d] buf =%s\n",__func__,__LINE__, buf);
			add_dnsv4_dnsmasq(dns_cnf_fp, buf, pEntry); //buf format is 192.168.2.100
		}
		fclose(infdns);
	}
	else //interface is not ready
	{
		printf("[%s:%d] buf =%s, strlen(buf)=%d\n",__func__,__LINE__, buf, strlen(buf));
		add_dnsv4_dnsmasq(dns_cnf_fp, buf, pEntry); //strlen(buf)=0
	}
	return 0;
}

/* ipv4 dns processing for request dns mode.
 * dns_cnf_fp: file stream of dns config file
 * dns_bak_fp: file stream of dns backup file
 * pEntry: wan interface the DNS is obtained
 */
static int fixUpDns4_static(FILE *dns_cnf_fp, FILE *dns_bak_fp, MIB_CE_ATM_VC_T *pEntry)
{
	char dns1[16]={0};
	char dns2[16]={0};
	char ipAddr[16];
	char wanif[IFNAMSIZ];
	char ifname[IFNAMSIZ]="";
	char buf[MAX_SPACE_LEGNTH]={0};
	struct in_addr inAddr;

	if ((DHCP_T)pEntry->ipDhcp == DHCP_CLIENT || pEntry->cmode == CHANNEL_MODE_IPOE)
	{
		ifGetName(pEntry->ifIndex, ifname, sizeof(ifname));
		if (getInAddr(ifname, IP_ADDR, (void *)&inAddr) == 1)
			strcpy(ipAddr, (const char *)inet_ntoa(inAddr));
		else
			ipAddr[0] = '\0';
	}
	else
		strlcpy(ipAddr, (const char *)inet_ntoa(*((struct in_addr *)pEntry->ipAddr)), sizeof(ipAddr));
	
	memset(buf, '\0', sizeof(buf));
	if (((struct in_addr *)pEntry->v4dns1)->s_addr != INADDR_NONE && ((struct in_addr *)pEntry->v4dns1)->s_addr != 0)
	{
		strncpy(dns1, inet_ntoa(*((struct in_addr *)pEntry->v4dns1)), 16);
		dns1[15] = '\0';
		// Backup to /var/resolv_backup.conf
		if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL)
			fprintf(dns_bak_fp, "%s\n", dns1);
		sprintf(buf, "%s@%s", dns1, ipAddr); //concate string
		add_dnsv4_dnsmasq(dns_cnf_fp, buf, pEntry); 
	}
	else
		dns1[0] = '\0';

	memset(buf, '\0', sizeof(buf));
	if (((struct in_addr *)pEntry->v4dns2)->s_addr != INADDR_NONE && ((struct in_addr *)pEntry->v4dns2)->s_addr != 0)
	{
		strncpy(dns2, inet_ntoa(*((struct in_addr *)pEntry->v4dns2)), 16);
		dns2[15] = '\0';
		// Backup to /var/resolv_backup.conf
		if (isDefaultRouteWan(pEntry) && dns_bak_fp)
			fprintf(dns_bak_fp, "%s\n", dns2);
		sprintf(buf, "%s@%s", dns2, ipAddr); //concate string
		add_dnsv4_dnsmasq(dns_cnf_fp, buf, pEntry);
	}
	else
		dns2[0] = '\0';					
	return 0;
}

#ifdef CONFIG_IPV6
/* Add one dns server IP into config file
 * dnsfp: file stream of config file
 * buf: DNS server IP
 * pEntry: wan interface the DNS is obtained
 */
static int add_dnsv6_dnsmasq(FILE *dnsfp, char *dnsip, MIB_CE_ATM_VC_T *pEntry)
{
	char vStr[256+1];
	char acsurl[256+1]={0};
	char cwmp_dl_domain[256+1] = {0};
	unsigned int ntpItf;
	char ntpURL1[MAX_V6_IP_LEN] = {0};
	char ntpURL2[MAX_V6_IP_LEN] = {0};
	char ntpURL3[MAX_V6_IP_LEN] = {0};
	char ntpURL4[MAX_V6_IP_LEN] = {0};
	char ntpURL5[MAX_V6_IP_LEN] = {0};
	char wanif[IFNAMSIZ];
	char buf[128]={0};
	struct ipv6_ifaddr addr = {0};
	char str_addr[64] = {0};
	char activeTR069=HAVE_NONE, activeVOIP=HAVE_NONE;
	char default_route_for_tr069 = 0;
	unsigned int ping_intf = 0;
	char ping_host[256+1] = {0};
	unsigned int traceroute_intf = 0;
	char traceroute_host[256+1] = {0};
	int isIP_acs=0, isIP_ntpURL1=0, isIP_ntpURL2=0, isIP_ntpURL3=0, isIP_ntpURL4=0, isIP_ntpURL5=0;
	struct in_addr ina;
	struct in6_addr ina6;
	int addr_type = 0;

#ifdef _CWMP_MIB_
	unsigned char dynamic_acs_url_selection = 0;
	mib_get_s(CWMP_DYNAMIC_ACS_URL_SELECTION, (void *)&dynamic_acs_url_selection, sizeof(dynamic_acs_url_selection));
	int acs_url_mib_id = CWMP_ACS_URL;
	if (dynamic_acs_url_selection)
	{
		acs_url_mib_id = RS_CWMP_USED_ACS_URL;
	}
	mib_get_s(acs_url_mib_id, (void *)vStr, sizeof(vStr));
	isIP_acs = set_endpoint(acsurl,vStr);

	// must be domain name
	mib_get(RS_CWMP_DL_DOMAIN, cwmp_dl_domain);
#if defined(_DEFAULT_ROUTE_AS_TR069_INTERFACE_)
	default_route_for_tr069 = 1;
#endif
#endif

	//printf("[%s:%d]\n",__func__,__LINE__);
#ifdef TIME_ZONE
#ifdef CONFIG_E8B
	ntpItf = getNTPChannelIfindex();
	mib_get_s(MIB_NTP_SERVER_HOST1, (void *)ntpURL1, sizeof(ntpURL1));
	mib_get_s(MIB_NTP_SERVER_HOST2, (void *)ntpURL2, sizeof(ntpURL2));
	mib_get_s(MIB_NTP_SERVER_HOST3, (void *)ntpURL3, sizeof(ntpURL3));
	mib_get_s(MIB_NTP_SERVER_HOST4, (void *)ntpURL4, sizeof(ntpURL4));
	mib_get_s(MIB_NTP_SERVER_HOST5, (void *)ntpURL5, sizeof(ntpURL5));
#else
	mib_get_s(MIB_NTP_EXT_ITF, (void *)&ntpItf, sizeof(ntpItf));
	mib_get_s(MIB_NTP_SERVER_HOST1, (void *)ntpURL1, sizeof(ntpURL1));
	if(inet_pton(AF_INET6, ntpURL1, &ina6) > 0 || inet_pton(AF_INET, ntpURL1, &ina) > 0)
		isIP_ntpURL1 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST2, (void *)ntpURL2, sizeof(ntpURL2));
	if(inet_pton(AF_INET6, ntpURL2, &ina6) > 0 || inet_pton(AF_INET, ntpURL2, &ina) > 0)
		isIP_ntpURL2 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST3, (void *)ntpURL3, sizeof(ntpURL3));
	if(inet_pton(AF_INET6, ntpURL3, &ina6) > 0 || inet_pton(AF_INET, ntpURL3, &ina) > 0)
		isIP_ntpURL3 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST4, (void *)ntpURL4, sizeof(ntpURL4));
	if(inet_pton(AF_INET6, ntpURL4, &ina6) > 0 || inet_pton(AF_INET, ntpURL4, &ina) > 0)
		isIP_ntpURL4 = 1;

	mib_get_s(MIB_NTP_SERVER_HOST5, (void *)ntpURL5, sizeof(ntpURL5));
	if(inet_pton(AF_INET6, ntpURL5, &ina6) > 0 || inet_pton(AF_INET, ntpURL5, &ina) > 0)
		isIP_ntpURL5 = 1;
#endif //CONFIG_E8B
#endif

	activeTR069 = get_tr069_ifname();
#ifdef VOIP_SUPPORT
	activeVOIP = get_voip_ifname();
#endif

	mib_get_s(MIB_RS_PING_INTF, (void *)&ping_intf, sizeof(ping_intf));
	mib_get_s(MIB_RS_PING_HOST, (void *)ping_host, sizeof(ping_host));
	mib_get_s(MIB_RS_TRACEROUTE_INTF, (void *)&traceroute_intf, sizeof(traceroute_intf));
	mib_get_s(MIB_RS_TRACEROUTE_HOST, (void *)traceroute_host, sizeof(traceroute_host));

	// Only get first global IP address,
	// may have problem if this interface has multiple IP addresses.
	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6RD)
		strncpy(wanif, TUN6RD_IF, sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6IN4)
		strncpy(wanif, TUN6IN4_IF, sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6TO4)
		strncpy(wanif, TUN6TO4_IF, sizeof(wanif));

#ifndef CONFIG_USER_DNSMASQ_DNSMASQ245
	/* dnsmasq v.2.45 not support %interface scope-id, eg fe80::202:a412:4512:7bbf%eth0 for IPv6 address */
	if (dnsip == NULL || strlen(dnsip) == 0)
		return 0;

	if (inet_pton(AF_INET6, dnsip, &ina6)>0)
		addr_type = ipv6_addr_type(&ina6) & 0xffff;

	if (ipv6_addr_needs_scope_id(addr_type))
		snprintf(buf, sizeof(buf), "%s%%%s@%s", dnsip, wanif, wanif);
	else
		snprintf(buf, sizeof(buf), "%s@%s", dnsip, wanif);
#else

	if (getifip6(wanif, IPV6_ADDR_UNICAST, &addr, 1) > 0)
	{
		inet_ntop(AF_INET6, &addr.addr, str_addr, 64);
		sprintf(buf, "%s@%s", dnsip, str_addr);
	}
	else
		strcpy(buf, dnsip);
#endif
	/* Add into config file */
#ifdef TIME_ZONE
	// NTP bind this interface.
#ifdef CONFIG_E8B
	if (ntpItf == pEntry->ifIndex)
	{
		if(ntpURL1[0] != '\0')
			check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL1, buf, NULL);
		if(ntpURL2[0] != '\0')
			check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL2, buf, NULL);
		if(ntpURL3[0] != '\0')
			check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL3, buf, NULL);
		if(ntpURL4[0] != '\0')
			check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL4, buf, NULL);
		if(ntpURL5[0] != '\0')
			check_dnsIP(dnsfp, "server=/%s/%s\n", ntpURL5, buf, NULL);
	}
#else
#if defined(CONFIG_00R0) // NTP DNS requests should not be blocked during Initial start
	if (ntpItf == pEntry->ifIndex || ntpItf == 65535)
#else
	if (ntpItf == pEntry->ifIndex)
#endif
	{
		if (!isIP_ntpURL1) fprintf(dnsfp, "server=/%s/%s\n", ntpURL1, buf);
		if (!isIP_ntpURL2) fprintf(dnsfp, "server=/%s/%s\n", ntpURL2, buf);
		if (!isIP_ntpURL3) fprintf(dnsfp, "server=/%s/%s\n", ntpURL3, buf);
		if (!isIP_ntpURL4) fprintf(dnsfp, "server=/%s/%s\n", ntpURL4, buf);
		if (!isIP_ntpURL5) fprintf(dnsfp, "server=/%s/%s\n", ntpURL5, buf);
	}
#endif //CONFIG_E8B
#endif

	if ((ping_intf == pEntry->ifIndex) && strlen(ping_host)) {
		fprintf(dnsfp, "server=/%s/%s\n", ping_host, buf);
	}

	if ((traceroute_intf == pEntry->ifIndex) && strlen(traceroute_host)) {
		fprintf(dnsfp, "server=/%s/%s\n", traceroute_host, buf);
	}

#ifdef CONFIG_USER_RTK_WAN_CTYPE
#ifndef CONFIG_USER_DNSMASQ_DNSMASQ280
	if (pEntry->applicationtype&X_CT_SRV_INTERNET)
#endif
		fprintf(dnsfp, "server=%s\n", buf);
	if ((pEntry->applicationtype&X_CT_SRV_TR069) || (default_route_for_tr069 == 1 && activeTR069 == HAVE_NONE && (pEntry->dgw)))
	{
		if ((acsurl[0] != 0) && !isIP_acs)
			fprintf(dnsfp, "server=/%s/%s\n", acsurl, buf);
		if(cwmp_dl_domain[0] != 0 && strcmp(acsurl, cwmp_dl_domain) != 0)
			fprintf(dnsfp, "server=/%s/%s\n", cwmp_dl_domain, buf);
	}
#ifdef VOIP_SUPPORT
	if (pEntry->applicationtype&X_CT_SRV_VOICE) {
		set_VoIP_proxy_dnscfg(dnsfp,buf,activeVOIP);
	}
#endif
#if defined(DNSQUERY_PORT_BINDING)// DNS port binding
#if !defined(DNSQUERY_PORT_BINDING_IGNORE_WAN_APPTYPE)
	if (pEntry->applicationtype & (X_CT_SRV_INTERNET | X_CT_SRV_SPECIAL_SERVICE_ALL | X_CT_SRV_OTHER))
#endif
	{
//printf("\n\n------------->Entry->itfGroup=0x%x Entry->vid=%d\n\n",Entry->itfGroup, Entry->vid);
		if (pEntry->itfGroup) {
			int j = 0, ret = 0;
			unsigned char pmap[64] = {0};
#ifdef WLAN_SUPPORT
			for (j = 0; j < PMAP_WLAN1_VAP_END; j++)
			{
				if (((pEntry->itfGroup >> j) & 1)) {
					if (j <= PMAP_ETH0_SW3) {
						//handle lan port mapping itfGroup bit 0~3
						//use logical port instead of phyport to seprate wifi 2.4g, 5g
						sprintf(pmap, "%s%d,",pmap, j);
					}
					else {
						//handle wlan0 port mapping itfGroup bit 4~8,
						//handle wlan1 port mapping itfGroup bit 9~13
						//use logical port instead of phyport to seprate wifi 2.4g, 5g
						sprintf(pmap, "%s%d,", pmap, j);
					}
				}
			}
			pmap[strlen(pmap) - 1] = '\0';
			fprintf(dnsfp, "server=$%s$%s\n", pmap, buf);
#else
			for (j = 0; j < SW_LAN_PORT_NUM; j++)
			{
				if (((pEntry->itfGroup >> j) & 1)) {
					//use logical port instead of phyport to seprate wifi 2.4g, 5g
					sprintf(pmap, "%s%d,", pmap, j);
				}
			}
			pmap[strlen(pmap) - 1] = '\0';
			fprintf(dnsfp, "server=$%s$%s\n", pmap, buf);
#endif
		}//itfGroup
	}
#endif

#else
	fprintf(dnsfp, "server=%s\n", buf);
#endif
	return 0;
}

/* ipv6 dns processing for static DNS.
 * dns_cnf_fp: file stream of dns config file
 * dns_bak_fp: file stream of dns backup file
 * pEntry: wan interface the DNS is obtained
 */
static int fixUpDns6_static(FILE *dns_cnf_fp, FILE *dns_bak_fp, MIB_CE_ATM_VC_T *pEntry)
{
	char wanif[IFNAMSIZ];
	FILE* infdns;
	struct ipv6_ifaddr addr = {0};
	char str_addr[128] = {0};
	char str_addr2[128] = {0};
	char buf[1024]={0};

	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6RD)
		strncpy(wanif, TUN6RD_IF, sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6IN4)
		strncpy(wanif, TUN6IN4_IF, sizeof(wanif));
	if (pEntry->IpProtocol == IPVER_IPV4 && pEntry->v6TunnelType == V6TUNNEL_6TO4)
		strncpy(wanif, TUN6TO4_IF, sizeof(wanif));

	/* Create DNSv6 resolv file -- /var/resolv6.conf.[ifname] */
	snprintf(buf, 64, "%s.%s", (char *)DNS6_RESOLV, wanif);
	infdns=fopen(buf,"w");

	if (pEntry->Ipv6Dns1[0]) {
		inet_ntop(AF_INET6, (struct in6_addr *)pEntry->Ipv6Dns1, str_addr, 64);
		/* Write to DNSv6 resolv file. */
		if(infdns)
			fprintf(infdns, "%s\n", str_addr);
		// Backup to /var/resolv_backup.conf
		if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL) {
			fprintf(dns_bak_fp, "%s\n", str_addr);
		}
		add_dnsv6_dnsmasq(dns_cnf_fp, str_addr, pEntry);
	}

	if (pEntry->Ipv6Dns2[0]) {
		inet_ntop(AF_INET6, (struct in6_addr *)pEntry->Ipv6Dns2, str_addr, 64);
		/* Write to DNSv6 resolv file. */
		if(infdns)
			fprintf(infdns, "%s\n", str_addr);
		// Backup to /var/resolv_backup.conf
		if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL) {
			fprintf(dns_bak_fp, "%s\n", str_addr);
		}
		add_dnsv6_dnsmasq(dns_cnf_fp, str_addr, pEntry);
	}

	if (infdns)
		fclose(infdns);
	return 0;
}

/* ipv6 dns processing for addressing mode other than auto-detect and static.
 * dns_cnf_fp: file stream of dns config file
 * dns_bak_fp: file stream of dns backup file
 * pEntry: wan interface the DNS is obtained
 */
static int fixUpDns6_other(FILE *dns_cnf_fp, FILE *dns_bak_fp, MIB_CE_ATM_VC_T *pEntry)
{
	char wanif[IFNAMSIZ];
	FILE* infdns;
	struct ipv6_ifaddr addr = {0};
	char file[64] = {0};
	char str_addr[128] = {0};
	char line[128] = {0};
	char buf[1024]={0};

	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));

	if (pEntry->Ipv6Dhcp == 1 && pEntry->dnsv6Mode == REQUEST_DNS) {
		snprintf(file, 64, "%s.%s", (char *)DNS6_RESOLV, wanif);

		printf("[%s:%d] dns_file=%s\n",__func__,__LINE__, file);
		infdns = fopen(file,"r");
		if (infdns)
		{
			while (fgets(line, sizeof(line), infdns) != NULL)
			{
				char *new_line = NULL;

				new_line = strrchr(line, '\n');
				if(new_line)
					*new_line = '\0';

				if((strlen(line) == 0))
					continue;

				// Backup to /var/resolv_backup.conf
				if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL)
				{
					fprintf(dns_bak_fp, "%s\n", line);
				}

				add_dnsv6_dnsmasq(dns_cnf_fp, line, pEntry);
			}
			fclose(infdns);
		}
	}
	else if (pEntry->dnsv6Mode == REQUEST_DNS_NONE) //User set static DNS on WEB case
	{
		fixUpDns6_static(dns_cnf_fp, dns_bak_fp, pEntry);
	}
	else if (pEntry->dnsv6Mode == DNS_SET_BY_API) //for Yueme DBUS set case
	{
		fixUpDns6_static(dns_cnf_fp, dns_bak_fp, pEntry);
	}
	return 0;
}

/* ipv6 dns processing for auto-detect addressing mode.
 * dns_cnf_fp: file stream of dns config file
 * dns_bak_fp: file stream of dns backup file
 * pEntry: wan interface the DNS is obtained
 */
static int fixUpDns6_auto(FILE *dns_cnf_fp, FILE *dns_bak_fp, MIB_CE_ATM_VC_T *pEntry)
{
	char wanif[IFNAMSIZ];
	FILE *inf_rdnss = NULL;
	char rdnss_file[64] = {0};
	char rdnss_content[256] = {0};
	char *rdnss_pos = NULL;
	struct ipv6_ifaddr tmp_addr = {0};
	char file[64] = {0};
	char wan_str_addr[128] = {0};
	int M_bit = -1, O_bit = -1;
	char buf[1024]={0};
	unsigned int lifetime=0;
	char dns_ip[INET6_ADDRSTRLEN]={0};

	ifGetName(pEntry->ifIndex,wanif,sizeof(wanif));

	if (pEntry->dnsv6Mode == REQUEST_DNS)
	{
		snprintf(rdnss_file, sizeof(rdnss_file), "%s_%s", (char *)RA_INFO_FILE, wanif);
		inf_rdnss = fopen(rdnss_file, "r");
		if (inf_rdnss)
		{
			/* First get M O flag info. */
			while (fgets(rdnss_content, sizeof(rdnss_content), inf_rdnss) != NULL)
			{
				if ((rdnss_pos = strstr(rdnss_content, RA_INFO_M_BIT_KEY)) != NULL)
				{
					M_bit = atoi(rdnss_pos + strlen(RA_INFO_M_BIT_KEY));
					continue;
				}
				if ((rdnss_pos = strstr(rdnss_content, RA_INFO_O_BIT_KEY)) != NULL)
				{
					O_bit = atoi(rdnss_pos + strlen(RA_INFO_O_BIT_KEY));
					break;
				}
			}
			printf("%s: M_bit=%d, O_bit=%d\n", __func__, M_bit, O_bit);
			/* RFC4861 -- If the M flag is set, the O flag is redundant and
				can be ignored because DHCPv6 will return all
				available configuration information. */
			if (M_bit == 1)
				O_bit = 1;

			if (O_bit == 0) /* Trying to get DNS from RDNSS. */
			{
				fseek(inf_rdnss, 0L, SEEK_SET);
				while (fgets(rdnss_content, sizeof(rdnss_content), inf_rdnss) != NULL)
				{
					if ((rdnss_pos = strstr(rdnss_content, RA_INFO_RDNSS_KEY)) != NULL)
					{
						rdnss_pos += strlen(RA_INFO_RDNSS_KEY);
						sscanf(rdnss_pos, "%s %u", dns_ip, &lifetime);						
						if (lifetime >0) {
							// Backup to /var/resolv_backup.conf
							if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL)
							{								
								fprintf(dns_bak_fp, "%s\n", dns_ip);
							}
							add_dnsv6_dnsmasq(dns_cnf_fp, dns_ip, pEntry);
						}
					}
				}
			}
			else /* O_bit == 1, get DNS from DHCPv6 lease */
			{
				FILE *inf_resolv = NULL;
				char str_addr_v6[128] = {0};
				struct ipv6_ifaddr addr_v6 = {0};
				char line_content[128] = {0};
				char *new_line_p = NULL;

				snprintf(file, 64, "%s.%s", (char *)DNS6_RESOLV, wanif);

				inf_resolv = fopen(file,"r");
				if (inf_resolv)
				{
					while (fgets(line_content, sizeof(line_content), inf_resolv) != NULL)
					{
						new_line_p = strrchr(line_content, '\n');
						if(new_line_p)
							*new_line_p = '\0';

						if((strlen(line_content) == 0))
							continue;

						// Backup to /var/resolv_backup.conf
						if (isDefaultRouteWan(pEntry) && dns_bak_fp!=NULL)
						{
							fprintf(dns_bak_fp, "%s\n", line_content);
						}

						add_dnsv6_dnsmasq(dns_cnf_fp, line_content, pEntry);
					}
					fclose(inf_resolv);
				}
				else
					printf("can't get DNS info from DHCPv6 server with IPv6 WAN AUTO mode!\n");
			}
			fclose(inf_rdnss);
		} /* of inf_rdnss */
	} /* of pEntry->dnsv6Mode == REQUEST_DNS */
	else if (pEntry->dnsv6Mode == REQUEST_DNS_NONE) //User set static DNS on WEB case
	{
		fixUpDns6_static(dns_cnf_fp, dns_bak_fp, pEntry);
	}
	else if (pEntry->dnsv6Mode == DNS_SET_BY_API) //for Yueme DBUS set case
	{
		fixUpDns6_static(dns_cnf_fp, dns_bak_fp, pEntry);
	}
	return 0;
}
#endif

#if defined(CONFIG_00R0)
int is_INTERNET_group(int group)
{
	int i = 0, num = 0;
	MIB_CE_ATM_VC_T Entry;
	num = mib_chain_total(MIB_ATM_VC_TBL);
	for (i = 0; i < num; i++)
	{
		if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry))
			continue;

		if ((Entry.applicationtype & X_CT_SRV_INTERNET) && (Entry.itfGroupNum == group)) {
			return 1;
		}
	}

	return 0;
}

int is_INTERNET_itf_down()
{
	char ifname[IFNAMSIZ] = {0};
	struct in_addr inAddr;
	int i = 0, num = 0;
	MIB_CE_ATM_VC_T Entry;
	num = mib_chain_total(MIB_ATM_VC_TBL);

	for (i = 0; i < num; i++)
	{
		if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry))
			continue;

		if (Entry.enable == 0)
			continue;

		if (Entry.applicationtype & X_CT_SRV_INTERNET) {
			ifGetName(Entry.ifIndex, ifname, sizeof(ifname));
			if (getInAddr(ifname, IP_ADDR, (void *)&inAddr) == 1) {	
				return 0;
			}
			else {
				return 1;
			}
		}
	}

	//Cound not found INTERNET interface, actually should not go here
	return 1;
}
#endif

#ifdef CTC_DNS_TUNNEL
void write_dns_tunnel_conf(FILE *fp)
{
	MIB_CE_DNS_TUNNEL_T entry;
	int total, i;
	char *domain = NULL, ip_addr[40] = "";

	total = mib_chain_total(MIB_DNS_TUNNEL_TBL);
	for(i = 0 ; i < total ; i++)
	{
		if(!mib_chain_get(MIB_DNS_TUNNEL_TBL, i, (void *)&entry))
			continue;

		if(inet_ntop(AF_INET, (void *)entry.server_ip, ip_addr, sizeof(ip_addr)) == NULL)
		{
			fprintf(stderr, "WARNNING: server_ip of index %d is invalid\n", i);
			continue;
		}

		fprintf(fp, "reg-server=/%s/%s\n", entry.domain, ip_addr);
	}
}
#endif

//If VPN is set default gw, it should put the vpn dns to dnsmasq config file
void appendVpnDns(char *file)
{
	FILE *fp=NULL;
	char dns_info[64]={0};
	char line_buffer[64]={0};
	int fh=0;	
#if defined(CONFIG_RTL_MULTI_ETH_WAN) && defined(CONFIG_USER_DNSMASQ_DNSMASQ280)
	char *pchar=NULL;
	char vpn_ifname[16]={0};
	sscanf(file, "/etc/ppp/resolv.conf.%s",vpn_ifname);
#endif

	if((fp=fopen(file, "r"))!=NULL)
	{
		memset(dns_info,0,sizeof(dns_info));
		while(fgets(dns_info,sizeof(dns_info),fp))
		{
			if(strlen(dns_info)>7)
			{
				if((fh = open(DNSMASQ_CONF, O_RDWR|O_APPEND))>=0)
				{
					memset(line_buffer, 0, sizeof(line_buffer));
					#if defined(CONFIG_RTL_MULTI_ETH_WAN) && defined(CONFIG_USER_DNSMASQ_DNSMASQ280)
					if((pchar=strchr(dns_info, '@'))!=NULL)
					{
						*pchar='\0';						
						snprintf(line_buffer, sizeof(line_buffer), "server=%s@%s\n", dns_info, vpn_ifname);
						write(fh, line_buffer, strlen(line_buffer));
					}
					#else
					snprintf(line_buffer, sizeof(line_buffer), "server=%s", dns_info);					
					write(fh, line_buffer, strlen(line_buffer));
					#endif
					close(fh);
				}
			}		
		}
		fclose(fp);
	}
}

void updateVpnDnsToDnsmasqConf()
{
	int i;	
	char vpn_ifname[16]={0};
	char vpn_resolv_file[64]={0};	
	
#ifdef CONFIG_USER_L2TPD_L2TPD
	unsigned int l2tpEntryNum;
	MIB_L2TP_T l2tpEntry;
	
	l2tpEntryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<l2tpEntryNum; i++)
	{	
		if(!mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry))
			continue;

		if (l2tpEntry.dgw)
		{
			ifGetName(l2tpEntry.ifIndex, vpn_ifname, sizeof(vpn_ifname));
			snprintf(vpn_resolv_file, sizeof(vpn_resolv_file),"%s.%s", PPP_RESOLV,vpn_ifname);
			appendVpnDns(vpn_resolv_file);			
		}
	}
#endif
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	unsigned int pptpEntryNum;
	MIB_PPTP_T ptpEntry;
	
	pptpEntryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<pptpEntryNum; i++)
	{		
		if(!mib_chain_get(MIB_PPTP_TBL, i, (void *)&ptpEntry))
			continue;
		
		if (ptpEntry.dgw)
		{
			ifGetName(ptpEntry.ifIndex, vpn_ifname, sizeof(vpn_ifname));
			snprintf(vpn_resolv_file, sizeof(vpn_resolv_file),"%s.%s", PPP_RESOLV,vpn_ifname);
			appendVpnDns(vpn_resolv_file);			
		}
	}
#endif//endof CONFIG_USER_PPTP_CLIENT_PPTP	
}

// Mason Yu. for copy the ppp & dhcp nameserver to the /var/dnsmasq.conf
int fixUpDnsServer(char *itfname)
{
	FILE *dnsfp=fopen(DNSMASQ_CONF,"w");		/*save the DNS config into dnsmasq.conf*/
	FILE *dns2fp=fopen(RESOLV_BACKUP,"w");		/*save the DNS config into /var/resolv_backup.conf */
	unsigned int entryNum, i;
	MIB_CE_ATM_VC_T Entry;
	char wanif[IFNAMSIZ];
	char buf[1024]={0};
	char* p = NULL;
	char dns[16]={0};
	char dhcp_domain[MAX_NAME_LEN];

#ifdef CONFIG_USER_RTK_BRIDGE_MODE
	if(updateBridgeDns(itfname)>0){
		if(dnsfp != NULL)
			fclose(dnsfp);
		if(dns2fp != NULL)
			fclose(dns2fp);
			
#ifdef CONFIG_USER_CTC_EOS_MIDDLEWARE
		if(isFileExist((char *)RTK_RESTART_ELINKCLT_FILE))
		{
			char cmdBuf[64]={0};
			snprintf(cmdBuf, sizeof(cmdBuf), "echo 1 > %s", RTK_RESTART_ELINKCLT_FILE);
			va_cmd("/bin/sh", 2, 0, "-c", cmdBuf);
		}
#endif

#ifdef CONFIG_USER_ANDLINK_FST_BOOT_MONITOR
		notify_fstBootMonitor(itfname, 0, 1);
#endif

		return 1;
	}		
#endif

	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	if(dnsfp && dns2fp){
		FILE* infdns;
		char value[64];

		// Open dns log.
		if(access("/tmp/dnsmasq_debug", F_OK) == 0){
			printf("[%s:%d] Open dnsmasq log, write to /tmp/dnsmasq.log\n",__func__,__LINE__);
			fprintf(dnsfp, "log-queries\n");
			fprintf(dnsfp, "log-facility=/tmp/dnsmasq.log\n");
		}
		
		//user=
		//group=
		fprintf(dnsfp, "user=\n");
		fprintf(dnsfp, "group=\n");
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ280)
		fprintf(dnsfp, "domain-needed\n");
		fprintf(dnsfp, "bogus-priv\n");
#endif
		// Reserve a static DNS host name for wpad (to disable 'wpad' global query for this domain),
		// as suggested in Microsoft article 934846.
		dhcp_domain[0]=0;
		mib_get_s(MIB_ADSL_LAN_DHCP_DOMAIN, (void *)dhcp_domain, sizeof(dhcp_domain));
		if (dhcp_domain[0])
			fprintf(dnsfp, "local=/wpad.%s/\n", dhcp_domain);

#ifdef CONFIG_USER_PPPOMODEM
		snprintf(value, 64, "%s.%s%u", (char *)PPP_RESOLV, ALIASNAME_PPP, MODEM_PPPIDX_FROM);
		infdns=fopen(value,"r");					
		if(infdns){					
			while(!feof(infdns))
			{
				memset(buf,0,sizeof(buf));
				fgets(buf,sizeof(buf),infdns);						
				
				if((strlen(buf)==0)) 
					break;
					
				// Backup to /var/resolv_backup.conf	
				p = strchr(buf, '@');
				if (p) {
					memcpy(dns, buf, p-buf);
					dns[p-buf] = '\0';
					fprintf(dns2fp, "%s\n", dns);
				}
				fprintf(dnsfp, "server=%s", buf);
			}
			fclose(infdns);
		}
#endif
		
		for (i = 0; i < entryNum; i++) {
			struct in_addr inAddr;
			char ifname[IFNAMSIZ]="";

			/* Retrieve entry */
			if(!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry)){
				printf("fixUpDnsServer: cannot get ATM_VC_TBL(ch=%d) entry\n", i);
				fclose(dnsfp);
				fclose(dns2fp);
				return -1;
			}

			if (Entry.cmode == CHANNEL_MODE_BRIDGE)
				continue;

			if (Entry.DNSDisabled == 1)
				continue;

			ifGetName(Entry.ifIndex,wanif,sizeof(wanif));

#ifdef CONFIG_IPV6
			if (Entry.IpProtocol & IPVER_IPV4) 
			{
#endif
				// (1) Merge DNS server for dynamical link and dnsMode = REQUEST_DNS
				//	Entry->cmode == CHANNEL_MODE_PPPOE, CHANNEL_MODE_PPPOA
				if (Entry.dnsMode == REQUEST_DNS) //dynamic dns
				{
					fixUpDns4_auto(dnsfp, dns2fp, &Entry);
				}
				// (2) Merge DNS server for static link or if it is dynamical link with dnsMode=REQUEST_DNS_NONE|| DNS_SET_BY_API
				if ( ((Entry.cmode == CHANNEL_MODE_RT1483) || (Entry.cmode == CHANNEL_MODE_IPOE)
#ifndef CONFIG_TELMEX_DEV
					|| (Entry.cmode == CHANNEL_MODE_PPPOE)
#endif
					)
				&& (Entry.dnsMode != REQUEST_DNS) )
				//	Entry->cmode == CHANNEL_MODE_RT1483, CHANNEL_MODE_IPOE, CHANNEL_MODE_PPPOE
				//else if (Entry.dnsMode != REQUEST_DNS) //static dns, REQUEST_DNS_NONE, DNS_SET_BY_API
				{
					fixUpDns4_static(dnsfp, dns2fp, &Entry);
				}
#ifdef CONFIG_IPV6		
			}
#endif

#ifdef CONFIG_IPV6
			if (Entry.IpProtocol & IPVER_IPV6
#ifdef CONFIG_IPV6_SIT_6RD
				|| (Entry.IpProtocol == IPVER_IPV4 && Entry.v6TunnelType == V6TUNNEL_6RD)
#endif
#ifdef CONFIG_IPV6_SIT
				|| (Entry.IpProtocol == IPVER_IPV4 && (Entry.v6TunnelType == V6TUNNEL_6IN4) || (Entry.v6TunnelType == V6TUNNEL_6TO4))
#endif
			)
			{
				//(3) Handle IPv6 DNS server
		if (((Entry.AddrMode & IPV6_WAN_STATIC) && (Entry.dnsv6Mode != 1)) || (Entry.v6TunnelType == V6TUNNEL_6RD || Entry.v6TunnelType == V6TUNNEL_6IN4 || Entry.v6TunnelType == V6TUNNEL_6TO4))
				{
					fixUpDns6_static(dnsfp, dns2fp, &Entry);
				}
#ifdef CONFIG_USER_RTK_RAMONITOR
				else if (Entry.AddrMode & IPV6_WAN_AUTO_DETECT_MODE) /* Because web doesn't use DHCPv6 client, we try to look up RA M O flag to know if we need to get RDNSS
				        from RA. */
				{
					fixUpDns6_auto(dnsfp, dns2fp, &Entry);
				}
#endif
				else
				{
					fixUpDns6_other(dnsfp, dns2fp, &Entry);
				}
			}
#endif
#if defined(CONFIG_00R0)
			//For Test case 10.2, if remove INTERNET WAN, DNS query should go to VOICE WAN.
			if ((Entry.applicationtype&X_CT_SRV_VOICE)&&!(Entry.applicationtype&X_CT_SRV_INTERNET) 
				&& is_INTERNET_group(Entry.itfGroupNum) && is_INTERNET_itf_down()) {
				if ((DHCP_T)Entry.ipDhcp == DHCP_CLIENT)
					snprintf(value, 64, "%s.%s", (char *)DNS_RESOLV, wanif);
				if (Entry.cmode == CHANNEL_MODE_PPPOE || Entry->cmode == CHANNEL_MODE_PPPOA)
					snprintf(value, 64, "%s.%s", (char *)PPP_RESOLV, wanif);

				infdns=fopen(value,"r");
				if(infdns){
					while(!feof(infdns))
					{
						memset(buf,0,sizeof(buf));
						fgets(buf,sizeof(buf),infdns);

						if((strlen(buf)==0))
							break;
						printf("[%s:%d] Setup DNS for voice inf %s \n",__func__,__LINE__,buf);
						fprintf(dnsfp, "server=%s", buf);
					}
					fclose(infdns);
				}
			}
#endif
		}

#ifdef CONFIG_SUPPORT_AUTO_DIAG
		entryNum = mib_chain_total(MIB_SIMU_ATM_VC_TBL);
		for (i = 0; i < entryNum; i++)
		{
			if(!mib_chain_get(MIB_SIMU_ATM_VC_TBL, i, (void *)&Entry))
			{
				continue;
			}
#ifdef DUAL_STACK_LITE
			if(1==Entry.dslite_enable)
			{
				FILE* fp;
				int num;
				char addr[64]={0}, dns[64]={0}, aftr[64]={0}, buf[128];
				char strName[32];
				char strVal[64];
				struct ipv6_ifaddr ip6_addr;
				char filename[64];
				unsigned int ret;

				num=getifip6("ppp7", IPV6_ADDR_UNICAST, &ip6_addr, 1);
				if(!num)
				{
					//printf("[%s %d][SIMU]No ip6_addr on ppp7\n", __func__, __LINE__);
					break;
				}
				else
				{
					inet_ntop(AF_INET6, &ip6_addr.addr, addr, 64);
				}

				snprintf(filename, 64, "%s.ppp7", PATH_DHCLIENT6_LEASE);
				ret = getOptionFromleases(filename, NULL, dns, aftr);
				if(1==Entry.dslite_aftr_mode)
				{
					memcpy(aftr, Entry.dslite_aftr_hostname, 64);
					ret |= 4;
				}
				if(6==(ret&6))
				{
					if(inet_pton(AF_INET6, aftr, &ip6_addr)!=1 && aftr[0] != '\0')
					{
						//if aftr is IPv6 Address, do not add to dnsmasq.conf
						printf("[%s %d]server=/%s/%s@%s\n", __func__, __LINE__, aftr, dns, addr);
						fprintf(dnsfp, "server=/%s/%s@%s\n", aftr, dns, addr);
					}
				}
				else
				{
					printf("[%s %d]Add DNS failed, ret=%d.\n", __func__, __LINE__, ret);
				}
			}
#endif
		}
#endif

#ifdef CONFIG_USER_VXLAN
		char dns1[16]={0};
		char dns2[16]={0};
		int dns_count=0;
		struct in_addr inAddr;
		char ifname_vxlan[IFNAMSIZ]={0};
		MIB_CE_VXLAN_T Vxlan_entry;
		entryNum = mib_chain_total(MIB_VXLAN_TBL);
		char ipAddr[16];

		for (i = 0; i < entryNum; i++)
		{
			if(!mib_chain_get(MIB_VXLAN_TBL, i, (void *)&Vxlan_entry))
				continue;
			if (!Vxlan_entry.enable) continue;
			if (Vxlan_entry.work_mode == VXLAN_WORKMODE_ROUTING)
			{
				if (Vxlan_entry.vlan_enable)
					snprintf(ifname_vxlan, sizeof(ifname_vxlan), "%s.%d", Vxlan_entry.vxlan_ifname, Vxlan_entry.vlan);
				else
					snprintf(ifname_vxlan, sizeof(ifname_vxlan), "%s", Vxlan_entry.vxlan_ifname);

				switch(Vxlan_entry.addressing_type)
				{
					case VXLAN_ADDRESSTYPE_DHCP:
						if (strlen(Vxlan_entry.vxlan_ifname)==0 )
							continue;
						if (Vxlan_entry.vlan_enable)
							snprintf(value, 64, "%s.%s.%d", (char *)DNS_RESOLV, Vxlan_entry.vxlan_ifname, Vxlan_entry.vlan);
						else
							snprintf(value, 64, "%s.%s", (char *)DNS_RESOLV, Vxlan_entry.vxlan_ifname);
						if (!getInAddr(ifname_vxlan, IP_ADDR, (void *)&inAddr))
							continue;
						strncpy(ipAddr, inet_ntoa(*((struct in_addr *)&inAddr)), 16);

						infdns=fopen(value,"r");
						if(infdns){
							while(!feof(infdns))
							{
								memset(buf,0,sizeof(buf));
								fgets(buf,sizeof(buf),infdns);
								if((strlen(buf)==0))
									break;
								p = strchr(buf, '@');
								if (p) {
									memcpy(dns, buf, p-buf);
									dns[p-buf] = '\0';
									if (dns_count==0)
										strncpy(dns1, dns, sizeof(dns1));
									else
										strncpy(dns2, dns, sizeof(dns2));
									fprintf(dnsfp, "server=%s@%s\n", dns, ipAddr);
									dns_count++;
								}
							}
						}
						fclose(infdns);
						break;
					case VXLAN_ADDRESSTYPE_STATIC:
						if (strlen(Vxlan_entry.vxlan_ifname)==0 )
							continue;
						if (!getInAddr(ifname_vxlan, IP_ADDR, (void *)&inAddr))
							continue;
						strncpy(ipAddr, inet_ntoa(*((struct in_addr *)Vxlan_entry.ip_addr)), 16);
						strncpy(dns1, inet_ntoa(*((struct in_addr *)Vxlan_entry.dns_server_master)), 16);
						if(dns1[0])
							fprintf(dnsfp, "server=%s@%s\n", dns1, ipAddr);
						strncpy(dns2, inet_ntoa(*((struct in_addr *)Vxlan_entry.dns_server_slave)), 16);
						if(dns1[1])
							fprintf(dnsfp, "server=%s@%s\n", dns2, ipAddr);
						break;
					default:
						break;
				}
	//DNS port binding
#if defined(DNSQUERY_PORT_BINDING)
				if(Vxlan_entry.lan_interface){
					int lan_phy,j;
					int ret;
					unsigned char pmap[64]={0};
#ifdef WLAN_SUPPORT
					for(j=0;j<PMAP_WLAN1_VAP_END;j++)
					{
						if(((Vxlan_entry.lan_interface>> j) & 1)){
							if(j<=PMAP_ETH0_SW3){
								//handle lan port mapping itfGroup bit 0~3
								//use logical port instead of phyport to seprate wifi 2.4g, 5g
								sprintf(pmap, "%s%d,",pmap, j);
							}else{
								//handle wlan0 port mapping itfGroup bit 4~8,
								//handle wlan1 port mapping itfGroup bit 9~13
#ifdef CONFIG_COMMON_RT_API
								//use logical port instead of phyport to seprate wifi 2.4g, 5g
								sprintf(pmap, "%s%d,", pmap, j);
#endif
							}
						}
					}
					pmap[strlen(pmap) - 1] = '\0';
					if (dns1[0]){
						sprintf(buf, "%s@%s\n", dns1, ipAddr);
						fprintf(dnsfp, "server=$%s$%s",pmap,buf);
					}
					if (dns2[0]) {
						sprintf(buf, "%s@%s\n", dns2, ipAddr);
						fprintf(dnsfp, "server=$%s$%s",pmap,buf);
					}
#else
					//AUG_PRT("%s-%d %d:%d:%d:%d\n",__func__,__LINE__,re_map_tbl[0],re_map_tbl[1],re_map_tbl[2],re_map_tbl[3]);
					for(j=0;j<SW_LAN_PORT_NUM;j++)
					{
						if(((Vxlan_entry.lan_interface >> j) & 1)){
							//lan_phy = RG_get_lan_phyPortId(j);
							//use logical port instead of phyport to seprate wifi 2.4g, 5g
							sprintf(pmap, "%s%d,",pmap, j);
						}
					}
					pmap[strlen(pmap) - 1] = '\0';
					if (dns1[0]){
						sprintf(buf, "%s@%s\n", dns1, ipAddr);
						fprintf(dnsfp, "server=$%s$%s",pmap,buf);
					}
					if (dns2[0]) {
						sprintf(buf, "%s@%s\n", dns2, ipAddr);
						fprintf(dnsfp, "server=$%s$%s",pmap,buf);
					}

#endif
				}//lanInterface
#endif //DNSQUERY_PORT_BINDING
			}
		}
#endif


#ifdef CTC_DNS_TUNNEL
		write_dns_tunnel_conf(dnsfp);
#endif

#if defined(CONFIG_00R0) && defined(USER_WEB_WIZARD)
		int need_redirect = 0;
		unsigned char webwizard_flag = 0;
		if (mib_get_s(MIB_USER_WEB_WIZARD_FLAG, (void *)&webwizard_flag, sizeof(webwizard_flag))) {
			if (webwizard_flag == 1) {
				need_redirect = 1;
			}
			else {
				int isConnect = 0;
				int state;

				state = getGponONUState();
				if (state > RTK_GPONMAC_FSM_STATE_O1) {
					isConnect = 1;	
				}

				unsigned char internet_status = 0;
				mib_get_s(MIB_USER_TROUBLE_WIZARD_INTERNET_STATUS, (void *)&internet_status, sizeof(internet_status));
				if (isConnect == 0 && internet_status) {
					need_redirect = 1;
				}
			}
		}

		if (need_redirect == 1) {
			unsigned char lan_ip[IP_ADDR_LEN] = {0};
			char lan_ip_str[INET_ADDRSTRLEN] = {0};
			char lan_ip6_str[INET6_ADDRSTRLEN] = {0};
			struct ipv6_ifaddr ip6_addr[6] = {0};

			mib_get_s(MIB_ADSL_LAN_IP, lan_ip, sizeof(lan_ip));
			if (NULL != inet_ntop(AF_INET, lan_ip, lan_ip_str, INET_ADDRSTRLEN))
				fprintf(dnsfp, "address=/#/%s\n", lan_ip_str);

			mib_get_s(MIB_IPV6_LAN_LLA_IP_ADDR, lan_ip6_str, sizeof(lan_ip6_str));
			if (lan_ip6_str[0] != '\0')
				fprintf(dnsfp, "address=/#/%s\n", lan_ip6_str);
			else
			{
				if (getifip6(LANIF, IPV6_ADDR_LINKLOCAL, ip6_addr, 1) > 0)
				{
					if (inet_ntop(PF_INET6, &ip6_addr[0].addr, lan_ip6_str, INET6_ADDRSTRLEN))
						fprintf(dnsfp, "address=/#/%s\n", lan_ip6_str);
					else
						printf("%s: wrong LANIF LLA IP format!\n", __FUNCTION__);
				}
				else
					printf("%s: No LANIF LLA IP!\n", __FUNCTION__);
			}
		}
#endif
#if defined(CONFIG_E8B)
		if(check_user_is_registered() == 0
#ifdef CONFIG_SUPPORT_PON_LINK_DOWN_PROMPT
			||(isDevInPonMode() &&(getPONLinkState() == 0))
#endif
#ifdef COM_CUC_IGD1_AUTODIAG
			||(needAutoDiagRedirect())
#endif
		)
		{
			//If LOID is not registered
			unsigned char lan_ip[IP_ADDR_LEN] = {0};
			char lan_ip_str[INET_ADDRSTRLEN] = {0};
			char lan_ip6_str[INET6_ADDRSTRLEN] = {0};
			struct ipv6_ifaddr ip6_addr[6] = {0};


			mib_get_s(MIB_ADSL_LAN_IP, lan_ip, sizeof(lan_ip));
			if( NULL != inet_ntop(AF_INET, lan_ip, lan_ip_str, INET_ADDRSTRLEN))
				fprintf(dnsfp, "address=/#/%s\n", lan_ip_str);
			mib_get_s(MIB_IPV6_LAN_LLA_IP_ADDR, lan_ip6_str, sizeof(lan_ip6_str));
			if (lan_ip6_str[0] != '\0')
				fprintf(dnsfp, "address=/#/%s\n", lan_ip6_str);
			else
			{
				if (getifip6(LANIF, IPV6_ADDR_LINKLOCAL, ip6_addr, 1) > 0)
				{
					if (inet_ntop(PF_INET6, &ip6_addr[0].addr, lan_ip6_str, INET6_ADDRSTRLEN))
						fprintf(dnsfp, "address=/#/%s\n", lan_ip6_str);
					else
						printf("%s: wrong LANIF LLA IP format!\n", __FUNCTION__);
				}
				else
					printf("%s: No LANIF LLA IP!\n", __FUNCTION__);
			}
		}
#endif

		fclose(dnsfp);
		fclose(dns2fp);
		dnsfp = dns2fp = NULL;
		
	}
	if(dnsfp != NULL)
		fclose(dnsfp);
	if(dns2fp != NULL)
		fclose(dns2fp);	

	updateVpnDnsToDnsmasqConf();

	return 1;
}

void setup_dnsmasq(char* ifname)
{
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
	char cmd_tmp[256] = {0};

	if(ifname!=NULL){
		snprintf(cmd_tmp, sizeof(cmd_tmp), "sysconf send_unix_sock_message /var/run/systemd.usock do_restart_dnsrelay %s 1",ifname);
	}
	else{
		snprintf(cmd_tmp, sizeof(cmd_tmp), "sysconf send_unix_sock_message /var/run/systemd.usock do_restart_dnsrelay all 1");
	}	
	system(cmd_tmp);
#endif
}

#ifdef CONFIG_NET_IPGRE
unsigned char g_gre_mode;
unsigned char g_gre_idx;
unsigned char g_gre_endpoint_idx;

int setupGRE(void);
int setupGRE(void)
{	
	char wanip[16]="\0";
	char local[16];
	char remote[16]="\0";
	char remote1[16]="\0";
	char remote2[16]="\0";
	char ifname[IFNAMSIZ];
	char *wanifname=NULL;
	char brif[] = "br0";
	char brifVlan[] = "br0";
	MIB_GRE_T entry;
	char greVlan[24], vidStr[8], keyStr[16];;
	struct sockaddr_in IPaddr;
	struct addrinfo *servinfo;
	unsigned char gre_enable=0;

	if(!mib_chain_get(MIB_GRE_TBL, g_gre_idx, (void *)&entry))
		return 0;
	
	strncpy(ifname, (char *)GREIF[g_gre_idx], sizeof(ifname));	
	brif[2] = '0' + entry.itfGroup;	
	brifVlan[2] = '0' + entry.itfGroupVlan;
	snprintf(vidStr, sizeof(vidStr), "%u", entry.vlanid);
	snprintf(greVlan, sizeof(greVlan), "%s.%u", ifname, entry.vlanid);
	snprintf(keyStr, sizeof(keyStr), "%u", entry.key_value);
	
	// Delete old GRE Tunnel
	if (!g_gre_mode) {
		printf("setupGRE: delete %s GRE Tunnel\n", ifname);
		va_cmd(BRCTL, 3, 1, "delif", brif, ifname);
		va_cmd("/bin/ip", 4, 1, "link", "set", ifname, "down");
		va_cmd("/bin/ip", 3, 1, "link", "delete", ifname);
		
		// Delete GRE VLAN
		if (entry.vlanid != 0) {
			va_cmd(BRCTL, 3, 1, "delif", brifVlan, greVlan);		
			va_cmd("/bin/vconfig", 2, 1, "rem", greVlan);
			va_cmd(EBTABLES, 12, 1, "-t", "broute", (char *)FW_DEL, "BROUTING", "-i", ifname, "-p", "0x8100", "--vlan-id", vidStr, "-j", "DROP");
		}
		return 1;
	}

	if ( !mib_get_s(MIB_GRE_ENABLE, (void *)&gre_enable, sizeof(gre_enable)) )
		return 1;

	if(!entry.enable)
		return 1;

	if (g_gre_endpoint_idx==0) {
		servinfo = hostname_to_ip(entry.greIpAddr1, IPVER_IPV4);
		entry.nextEndpointIdx = 1;	  // Next is Backup Endpoint idx
		if (!servinfo)
		{
			printf("GRE URL1 is %s: fail to get address\n", entry.greIpAddr1);
			servinfo = hostname_to_ip(entry.greIpAddr2, IPVER_IPV4);
			if (!servinfo)
			{
				printf("GRE URL2 is %s: fail to get address\n", entry.greIpAddr2);
				return 0;
			}
			entry.nextEndpointIdx = 0;	// Next is Endpoint idx
		}
		memcpy(&IPaddr, servinfo->ai_addr, servinfo->ai_addrlen);
		strncpy(remote1, (char *)inet_ntoa(IPaddr.sin_addr), sizeof(remote1));
		snprintf(remote, 16, "%s", remote1);
	}
	else {
		servinfo = hostname_to_ip(entry.greIpAddr2, IPVER_IPV4);
		entry.nextEndpointIdx = 0;   // Next is Endpoint idx
		if (!servinfo)
		{
			printf("GRE URL2 is %s: fail to get address\n", entry.greIpAddr2);
			// Save Endpoint/Backup Endpoint Idx
			mib_chain_update(MIB_GRE_TBL, (void *)&entry, g_gre_idx);
			return 0;
		}
		memcpy(&IPaddr, servinfo->ai_addr, servinfo->ai_addrlen);
		strncpy(remote2, (char *)inet_ntoa(IPaddr.sin_addr), sizeof(remote2));
		snprintf(remote, 16, "%s", remote2);
	}
	freeaddrinfo(servinfo);
	strncpy(entry.conIpAddr, remote, sizeof(remote));
	printf("setupGRE: EndPoint IP is %s !\n", entry.conIpAddr);

	// Create a new GRE Tunnel(g_gre_mode is 1).
	// Get Internet WAN IP
	//(1) DirectConnect WAN
	if((wanifname=find_Route_WAN_IP( (struct in_addr *)&IPaddr.sin_addr, wanip))) {
		printf("setupGRE: Connect to Remote IP via route TBL!\n");
	}
	//(2)  Default GW WAN
	else if ((wanifname=find_Internet_WAN_IP(wanip)) == NULL) {
		printf("setupGRE: Get Internet WAN IP fail!\n");
		return 0;
	}
	if (wanifname != NULL && wanip != NULL)
		printf("setupGRE: Get Internet(%s) WAN IP %s\n", wanifname, wanip);
	strncpy(entry.layerName, wanifname, sizeof(entry.layerName));
	snprintf(local, 16, "%s", wanip);

	// config unTAG GRE
	//ip link add testgre type gretap remote 192.168.99.10 local 192.168.99.20 ttl 255
	//brctl addif br0 testgre
	//ip link set testgre up	
	va_cmd("/bin/ip", 11, 1, "link", "add", ifname, "type", "gretap", "remote", remote, "local", local, "ttl", "255");
	va_cmd(BRCTL, 3, 1, "addif", brif, ifname);
	va_cmd("/bin/ip", 4, 1, "link", "set", ifname, "up");
	
	// config TAG GRE	
	if (entry.vlanid != 0) {
		// (1) use vconfig to config vlan
		// vconfig add gret1 100	
		va_cmd("/bin/vconfig", 3, 1, "add", ifname, vidStr);
		// (2) use ifconfig to up interface
		// ifconfig gret1.100 up
		va_cmd(IFCONFIG, 2, 1, (char *)greVlan, "up");
		// (3) use brctl to add eth0.2.3 into br0 bridge
		// brctl addif br0 gret1.100 
		va_cmd(BRCTL, 3, 1, "addif", brifVlan, greVlan);
		// (4) set drop rule on BROUTING, then tag packet can go to bridge WAN via gret1.100
		// ebtables -t broute -A BROUTING -i gret1-p 0x8100 --vlan-id 100 -j DROP
		va_cmd(EBTABLES, 12, 1, "-t", "broute", (char *)FW_ADD, "BROUTING", "-i", ifname, "-p", "0x8100", "--vlan-id", vidStr, "-j", "DROP");
	}

	// Save Endpoint/Backup Endpoint Idx
	mib_chain_update(MIB_GRE_TBL, (void *)&entry, g_gre_idx);
	return 1;
}

static void *pthread_greSetup(void *arg)
{	
	setupGRE();
}

int do_set_gre(int argc, char *argv[])
{	
	pthread_t ptGREId;
	g_gre_mode = atoi(argv[1]);
	g_gre_idx = atoi(argv[2]);
	g_gre_endpoint_idx = atoi(argv[3]);
	//printf("g_gre_mode=%d, g_gre_idx=%d\n", g_gre_mode, g_gre_idx);
	
	if (g_gre_mode) {
		pthread_create(&ptGREId, NULL, pthread_greSetup, NULL);
		pthread_detach(ptGREId);
	}
	else
		setupGRE();
		
	return 1;
}
#endif

#ifdef DUAL_STACK_LITE
int do_ipv6_aftr(int argc, char *argv[])
{
	int ret = 0;
	if (argc < 3)
		return -1;

	if (rtk_tun46_generate_dhcp_mode_parameter(IPV6_DSLITE, argv[1], argv[2]) == 1)//argv[1]:rootIface, argv[2]:dslite.aftr.org
		ret = rtk_tun46_setup_tunnel(IPV6_DSLITE, argv[1]);
	
	return ret;
}
#endif

#ifdef CONFIG_USER_MAP_E
int do_mape_static_mode(int argc, char *argv[])
{
	int ret = 0;
	if (argc < 2)
		return -1;
	
	if (rtk_tun46_generate_static_mode_parameter(IPV6_MAPE, argv[1]) == 1)//argv[1]:rootIface
		ret = rtk_tun46_setup_tunnel(IPV6_MAPE, argv[1]);

	return ret;
}

int do_mape_dhcp_mode(int argc, char *argv[])
{
	int ret = 0;
	if (argc < 2)
		return -1;
	
	if (rtk_tun46_generate_dhcp_mode_parameter(IPV6_MAPE, argv[1], NULL) == 1)//argv[1]:rootIface
		ret = rtk_tun46_setup_tunnel(IPV6_MAPE, argv[1]);

	return ret;
}
#endif

#ifdef CONFIG_USER_MAP_T
int do_mapt_static_mode(int argc, char *argv[])
{
	int ret = 0;
	if (argc < 2)
		return -1;

	if (rtk_tun46_generate_static_mode_parameter(IPV6_MAPT, argv[1]) == 1)//argv[1]:rootIface
		ret = rtk_tun46_setup_tunnel(IPV6_MAPT, argv[1]);

	return ret;
}

int do_mapt_dhcp_mode(int argc, char *argv[])
{
	int ret = 0;
	if (argc < 2)
		return -1;
	
	if (rtk_tun46_generate_dhcp_mode_parameter(IPV6_MAPT, argv[1], NULL) == 1)//argv[1]:rootIface
		ret = rtk_tun46_setup_tunnel(IPV6_MAPT, argv[1]);

	return ret;
}

#endif

/*copy from startup.c:sys_setup()*/
/*it should be written in the utility.c,
  but this function need to link with -lcrypt.(crypt).
  increse the memory size about 300kbytes */
int do_update_user_account(int argc, char *argv[])
{
	FILE *fp = NULL;
	char userName[MAX_NAME_LEN], userPass[MAX_PASSWD_LEN];
#ifdef SAMBA_ACCOUNT_INDEPENDENT	
	char samba_user[MAX_RTK_NAME_LEN]={0}, samba_passwd[MAX_RTK_NAME_LEN]={0};
#endif
	char *xpass;
#ifdef ACCOUNT_CONFIG
	MIB_CE_ACCOUNT_CONFIG_T entry;
	unsigned int totalEntry;
#endif
#ifdef CONFIG_E8B
	unsigned char province_sichuan_e8c_backdoor_enable = 0;
	mib_get_s(PROVINCE_SICHUAN_E8C_BACKDOOR_ENABLE, (void *)&province_sichuan_e8c_backdoor_enable, sizeof(province_sichuan_e8c_backdoor_enable));
#endif
#ifdef CONFIG_MULTI_SMBD_ACCOUNT
	MIB_CE_SMB_ACCOUNT_T smbentry;
	int mibtotal=0;
	char smbUserName[MAX_SMB_NAME_LEN];
#endif
	int i;
	char salt[128];
	rtk_get_crypt_salt(salt, sizeof(salt));

	fp = fopen("/var/passwd", "w+");
	if (fp == NULL) {
		return -1;
	}
#ifdef ACCOUNT_CONFIG
	totalEntry = mib_chain_total(MIB_ACCOUNT_CONFIG_TBL); /* get chain record size */
	for (i=0; i<totalEntry; i++) {
		if (!mib_chain_get(MIB_ACCOUNT_CONFIG_TBL, i, (void *)&entry)) {
			printf("ERROR: Get account configuration information from MIB database failed.\n");
			fclose(fp);
			return -1;
		}
		strcpy(userName, entry.userName);
		strcpy(userPass, entry.userPassword);
		xpass = (char *)crypt(userPass, salt);
		if (xpass) {
			if (entry.privilege == (unsigned char)PRIV_ROOT)
				fprintf(fp, "%s:%s:0:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
			else
				fprintf(fp, "%s:%s:1:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
		}
	}
#endif
	// add root for radvd launch fail(check_conffile_perm fail)
#ifdef RTK_MULTI_AP_WFA
	fprintf(fp, "%s:%s:0:0:root:%s:%s\n", "root", "", PW_HOME_DIR, PW_CMD_SHELL);
#else
	fprintf(fp, "%s:%s:0:0:root:%s:%s\n", "root", "x", PW_HOME_DIR, PW_CMD_SHELL);
#endif

	mib_get_s( MIB_SUSER_NAME, (void *)userName, sizeof(userName) );
	mib_get_s( MIB_SUSER_PASSWORD, (void *)userPass, sizeof(userPass) );
	xpass = (char *)crypt(userPass, salt);
	if (xpass)
	{
#ifdef CONFIG_YUEME
		fprintf(fp, "%s:%s:1:1::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#else
		fprintf(fp, "%s:%s:0:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#endif
	}

#ifdef CONFIG_E8B
#ifdef CONFIG_CMCC_BACKDOOR
	//if(province_sichuan_e8c_backdoor_enable)
	{
		mib_get_s( MIB_HW_E8BDUSER_NAME, (void *)userName, sizeof(userName) );
		if(userName[0] == '\0')
		{
			mib_get_s( MIB_E8BDUSER_NAME, (void *)userName, sizeof(userName) );
			mib_get_s( MIB_E8BDUSER_PASSWORD, (void *)userPass, sizeof(userPass) );
		}
		else
			mib_get_s( MIB_HW_E8BDUSER_PASSWORD, (void *)userPass, sizeof(userPass) );

		xpass = (char *)crypt(userPass, salt);
	if (xpass)
		fprintf(fp, "%s:%s:0:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
	}
#endif
#endif

#if 0 // anonymous ftp
	// added for anonymous ftp
	fprintf(fp, "%s:%s:10:10::/tmp:/dev/null\n", "ftp", "x");
#endif
#ifdef CONFIG_YUEME
	fprintf(fp, "%s:%s:2:2::/tmp:/dev/null\n", "nobody", "x");
#else
	fprintf(fp, "%s:%s:0:0::/tmp:/dev/null\n", "nobody", "x");
#endif

	mib_get_s( MIB_USER_NAME, (void *)userName, sizeof(userName) );
	if (userName[0]) {
		mib_get_s( MIB_USER_PASSWORD, (void *)userPass, sizeof(userPass) );
		xpass = (char *)crypt(userPass, salt);
		if (xpass)
#if defined(CONFIG_00R0) //USER only can access Web, console/telnet/ftp will be blocked, IulianWu
			fprintf(fp, "%s:%s:1:0::%s:/dev/null\n", userName, xpass, PW_HOME_DIR);
#else
#ifdef CONFIG_YUEME
		fprintf(fp, "%s:%s:3:3::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#else
		fprintf(fp, "%s:%s:1:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#endif
#endif
	}
#ifdef CONFIG_USER_DBUS
	//already add before
	//fprintf(fp, "%s:%s:0:0:root:%s:%s\n", "root", "x", PW_HOME_DIR, PW_CMD_SHELL);
#endif

//add samba user
#ifdef SAMBA_ACCOUNT_INDEPENDENT	
	mib_get_s( MIB_SAMBA_USERNAME, (void *)samba_user, sizeof(samba_user) );
	if (samba_user[0]) {
		mib_get_s( MIB_SAMBA_PASSWORD, (void *)samba_passwd, sizeof(samba_passwd) );
		xpass = (char *)crypt(samba_passwd, salt);
		fprintf(fp, "%s:%s:1:0::%s:%s\n", samba_user, xpass, PW_HOME_DIR, PW_CMD_SHELL);
	}
#endif

	//add telnet user
#ifdef TELNET_ACCOUNT_INDEPENDENT
	mib_get_s( MIB_TELNET_USER, (void *)userName, sizeof(userName) );
	if (userName[0]) {
		mib_get_s( MIB_TELNET_PASSWD, (void *)userPass, sizeof(userPass) );
		xpass = (char *)crypt(userPass, salt);
#if defined(CONFIG_CMCC) //cmcc telnet account is the same with console account, the permission will be changed.
		//fprintf(fp, "%s:%s:0:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#elif defined(CONFIG_YUEME)
		fprintf(fp, "%s:%s:4:4::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#else
		fprintf(fp, "%s:%s:1:0::%s:%s\n", userName, xpass, PW_HOME_DIR, PW_CMD_SHELL);
#endif
	}
#endif

#ifdef CONFIG_MULTI_SMBD_ACCOUNT
	mibtotal = mib_chain_total(MIB_SMBD_ACCOUNT_TBL);
	for (i=0; i<mibtotal; i++)
	{
		if (!mib_chain_get(MIB_SMBD_ACCOUNT_TBL, i, (void *)&smbentry)){
			printf("ERROR: Get account configuration information from MIB database failed.\n");
			fclose(fp);
			return -1;
		}

		strcpy(smbUserName, smbentry.username);
		strcpy(userPass, smbentry.password);
		xpass = (char *)crypt(userPass, salt);
		if (xpass) {
			// Why i+500. We refer to https://www.samba.org/samba/docs/using_samba/ch09.html
			// It is still necessary to set up user accounts on the Unix side to make sure each client has a valid Unix UID and group ID (GID).
			// This is necessary for maintaining the file ownerships and permissions of the Unix security model.
#ifdef CONFIG_YUEME
			// Yueme 4.0 spec uid and gid should > 0
			fprintf(fp, "%s:%s:%d:%d::%s:/dev/null\n", smbUserName, xpass, i+500, i+500, PW_HOME_DIR);
#else
			fprintf(fp, "%s:%s:%d:0::%s:/dev/null\n", smbUserName, xpass, i+500, PW_HOME_DIR);
#endif
		}
	}
#endif

	fclose(fp);

#ifdef RESTRICT_PROCESS_PERMISSION
	chmod("/var/passwd",0666);
#endif

#ifdef CONFIG_USER_LXC
	fp = fopen("/var/group" , "a");
	if(fp)
	{
		fprintf(fp , "telecomadmin:x:0:telecomadmin\n");
		fprintf(fp , "root:x:0:root\n");
		fclose(fp);
	}
#endif

#ifdef CONFIG_USER_DBUS
	struct stat sb;
	if (stat("/opt/upt/apps/etc/dbus-1/system.conf", &sb) == -1)
	{
		printf("*** DBUS: USE default system.conf *** \n");
		system("cp /etc/dbus-1/system.conf.def /opt/upt/apps/etc/dbus-1/system.conf");
	}
	va_niced_cmd("/usr/sbin/dbus-daemon", 1, 0, "--system");
#endif

	if(chmod(PW_HOME_DIR, 0x1fd) != 0)	// let owner and group have write access
		printf("chmod failed: %s %d\n", __func__, __LINE__);

#ifdef CONFIG_USER_SAMBA
#ifdef CONFIG_MULTI_SMBD_ACCOUNT
#if (!defined(CONFIG_CMCC) && !defined(CONFIG_CU) && !defined(CONFIG_YUEME))
	initSmbPwd();
#endif
#endif
#endif

	return 1;
}

#ifdef EMBED
#ifndef MULTI_USER_PRIV
// Added by Mason Yu(2 level)
void writePasswdFile()
{
	FILE *fp, *fp2;
	char suPasswd[MAX_PASSWD_LEN], usPasswd[MAX_PASSWD_LEN];
	char suPasswdMD5[100], usPasswdMD5[100];
	char suName[MAX_NAME_LEN];
	char usName[MAX_NAME_LEN];
#ifdef CONFIG_E8B
	FILE *fp3;
	char e8bdPasswd[MAX_PASSWD_LEN], e8bdPasswdMD5[100], e8bdName[MAX_NAME_LEN];
	unsigned char province_sichuan_e8c_backdoor_enable = 0;
	mib_get_s(PROVINCE_SICHUAN_E8C_BACKDOOR_ENABLE, (void *)&province_sichuan_e8c_backdoor_enable, sizeof(province_sichuan_e8c_backdoor_enable));
	memset(e8bdPasswd, 0, sizeof(e8bdPasswd));
	memset(e8bdPasswdMD5, 0, sizeof(e8bdPasswdMD5));
	memset(e8bdName, 0, sizeof(e8bdName));
#endif

#ifdef ACCOUNT_CONFIG
	MIB_CE_ACCOUNT_CONFIG_T entry;
	unsigned int totalEntry;
	int i;

	totalEntry = mib_chain_total(MIB_ACCOUNT_CONFIG_TBL); /* get chain record size */
#endif

	// Added by Mason Yu for write superUser into Current Setting
	if ( !mib_get_s(MIB_SUSER_NAME, (void *)suName, sizeof(suName)) ) {
		printf("ERROR: Get superuser name from MIB database failed.\n");
		return;
	}

	if ( !mib_get_s(MIB_USER_NAME, (void *)usName, sizeof(usName)) ) {
		printf("ERROR: Get user name from MIB database failed.\n");
		return;
	}

	if ( !mib_get_s(MIB_SUSER_PASSWORD, (void *)suPasswd, sizeof(suPasswd)) ) {
		printf("ERROR: Set superuser password to MIB database failed.\n");
		return;
	}

	if ( !mib_get_s(MIB_USER_PASSWORD, (void *)usPasswd, sizeof(usPasswd)) ) {
		printf("ERROR: Set user password to MIB database failed.\n");
		return;
	}

#ifdef CONFIG_E8B
#if !defined(CONFIG_CMCC) && !defined(CONFIG_CU_BASEON_CMCC)
	mib_get_s(MIB_HW_E8BDUSER_NAME, (void *)e8bdName, sizeof(e8bdName));
	if(e8bdName[0] == '\0')
	{
		if ( !mib_get_s(MIB_E8BDUSER_NAME, (void *)e8bdName, sizeof(e8bdName) )) {
			printf("ERROR: Get E8BD name from MIB database failed.\n");
			return;
		}

		if ( !mib_get_s(MIB_E8BDUSER_PASSWORD, (void *)e8bdPasswd, sizeof(e8bdPasswd) )) {
			printf("ERROR: Set E8BD password to MIB database failed.\n");
			return;
		}
	}
	else
		mib_get_s(MIB_HW_E8BDUSER_PASSWORD, (void *)e8bdPasswd, sizeof(e8bdPasswd));

	calPasswd(e8bdPasswd, e8bdPasswdMD5);
#endif
#endif

	calPasswd(suPasswd, suPasswdMD5);
	calPasswd(usPasswd, usPasswdMD5);
	//calPasswd("realtek", PasswdMD5);
	//printf("PasswdMD5=%s\n", PasswdMD5);


	// boa.passwd  "/var/snmpComStr.conf"
	if ((fp = fopen("/var/boaUser.passwd", "w")) == NULL)
	{
		printf("***** Open file /var/boaUser.passwd failed !\n");
		return;
	}

	if ((fp2 = fopen("/var/boaSuper.passwd", "w")) == NULL)
	{
		printf("***** Open file /var/boaSuper.passwd failed !\n");
		fclose(fp);
		return;
	}

#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable)
	{
		if ((fp3 = fopen("/var/boaE8BD.passwd", "w")) == NULL)
		{
			printf("***** Open file /var/boaE8BD.passwd failed !\n");
			fclose(fp);
			fclose(fp2);
			return;
		}
	}
#endif

	fprintf(fp, "%s:%s\n", usName, usPasswdMD5);
	fprintf(fp, "%s:%s\n", suName, suPasswdMD5);
	fprintf(fp2, "%s:%s\n", suName, suPasswdMD5);
#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable && strlen(e8bdName) > 0)
	{
		fprintf(fp, "%s:%s\n", e8bdName, e8bdPasswdMD5);
		fprintf(fp2, "%s:%s\n", e8bdName, e8bdPasswdMD5);
		fprintf(fp3, "%s:%s\n", e8bdName, e8bdPasswdMD5);
	}
#endif

#ifdef ACCOUNT_CONFIG
	for (i=0; i<totalEntry; i++) {
		if (!mib_chain_get(MIB_ACCOUNT_CONFIG_TBL, i, (void *)&entry)) {
			printf("ERROR: Get account configuration information from MIB database failed.\n");
			fclose(fp);
			fclose(fp2);
#ifdef CONFIG_E8B
			if(province_sichuan_e8c_backdoor_enable)
				fclose(fp3);
#endif
			return;
		}
		calPasswd(entry.userPassword, usPasswdMD5);

		switch(entry.privilege) {
			case PRIV_USER:
				fprintf(fp, "%s:%s\n", entry.userName, usPasswdMD5);
				break;

			case PRIV_ENG:
				break;

			case PRIV_ROOT:
				fprintf(fp, "%s:%s\n", entry.userName, usPasswdMD5);
				fprintf(fp2, "%s:%s\n", entry.userName, usPasswdMD5);
				break;

			default:
				printf("Wrong privilege!\n");
				break;
		}
	}
#endif

	fclose(fp);
	fclose(fp2);
#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable)
		fclose(fp3);
#endif

	#ifdef SUPPORT_AUTH_DIGEST
	if(!(fp = fopen("/var/DigestUser.passwd", "w")))
	{
		printf("***** Open file /var/DigestUser.passwd failed !\n");
		return;
	}
	fprintf(fp, "%s\n%s\n%s\n%s\n", usName, usPasswd, suName, suPasswd);
	fclose(fp);

	if(!(fp = fopen("/var/DigestSuper.passwd", "w")))
	{
		printf("***** Open file /var/DigestSuper.passwd failed!\n");
		return;
	}
	fprintf(fp, "%s\n%s\n", suName, suPasswd);
	fclose(fp);
	#endif
	return;
}
#else
void writePasswdFile()
{
	FILE *fp;
#ifdef SUPPORT_AUTH_DIGEST
	FILE *fp2;
#endif
	char suName[MAX_NAME_LEN];
	char usName[MAX_NAME_LEN];
	char suPasswd[MAX_NAME_LEN], usPasswd[MAX_PASSWD_LEN];
	char suPasswdMD5[50], usPasswdMD5[50];
#ifdef CONFIG_E8B
	FILE *fp3;
	char e8bdPasswd[MAX_PASSWD_LEN], e8bdPasswdMD5[100], e8bdName[MAX_NAME_LEN];
	unsigned char province_sichuan_e8c_backdoor_enable = 0;
	mib_get_s(PROVINCE_SICHUAN_E8C_BACKDOOR_ENABLE, (void *)&province_sichuan_e8c_backdoor_enable, sizeof(province_sichuan_e8c_backdoor_enable));
	memset(e8bdPasswd, 0, sizeof(e8bdPasswd));
	memset(e8bdPasswdMD5, 0, sizeof(e8bdPasswdMD5));
	memset(e8bdName, 0, sizeof(e8bdName));
#endif
	MIB_CE_ACCOUNT_CONFIG_T entry;
	unsigned int totalEntry;
	int i;

	if (!mib_get_s(MIB_SUSER_NAME, (void *)suName, sizeof(suName))) {
		printf("ERROR: Get superuser name from MIB database failed.\n");
		return;
	}
	if (!mib_get_s(MIB_USER_NAME, (void *)usName, sizeof(usName))) {
		printf("ERROR: Get user name from MIB database failed.\n");
		return;
	}
	if (!mib_get_s(MIB_SUSER_PASSWORD, (void *)suPasswd, sizeof(suPasswd))) {
		printf("ERROR: Set superuser password to MIB database failed.\n");
		return;
	}
	if (!mib_get_s(MIB_USER_PASSWORD, (void *)usPasswd, sizeof(usPasswd))) {
		printf("ERROR: Set user password to MIB database failed.\n");
		return;
	}

#ifdef CONFIG_E8B
#if !defined(CONFIG_CMCC) && !defined(CONFIG_CU_BASEON_CMCC)
	mib_get_s(MIB_HW_E8BDUSER_NAME, (void *)e8bdName, sizeof(e8bdName));
	if(e8bdName[0] == '\0')
	{
		if ( !mib_get_s(MIB_E8BDUSER_NAME, (void *)e8bdName, sizeof(e8bdName))) {
			printf("ERROR: Get E8BD name from MIB database failed.\n");
			return;
		}
	
		if ( !mib_get_s(MIB_E8BDUSER_PASSWORD, (void *)e8bdPasswd, sizeof(e8bdPasswd))) {
			printf("ERROR: Set E8BD password to MIB database failed.\n");
			return;
		}
	}
	else
		mib_get_s(MIB_HW_E8BDUSER_PASSWORD, (void *)e8bdPasswd, sizeof(e8bdPasswd));
	
	calPasswd(e8bdPasswd, e8bdPasswdMD5);
#endif
#endif

	calPasswd(suPasswd, suPasswdMD5);
	calPasswd(usPasswd, usPasswdMD5);
#ifdef SUPPORT_AUTH_DIGEST
	if(!(fp2 = fopen("/var/DigestUser.passwd", "w")))
	{
		printf("***** Open file /var/DigestUser.passwd failed !\n");
		return;
	}
	fprintf(fpd, "%s\n%s\n%s\n%s\n", usName, usPasswd, suName, suPasswd);
#endif
	if ((fp = fopen("/var/boaUser.passwd", "w")) == NULL) {
		printf("***** Open file /var/boaUser.passwd failed !\n");
		return;
	}
#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable)
	{
		if ((fp3 = fopen("/var/boaE8BD.passwd", "w")) == NULL)
		{
			printf("***** Open file /var/boaE8BD.passwd failed !\n");
			fclose(fp);
#ifdef SUPPORT_AUTH_DIGEST
			fclose(fp2);
#endif
			return;
		}
	}
#endif

	fprintf(fp, "%s:%s\n", usName, usPasswdMD5);
	fprintf(fp, "%s:%s\n", suName, suPasswdMD5);
#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable && strlen(e8bdName) > 0)
	{
		fprintf(fp, "%s:%s\n", e8bdName, e8bdPasswdMD5);
#ifdef SUPPORT_AUTH_DIGEST
		fprintf(fp2, "%s:%s\n", e8bdName, e8bdPasswdMD5);
#endif
		fprintf(fp3, "%s:%s\n", e8bdName, e8bdPasswdMD5);
	}
#endif

	totalEntry = mib_chain_total(MIB_ACCOUNT_CONFIG_TBL); /* get chain record size */
	for (i=0; i<totalEntry; i++) {
		if (!mib_chain_get(MIB_ACCOUNT_CONFIG_TBL, i, (void *)&entry)) {
			printf("ERROR: Get account configuration information from MIB database failed.\n");
			fclose(fp);
#ifdef CONFIG_E8B
			if(province_sichuan_e8c_backdoor_enable)
				fclose(fp3);
#endif
			return;
		}
		calPasswd(entry.userPassword, usPasswdMD5);
#ifdef SUPPORT_AUTH_DIGEST
		fprintf(fp2, "%s\n%s\n", entry.userName, entry.userPassword);
#endif
		fprintf(fp, "%s:%s\n", entry.userName, usPasswdMD5);
	}
#ifdef SUPPORT_AUTH_DIGEST
	fclose(fp2);
#endif
	fclose(fp);
#ifdef CONFIG_E8B
	if(province_sichuan_e8c_backdoor_enable)
		fclose(fp3);
#endif

}
#endif
#endif

int do_write_boa_passwd_file(int argc, char *argv[])
{
	pid_t pid = 0;
	int logout_users = 1;

	writePasswdFile();

	if(argc >= 2)
		logout_users = atoi(argv[1]);

	// [BOA]Update auth hash table in order to use new Auth authorization.
	#ifndef CONFIG_YUEME
	if(logout_users)
	{
		pid = read_pid((const char *)BOA_PID);
		if (pid > 0) kill(pid, SIGHUP);
	}
	#endif
	return 1;
}

static void create_timer(int type);
static void del_timer(int type);

static void cfg_mib_update_fn(union sigval v);
#ifdef CONFIG_USER_SAMBA
static void do_restart_samba_fn(union sigval v);
#endif
#if defined(CONFIG_APACHE_FELIX_FRAMEWORK)
static void do_restart_osgi_permission_fn(union sigval v);
#endif
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
static void do_restart_dnsrelay_delay_fn(union sigval v);
#endif

timer_table_t timer_table[] = 
{
	[TIMER_TBL_MIB_UPDATE_DELAY] = {0, TIMER_TBL_MIB_UPDATE_DELAY, cfg_mib_update_fn, TIMER_DELAY_MIB_CONFIG},
#ifdef CONFIG_USER_SAMBA
	[TIMER_TBL_RESTART_SAMBA] = {0, TIMER_TBL_RESTART_SAMBA, do_restart_samba_fn, TIMER_DELAY_SMBD},
#endif
#if defined(CONFIG_APACHE_FELIX_FRAMEWORK)
	[TIMER_TBL_RESTART_OSGI_PERMISSION] = {0, TIMER_TBL_RESTART_OSGI_PERMISSION, do_restart_osgi_permission_fn, TIMER_DELAY_OSGI_PERMISSION},
#endif
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
	[TIMER_TBL_RESTART_DNS] = {0, TIMER_TBL_RESTART_DNS, do_restart_dnsrelay_delay_fn, TIMER_DELAY_DNS},
#endif
};

int timer_table_size = sizeof(timer_table)/sizeof(timer_table_t);

/*
 *	Timer Function
 */
static void create_timer(int type)
{
    struct sigevent sev;
    struct itimerspec its;
	
	if(type<0 || type >= timer_table_size || type != timer_table[type].eid)
	{
		printf("[SYSTEMD][%s] Error Timer event (%d)\n", __FUNCTION__, type);
		return;
	}
	
	//printf("%s:%d sec=%d\n", __FUNCTION__, __LINE__, sec);
	memset(&sev, 0, sizeof(struct sigevent));
	memset(&its, 0, sizeof(struct itimerspec));

	sev.sigev_value.sival_int = 111;
    sev.sigev_notify = SIGEV_THREAD;
	sev.sigev_notify_function = timer_table[type].handle;
    sev.sigev_value.sival_ptr = &timer_table[type].timerid;
    if(timer_create(CLOCK_MONOTONIC, &sev, &timer_table[type].timerid) == -1)
        perror("timer_create");

    its.it_value.tv_sec = timer_table[type].interval;
    its.it_value.tv_nsec = 0;
    //its.it_interval.tv_sec = its.it_value.tv_sec;
    //its.it_interval.tv_nsec = its.it_value.tv_nsec;

    if(timer_settime(timer_table[type].timerid, 0, &its, NULL) == -1)
        perror("timer_settime");
    return;
}

static void del_timer(int type)
{
	if(type<0 || type >= timer_table_size || type != timer_table[type].eid)
	{
		printf("[SYSTEMD][%s] Error Timer event (%d)\n", __FUNCTION__, type);
		return;
	}
	
	//printf("%s:%d del_timer\n", __FUNCTION__, __LINE__);
	if(timer_table[type].timerid != 0){
		if(timer_delete(timer_table[type].timerid) !=0){
			perror("timer_delete");
		}
		timer_table[type].timerid = 0;
	}
}

static void cfg_mib_update_fn(union sigval v)
{
	printf("%s:%d delay mib commit\n", __FUNCTION__, __LINE__);
	
	system("mib commit cs now");
	
	del_timer(TIMER_TBL_MIB_UPDATE_DELAY);
}


int do_cs_mib_update_delay(int argc, char *argv[])
{
	del_timer(TIMER_TBL_MIB_UPDATE_DELAY);
	create_timer(TIMER_TBL_MIB_UPDATE_DELAY);

	return 1;
}


#ifdef CONFIG_USER_SAMBA
static void do_restart_samba_fn(union sigval v)
{
	del_timer(TIMER_TBL_RESTART_SAMBA);

	stopSamba();
	sleep(1);
	startSamba();
}

int do_restart_samba(int argc, char *argv[])
{
	del_timer(TIMER_TBL_RESTART_SAMBA);
	create_timer(TIMER_TBL_RESTART_SAMBA);
	
	return 1;
}
#endif

#if defined(CONFIG_APACHE_FELIX_FRAMEWORK)
static void do_restart_osgi_permission_fn(union sigval v)
{
	del_timer(TIMER_TBL_RESTART_OSGI_PERMISSION);

	system("echo restart > /tmp/permission_fifo &");
}

int do_restart_osgi_permission(int argc, char *argv[])
{
	del_timer(TIMER_TBL_RESTART_OSGI_PERMISSION);
	create_timer(TIMER_TBL_RESTART_OSGI_PERMISSION);
	
	return 1;
}
#endif

#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
static void do_restart_dnsrelay_delay_fn(union sigval v)
{
	printf("%s:%d delay dns\n", __FUNCTION__, __LINE__);
	do_restart_dnsrelay_delay("all");
	del_timer(TIMER_TBL_RESTART_DNS);
}

int do_restart_dnsrelay_delay(char* intf)
{
	fixUpDnsServer(intf);
	do_restart_dnsrelay_func();

	return 1;
}
#endif

int do_restart_dnsrelay(int argc, char *argv[])
{
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
	if(argc ==3){
		del_timer(TIMER_TBL_RESTART_DNS);
		if(atoi(argv[2]) == 0){ //restart and no delay
			printf("%s:%d no delay dns\n", __FUNCTION__, __LINE__);
			do_restart_dnsrelay_delay(argv[1]);
		}
		else if(atoi(argv[2]) == 1){ //restart and delay
			create_timer(TIMER_TBL_RESTART_DNS);
		}
		else if(atoi(argv[2]) == 2){ //reload and delay
			fixUpDnsServer(argv[1]);
			int dnsrelaypid=0;
			dnsrelaypid = read_pid((char*)DNSRELAYPID);
			if(dnsrelaypid > 0){
				kill(dnsrelaypid, SIGHUP);
			}
		}
	}
#endif
	return 1;
}

#ifdef WLAN_HAPD
#ifdef WLAN_WPS_HAPD
int do_wlan_hostapd_wps_new_settings(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

	if(argc == 3){
		DBG(LOG_DEBUG,"wlan interface = %s WPS-NEW-AP-SETTINGS %s\n", argv[1], argv[2]);
		rtk_wlan_update_wlan_wps_from_string(argv[1], argv[2]);
	}
	else{
		DBG(LOG_DEBUG,"wlan interface = %s WPS-NEW-AP-SETTINGS\n", argv[1]);
		rtk_wlan_update_wlan_wps_from_file(argv[1]);
	}

	return 1;
}

int do_wlan_hostapd_wps_success(int argc, char *argv[])
{
	int i;
	char ifname2[IFNAMSIZ]={0};
	MIB_CE_MBSSIB_T WlanEnable_Entry;
	int vwlanidx=-1;

	if (argc < 2)
		return -1;

	DBG(LOG_DEBUG,"wlan interface = %s\n", argv[1]);
#ifdef WIFI5_WIFI6_COMP
	for(i=0; i<NUM_WLAN_INTERFACE; i++)
	{
		memset(ifname2,0,sizeof(ifname2));
		snprintf(ifname2, sizeof(ifname2), WLAN_IF, i);
		if(!memcmp(ifname2,argv[1],sizeof(ifname2)))
			continue;
		memset(&WlanEnable_Entry,0,sizeof(MIB_CE_MBSSIB_T));
		if(mib_chain_get_wlan(ifname2,&WlanEnable_Entry,&vwlanidx)==0)
		{
			if(WlanEnable_Entry.wlanMode == AP_MODE && !WlanEnable_Entry.wlanDisabled
				&& !WlanEnable_Entry.wsc_disabled && rtk_wlan_get_wps_status(ifname2))
			{
				rtk_wlan_cancel_wps(ifname2);
			}
		}
			
	}
#endif
	return 1;
}
#endif
int do_wlan_channel_change_event(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

//#ifndef WIFI5_WIFI6_COMP
	rtk_wlan_channel_change_event(argv[1]);
//#endif
	return 1;
}

int do_wlan_ap_sta_connect_event(int argc, char *argv[])
{
	if (argc < 3)
		return -1;

#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)

	if(rtk_get_dynamic_load_balance_enable() != 0)
	{
		rtk_set_load_balance_mac_iptables(argv[1],argv[2], 1);
	}

			else if(!strcmp(event_str, AP_STA_DISCONNECTED))
			{
				if(rtk_get_dynamic_load_balance_enable() != 0)
				{
					rtk_set_load_balance_mac_iptables(ifname, macstr_tmp, 0);
				}
			}
#endif
	return 1;
}

int do_wlan_ap_sta_disconnect_event(int argc, char *argv[])
{
	if (argc < 3)
		return -1;

#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
	if(rtk_get_dynamic_load_balance_enable() != 0)
	{
		rtk_set_load_balance_mac_iptables(argv[1], argv[2], 0);
	}
#endif
	return 1;
}

int do_wlan_ap_sta_psk_mismatch_event(int argc, char *argv[])
{
	if (argc < 3)
		return -1;

#ifdef CONFIG_USER_CTCAPD
	unsigned char mac_tmp[6]={0};
	char tmpbuf[200]={0};
	convertMacFormat(argv[2], mac_tmp);
	snprintf(tmpbuf,sizeof(tmpbuf),"ubus send \"passworderror\" \'{\"stamac\": \"%02X%02X%02X%02X%02X%02X\"}\'",
		mac_tmp[0],mac_tmp[1],mac_tmp[2],mac_tmp[3],mac_tmp[4],mac_tmp[5]);
	system(tmpbuf);
#endif
	return 1;
}

#endif
#ifdef WLAN_WPAS
#ifdef WLAN_WPS_WPAS
int do_wlan_wpas_wps_success(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

	DBG(LOG_DEBUG,"wlan interface = %s\n", argv[1]);

	rtk_wlan_update_wlan_client_wps_from_file(argv[1]);


	return 1;
}
int do_wlan_store_wpas_wps_status(int argc, char *argv[])
{
	if (argc < 3)
		return -1;

	DBG(LOG_DEBUG,"wlan interface = %s status %s\n", argv[1], argv[2]);

	rtk_wlan_store_wpas_wps_status(argv[2], argv[1]);

	return 1;
}
#endif

int do_wlan_sta_connect_event(int argc, char *argv[])
{
	if (argc < 2)
		return -1;

#ifdef WIFI5_WIFI6_COMP
	if(rtk_wlan_is_vxd_ifname(argv[1]))
	{
#ifdef ARP_LOOP_DETECTION
		link_change_notify_to_map_checker( argv[1]);
#endif
	}
#endif
	return 1;
}

#endif

#if defined(CONFIG_USER_PPPD)
struct lcp_hdr {
	unsigned char type;
	unsigned char id;
	unsigned short total_len;	/* include lcp hdr */
};

struct PPPPacket {
//    struct ethhdr ehdr;		/* Ethernet header */
	/* PPP header */
    unsigned char ver_type;	/* PPPoE Version (must be 1) */
							/* PPPoE Type (must be 1) */
    unsigned char code;		/* PPPoE code */
    unsigned short session;	/* PPPoE session */
    unsigned short payload_len;	/* Payload length */
    unsigned char payload[1494]; /* Maximun PPP Payload (1500-6) */
};

int get_ifindex(char *dev)
{
	int s;
	struct ifreq req;
	int err;
	strcpy(req.ifr_name, dev);
	if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
	{
		printf("[%s %d]:socket() error.\n", __func__, __LINE__);
		return -1;
	}
	err = ioctl(s, SIOCGIFINDEX, &req);
	close(s);
	if (err == -1)
	{
		printf("[%s %d]:ioctl error.\n", __func__, __LINE__);
		return -1;
	}

	return req.ifr_ifindex;
}

static int sendLcpTeminateReq(char* ifname, MIB_CE_PPPOE_SESSION_T *pEntry)
{
	int sock_fd=-1,total_len=0, ret=0;
	struct ifreq ifr;
	struct sockaddr_ll ethaddr;
	unsigned char pkt_buf[1500];
	struct PPPPacket *lcp_pkt=NULL;
	struct lcp_hdr lcp_header;

	memset(&ifr, 0, sizeof(struct ifreq));

	if(!ifname || !pEntry){
		fprintf(stderr, "[%s:%d] NULL parameter\n", __FUNCTION__, __LINE__);
		return -1;
	}

	if(pEntry->sessionId == 0){
		fprintf(stderr, "[%s:%d] ppp session id is zero, return.\n", __FUNCTION__, __LINE__);
		return -1;
	}

	if (( sock_fd = socket(AF_PACKET, SOCK_DGRAM, 0)) == -1) {
		fprintf(stderr, "[%s:%d] %s\n", __FUNCTION__, __LINE__, strerror(errno));
		return -1;
	}

	memset(&ifr, 0x0, sizeof(ifr));
	strncpy(ifr.ifr_name, ifname, sizeof(ifr.ifr_name)-1);
	ret = ioctl (sock_fd, SIOCGIFHWADDR, &ifr);
	if (ret < 0) {
		fprintf(stderr, "[%s:%d] Bad device name: %s\n", __FUNCTION__, __LINE__, ifname);
		goto ERROR;
	}

	memset(&ethaddr, 0, sizeof(ethaddr));
	ethaddr.sll_family = AF_PACKET;
	ethaddr.sll_protocol = htons(ETH_P_PPP_SES);
	ethaddr.sll_ifindex = get_ifindex(ifname);
	if(ethaddr.sll_ifindex == -1){
		fprintf(stderr, "[%s:%d] Bad ifIndex for %s\n", __FUNCTION__, __LINE__, ifname);
		goto ERROR;
	}

	ethaddr.sll_hatype = MAC_ADDR_LEN;
	ethaddr.sll_pkttype = PACKET_OTHERHOST;
	memcpy(&ethaddr.sll_addr, ifr.ifr_hwaddr.sa_data, MAC_ADDR_LEN);

	/* bind to socket */
	if (bind(sock_fd, (struct sockaddr*)&ethaddr, sizeof(ethaddr)))
	{
		fprintf(stderr, "[%s %d]:bind socket error\n", __FUNCTION__, __LINE__);
		goto ERROR;
	}

	// Prepare LCP terminate request packet
	memset(pkt_buf, 0x0, sizeof(pkt_buf));
	lcp_pkt = (struct PPPPacket *)pkt_buf;

	/* Step1: Fill in ppp header */
	lcp_pkt->ver_type = 0x11;	/* PPPoE Version (must be 1) */
								/* PPPoE Type (must be 1) */
	lcp_pkt->code = 0x00; 		/*CODE_SESS*/
	lcp_pkt->session = htons(pEntry->sessionId);

	/* Step2: Fill Point to Point Protocol */
	lcp_pkt->payload[lcp_pkt->payload_len++] = 0xC0;
	lcp_pkt->payload[lcp_pkt->payload_len++] = 0x21;

	/* Step3: Fill LCP header */
	memset(&lcp_header, 0x0, sizeof(lcp_header));
	lcp_header.type=0x5;		/* Termination Req */
	lcp_header.id=0x1; 			/* Fake LCP Identifier */
	lcp_header.total_len=0x4;	/* Total LCP length (No payload) */

	memcpy(&lcp_pkt->payload[lcp_pkt->payload_len], &lcp_header, sizeof(lcp_header));
	lcp_pkt->payload_len += sizeof(lcp_header);

	total_len = (int) (lcp_pkt->payload_len + 6); /* ppp header length is 6 */
	memcpy(&ethaddr.sll_addr, pEntry->acMac, MAC_ADDR_LEN);

	ret = sendto(sock_fd, (void *)lcp_pkt, total_len, 0, (struct sockaddr *)&ethaddr, sizeof(ethaddr));
	if(ret < 0){
		perror("Could not send data: ");
		goto ERROR;
	}

	if(sock_fd) close(sock_fd);
	return 0;
ERROR:
	if(sock_fd) close(sock_fd);
	return -1;
}

static int sendPADT(char* ifname, MIB_CE_PPPOE_SESSION_T *pEntry)
{
	int sock_fd=-1,total_len=0, ret=0;
	struct ifreq ifr;
	struct sockaddr_ll ethaddr;
	unsigned char pkt_buf[1500];
	struct PPPPacket *padt_pkt=NULL;
	unsigned short *ushort=NULL;
	const char *tag_value="Device Unexpected Shutdown";

	memset(&ifr, 0, sizeof(struct ifreq));

	if(!ifname || !pEntry){
		fprintf(stderr, "[%s:%d] NULL parameter\n", __FUNCTION__, __LINE__);
		return -1;
	}

	if(pEntry->sessionId == 0){
		fprintf(stderr, "[%s:%d] ppp session id is zero, return.\n", __FUNCTION__, __LINE__);
		return -1;
	}

	if (( sock_fd = socket(AF_PACKET, SOCK_DGRAM, 0)) == -1) {
		fprintf(stderr, "[%s:%d] %s\n", __FUNCTION__, __LINE__, strerror(errno));
		return -1;
	}

	memset(&ifr, 0x0, sizeof(ifr));
	strncpy(ifr.ifr_name, ifname, sizeof(ifr.ifr_name)-1);
	ret = ioctl (sock_fd, SIOCGIFHWADDR, &ifr);
	if (ret < 0) {
		fprintf(stderr, "[%s:%d] Bad device name: %s\n", __FUNCTION__, __LINE__, ifname);
		goto ERROR;
	}

	memset(&ethaddr, 0, sizeof(ethaddr));
	ethaddr.sll_family = AF_PACKET;
	ethaddr.sll_protocol = htons(0x8863);	/* PPPoE Discovery */
	ethaddr.sll_ifindex = get_ifindex(ifname);
	if(ethaddr.sll_ifindex == -1){
		fprintf(stderr, "[%s:%d] Bad ifIndex for %s\n", __FUNCTION__, __LINE__, ifname);
		goto ERROR;
	}

	ethaddr.sll_hatype = MAC_ADDR_LEN;
	ethaddr.sll_pkttype = PACKET_OTHERHOST;
	memcpy(&ethaddr.sll_addr, ifr.ifr_hwaddr.sa_data, MAC_ADDR_LEN);

	/* bind to socket */
	if (bind(sock_fd, (struct sockaddr*)&ethaddr, sizeof(ethaddr)))
	{
		fprintf(stderr, "[%s %d]:bind socket error\n", __FUNCTION__, __LINE__);
		goto ERROR;
	}

	// Prepare PADT packet
	memset(pkt_buf, 0x0, sizeof(pkt_buf));
	padt_pkt = (struct PPPPacket *)pkt_buf;

	/* Step1: Fill in ppp header */
	padt_pkt->ver_type = 0x11;	/* PPPoE Version (must be 1) */
								/* PPPoE Type (must be 1) */
	padt_pkt->code = 0xA7; 		/* PADT */
	padt_pkt->session = htons(pEntry->sessionId);

	/* Step2: Fill PPPoE Tags */
	// Tag Type(0x0203) is "Generic Error"
	ushort = (unsigned short*)&padt_pkt->payload[padt_pkt->payload_len];
	*ushort = 0x0203;
	padt_pkt->payload_len += sizeof(unsigned short);

	// Tag Length
	ushort = (unsigned short*)&padt_pkt->payload[padt_pkt->payload_len];
	*ushort = strlen(tag_value);
	padt_pkt->payload_len += sizeof(unsigned short);

	// Tag Value
	memcpy(&padt_pkt->payload[padt_pkt->payload_len], tag_value, strlen(tag_value));
	padt_pkt->payload_len += strlen(tag_value);

	total_len = (int) (padt_pkt->payload_len + 6); /* ppp header length is 6 */
	memcpy(&ethaddr.sll_addr, pEntry->acMac, MAC_ADDR_LEN);

	ret = sendto(sock_fd, (void *)padt_pkt, total_len, 0, (struct sockaddr *)&ethaddr, sizeof(ethaddr));
	if(ret < 0){
		perror("Could not send data: ");
		goto ERROR;
	}

	if(sock_fd) close(sock_fd);
	return 0;
ERROR:
	if(sock_fd) close(sock_fd);
	return -1;
}


/*
 *	[update|del] [ppp dev]", "update or delete ppp session id for [ppp dev].
 */
int do_update_ppp_session_id(int argc, char *argv[]){
	MIB_CE_ATM_VC_T vc_entry;
	char action=0;	// 1: update, 2:delete
	char phyif[IFNAMSIZ]={0}, line[128]={0};
	FILE *fd=NULL;
	const char *pppoe_file="/proc/net/pppoe";
	char tmpSessId[16], tmpMac[32], tmpIntf[IFNAMSIZ];
	unsigned int totalEntry;
	MIB_CE_PPPOE_SESSION_T Entry;
	int recordNum=0;

	if (argc != 3)
		return -1;

	if(!strncasecmp(argv[1], "update", strlen("update"))){
		action=1;
	}else if(strncasecmp(argv[1], "del", strlen("del"))){
		action=2;
	}else{
		fprintf(stderr, "[%s:%d] known action(%s), only support \"update\" or \"del\"\n", __FUNCTION__, __LINE__, argv[1]);
		return -1;
	}

	if(strncmp(argv[2], ALIASNAME_PPP, strlen(ALIASNAME_PPP))){
		fprintf(stderr, "[%s:%d] %s is not ppp interface\n", __FUNCTION__, __LINE__, argv[2]);
		return -1;
	}

	if (!getATMVCEntryByIfName(argv[2], &vc_entry)){
		DBG(LOG_ERR, "%s: with wan %s failed!!!\n", __FUNCTION__, argv[2]);
		return -1;
	}

	fd=fopen(pppoe_file, "r");
	if(fd){
		ifGetName(PHY_INTF(vc_entry.ifIndex), phyif, sizeof(phyif));

		fgets(line , sizeof(line), fd);
		while(fgets(line , sizeof(line), fd) != NULL ){
			if(3 != sscanf(line, "%s %s %s", tmpSessId, tmpMac, tmpIntf))
				continue;

			if(strncmp(phyif, tmpIntf, strlen(phyif)))
				continue;

			totalEntry = mib_chain_total(MIB_PPPOE_SESSION_TBL); /* get chain record size */
			for (recordNum=0; recordNum<totalEntry; recordNum++) {
				if (!mib_chain_get(MIB_PPPOE_SESSION_TBL, recordNum, (void *)&Entry)) {
					fprintf(stderr, "[%s:%d] Get chain record error!\n", __FUNCTION__, __LINE__);
					continue;
				}

				if(Entry.uifno == vc_entry.ifIndex)
					break;
			}

			switch(action){
			case 1:
				memset(&Entry, 0x0, sizeof(Entry));
				Entry.uifno = vc_entry.ifIndex;
				Entry.sessionId = strtol(tmpSessId, NULL,16);
				sscanf(tmpMac, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", &Entry.acMac[0],
																&Entry.acMac[1],
																&Entry.acMac[2],
																&Entry.acMac[3],
																&Entry.acMac[4],
																&Entry.acMac[5]);

				if(recordNum == totalEntry){
					mib_chain_add(MIB_PPPOE_SESSION_TBL, &Entry);
				}else{
					mib_chain_update(MIB_PPPOE_SESSION_TBL, &Entry, recordNum);
				}
				Commit();
				break;
			case 2:
				if(recordNum != totalEntry){
					mib_chain_delete(MIB_PPPOE_SESSION_TBL, recordNum);
					Commit();
				}
				break;
			default:
				fprintf(stderr, "[%s:%d] unknow action(%d) for %s\n", __FUNCTION__, __LINE__, action, argv[2]);
				break;
			}
		}

		fclose(fd);
	}

	return 1;
}

/*
 *	disconnection old ppp session for [ppp device].
 */
int do_disconn_old_ppp_session(int argc, char *argv[]){
	MIB_CE_ATM_VC_T vc_entry;
	unsigned int totalEntry;
	MIB_CE_PPPOE_SESSION_T Entry;
	int recordNum=0, ret=-1;
	char phyif[IFNAMSIZ]={0};

	if (argc != 2)
		return -1;

	if(strncmp(argv[1], ALIASNAME_PPP, strlen(ALIASNAME_PPP))){
		fprintf(stderr, "[%s:%d] %s is not ppp interface\n", __FUNCTION__, __LINE__, argv[1]);
		return -1;
	}

	if (!getATMVCEntryByIfName(argv[1], &vc_entry)){
		DBG(LOG_ERR, "%s: with wan %s failed!!!\n", __FUNCTION__, argv[1]);
		return -1;
	}

	totalEntry = mib_chain_total(MIB_PPPOE_SESSION_TBL); /* get chain record size */
	for (recordNum=0; recordNum<totalEntry; recordNum++) {
		if (!mib_chain_get(MIB_PPPOE_SESSION_TBL, recordNum, (void *)&Entry)) {
			fprintf(stderr, "[%s:%d] Get chain record error!\n", __FUNCTION__, __LINE__);
			continue;
		}

		if(Entry.uifno == vc_entry.ifIndex){
			ifGetName(PHY_INTF(vc_entry.ifIndex), phyif, sizeof(phyif));
			fprintf(stderr, "[%s:%d] Send LCP Termination and PADT to %s(%s)\n", __FUNCTION__, __LINE__, argv[1], phyif);
			sendLcpTeminateReq(phyif, &Entry);
			sendPADT(phyif, &Entry);
		}
	}

	return 1;
}

#if defined(CONFIG_USER_RTK_SYSCONF) && defined(CONFIG_USER_PPPOMODEM)
/*
 *	Dial up dongle connection on [tty device].
 */
int do_dialup_modem(int argc, char *argv[])
{
	unsigned char entryNum=0, idx=0, pppidx=0;
	char pidfile[32]={0};
	MIB_WAN_3G_T Entry;
	int ret=0;
	char cmd[256]={0};
	FILE *lockfile=NULL;

	/* Due to mnet will receive multiple add event from kernel.
	 * To avoid multiple pppd, it create lock*/

	// dial all enable 3g wan setting
	entryNum = mib_chain_total(MIB_WAN_3G_TBL);
	for (idx=0; idx<entryNum; idx++)
	{
		if (!mib_chain_get(MIB_WAN_3G_TBL, idx, (void *)&Entry))
		{
			fprintf(stderr, "[%s] Get MIB_WAN_3G_TBL chain record error!\n", __FUNCTION__);
			continue;
		}

		if(!Entry.enable)
			continue;

		pppidx=MODEM_PPPIDX_FROM + idx;
		// kill old pppd
		disconnectPPP(pppidx);

		// init dongle config
		if(setup_ppp_modem_conf(&Entry, pppidx, argv[1]) == -1){
			fprintf(stderr, "[%s]setup_ppp_modem_conf error!(tty=%s, ppp%d)\n", __FUNCTION__, argv[1], pppidx);
			continue;
		}

		// launch ppp daemon to dial up
		snprintf(cmd, sizeof(cmd), "pppd unit %d call %s%d", pppidx, POM_ISP_NAME, pppidx);
		system(cmd);
	}

	return 1;
}

/*
 * dongle connection down.
 */
int do_modem_link_down(int argc, char *argv[])
{
	unsigned char entryNum=0, idx=0, pppidx=0;
	char pidfile[32]={0};
	MIB_WAN_3G_T Entry;
	int ret=0;
	char cmd[256]={0};
	FILE *lockfile=NULL;

	// dial all enable 3g wan setting
	entryNum = mib_chain_total(MIB_WAN_3G_TBL);
	for (idx=0; idx<entryNum; idx++)
	{
		if (!mib_chain_get(MIB_WAN_3G_TBL, idx, (void *)&Entry))
		{
			fprintf(stderr, "[%s] Get MIB_WAN_3G_TBL chain record error!\n", __FUNCTION__);
			continue;
		}

		if(!Entry.enable)
			continue;

		pppidx=MODEM_PPPIDX_FROM + idx;
		// kill old pppd
		disconnectPPP(pppidx);
	}

	return 1;
}
#endif /* defined(CONFIG_USER_RTK_SYSCONF) && defined(CONFIG_USER_PPPOMODEM) */
/*
 *	"[ppp unit] [error code]", "update ppp error code for [ppp unit]."
 */
const char PPPD_ERROR_LOG[] = "/tmp/ppp_error_log";
typedef struct ppp_error_mapping {
	int pppd_errorcode;
	int spppd_errorcode;
	int auto_diag_state;
}__PACK__ PPP_ERROR_MAPPING_T, *PPP_ERROR_MAPPING_Tp;

/*
 * pppd Exit status values.
 */
#define EXIT_OK			0
#define EXIT_FATAL_ERROR	1
#define EXIT_OPTION_ERROR	2
#define EXIT_NOT_ROOT		3
#define EXIT_NO_KERNEL_SUPPORT	4
#define EXIT_USER_REQUEST	5
#define EXIT_LOCK_FAILED	6
#define EXIT_OPEN_FAILED	7
#define EXIT_CONNECT_FAILED	8
#define EXIT_PTYCMD_FAILED	9
#define EXIT_NEGOTIATION_FAILED	10
#define EXIT_PEER_AUTH_FAILED	11
#define EXIT_IDLE_TIMEOUT	12
#define EXIT_CONNECT_TIME	13
#define EXIT_CALLBACK		14
#define EXIT_PEER_DEAD		15
#define EXIT_HANGUP		16
#define EXIT_LOOPBACK		17
#define EXIT_INIT_FAILED	18
#define EXIT_AUTH_TOPEER_FAILED	19
#define EXIT_TRAFFIC_LIMIT	20
#define EXIT_CNID_AUTH_FAILED	21
#define EXIT_ISP_DISCONNECT_IPv4 22
#define EXIT_ISP_DISCONNECT_IPv6 23

//spppd error code
enum ppp_last_connection_error {
	ERROR_NONE=0, ERROR_ISP_TIME_OUT=1, ERROR_COMMAND_ABORTED=2,
	ERROR_NOT_ENABLED_FOR_INTERNET=3, ERROR_BAD_PHONE_NUMBER=4,
	ERROR_USER_DISCONNECT=5, ERROR_ISP_DISCONNECT=6, ERROR_IDLE_DISCONNECT=7,
	ERROR_FORCED_DISCONNECT=8, ERROR_SERVER_OUT_OF_RESOURCES=9,
	ERROR_RESTRICTED_LOGON_HOURS=10, ERROR_ACCOUNT_DISABLED=11,
	ERROR_ACCOUNT_EXPIRED=12, ERROR_PASSWORD_EXPIRED=13,
	ERROR_AUTHENTICATION_FAILURE=14, ERROR_NO_DIALTONE=15, ERROR_NO_CARRIER=16,
	ERROR_NO_ANSWER=17, ERROR_LINE_BUSY=18, ERROR_UNSUPPORTED_BITSPERSECOND=19,
	ERROR_TOO_MANY_LINE_ERRORS=20, ERROR_IP_CONFIGURATION=21, ERROR_UNKNOWN=22
	,ERROR_ISP_DISCONNECT_IPv4=23
	,ERROR_ISP_DISCONNECT_IPv6=24
};

enum PPP_AUTODIAG_RESULT {
	DIAG_INPROCESS, 					// 0
	DIAG_TIMEOUT,						// 1
	DIAG_PARAMNEGOFAIL,					// 2
	DIAG_USERAUTHENTICATIONFAIL,		// 3
	DIAG_PARAMNEGOFAIL_IPV4,			// 4
	DIAG_PARAMNEGOFAIL_IPV6,			// 5
	DIAG_USERSTOP,						// 6
	DIAG_UNKNOWN,						// 7
	DIAG_SERVER_OUT_OF_RESOURCE_IPV6,	// 8
	DIAG_SUCCESS 						// 9
};

PPP_ERROR_MAPPING_T pppd_error_to_spppd_error_mapping[] = {
	{EXIT_OK, ERROR_NONE, DIAG_INPROCESS}, 
	{EXIT_FATAL_ERROR, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_OPTION_ERROR, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_NOT_ROOT, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_NO_KERNEL_SUPPORT, ERROR_UNKNOWN, DIAG_UNKNOWN},
	{EXIT_USER_REQUEST, ERROR_USER_DISCONNECT, DIAG_USERSTOP}, 
	{EXIT_LOCK_FAILED, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_OPEN_FAILED, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_CONNECT_FAILED, ERROR_ISP_DISCONNECT, DIAG_PARAMNEGOFAIL}, 
	{EXIT_PTYCMD_FAILED, ERROR_UNKNOWN, DIAG_UNKNOWN},
	{EXIT_NEGOTIATION_FAILED, ERROR_IP_CONFIGURATION, DIAG_PARAMNEGOFAIL}, 
	{EXIT_PEER_AUTH_FAILED, ERROR_AUTHENTICATION_FAILURE, DIAG_USERAUTHENTICATIONFAIL}, 
	{EXIT_IDLE_TIMEOUT, ERROR_IDLE_DISCONNECT, DIAG_TIMEOUT}, 
	{EXIT_CONNECT_TIME, ERROR_ISP_TIME_OUT, DIAG_TIMEOUT}, 
	{EXIT_CALLBACK, ERROR_UNKNOWN, DIAG_UNKNOWN},
	{EXIT_PEER_DEAD, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_HANGUP, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_LOOPBACK, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_INIT_FAILED, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_AUTH_TOPEER_FAILED, ERROR_AUTHENTICATION_FAILURE, DIAG_USERAUTHENTICATIONFAIL},
	{EXIT_TRAFFIC_LIMIT, ERROR_UNKNOWN, DIAG_UNKNOWN}, 
	{EXIT_CNID_AUTH_FAILED, ERROR_UNKNOWN, DIAG_UNKNOWN},
	{EXIT_ISP_DISCONNECT_IPv4, ERROR_ISP_DISCONNECT_IPv4, DIAG_PARAMNEGOFAIL_IPV4},
	{EXIT_ISP_DISCONNECT_IPv6, ERROR_ISP_DISCONNECT_IPv6, DIAG_PARAMNEGOFAIL_IPV6},
};

#if defined(CONFIG_SUPPORT_AUTO_DIAG)
static int get_errorcode_from_simu_error_file(char* fileName, char* msg)
{
	FILE *fp=NULL;
	int unit=0;
	int errorcode=0;
	unsigned char buf[300]={0};

	fp = fopen(fileName, "r");
	if(fp!=NULL)
	{
		while((fgets(buf, 300, fp))!=NULL)
		{
			if(sscanf(buf, "%d:%d:%s\n", &unit, &errorcode, msg)!= -1){
				//found error code
			}
		}
		fclose(fp);
	}

	return errorcode;
}

int do_update_simu_result_file(int argc, char *argv[])
{
	int entryIndex=0;
	MIB_CE_ATM_VC_T simuEntry;
	char simufileName[128]={0};
	char errorfileName[128]={0};
	char mssage[128]={0};
	char ifname_simu[IFNAMSIZ]={0};
	FILE *simufp=NULL;
	int ret = 0, errorcode = 0;

	printf("%s:%d ifname %s, session id %s, ipaddr %s, dns %s, gw %s\n", __FUNCTION__, __LINE__, argv[1], argv[2], argv[3], argv[4], argv[5]);
	
	if (argc != 6)
		return -1;

	printf("%s:%d ifname %s, session id %s, ipaddr %s, dns %s, gw %s\n", __FUNCTION__, __LINE__, argv[1], argv[2], argv[3], argv[4], argv[5]);
	
	ret = getSimuWanEntrybyIfname(argv[1], &simuEntry, &entryIndex);
	if(ret != -1){//found simu interface
		if(simuEntry.mbs==1){//manual
			ifGetName(PHY_INTF(simuEntry.ifIndex), ifname_simu, sizeof(ifname_simu));
			snprintf(simufileName, sizeof(simufileName), "/tmp/ppp_manual_diag.%s_0", ifname_simu);
			simufp = fopen(simufileName, "w");
			if(simufp!=NULL){
				fprintf(simufp, "unit %d\n", PPP_INDEX(simuEntry.ifIndex));
				snprintf(errorfileName, sizeof(errorfileName), "%s.%s", PPPD_ERROR_LOG, argv[1]);
				errorcode = get_errorcode_from_simu_error_file(errorfileName, mssage);
				if(errorcode == ERROR_ISP_DISCONNECT_IPv4 || errorcode == ERROR_ISP_DISCONNECT_IPv6){
					fprintf(simufp, "state %d\n", pppd_error_to_spppd_error_mapping[errorcode].auto_diag_state);
					fprintf(simufp, "errCode %d\n", pppd_error_to_spppd_error_mapping[errorcode].spppd_errorcode);
					fprintf(simufp, "authMSG ''\n");
				}
				else{
					fprintf(simufp, "state %d\n", DIAG_SUCCESS);
					fprintf(simufp, "errCode %d\n", ERROR_NONE);
					fprintf(simufp, "authMSG ''\n");
				}
				fprintf(simufp, "session %s\n", argv[2]);
				fprintf(simufp, "ipAddr %s\n", argv[3]);
				fprintf(simufp, "gw %s\n", argv[5]);
				fprintf(simufp, "dns %s\n", argv[4]);
				fclose(simufp);
			}
		}
		else if(simuEntry.mbs==2){//auto
			ifGetName(PHY_INTF(simuEntry.ifIndex), ifname_simu, sizeof(ifname_simu));
			snprintf(simufileName, sizeof(simufileName), "/tmp/ppp_auto_diag.%s_1", ifname_simu);
			simufp = fopen(simufileName, "w");
			if(simufp!=NULL){
				
				snprintf(errorfileName, sizeof(errorfileName), "%s.%s", PPPD_ERROR_LOG, argv[1]);
				errorcode = get_errorcode_from_simu_error_file(errorfileName, mssage);
				fprintf(simufp, "%d %d\n", PPP_INDEX(simuEntry.ifIndex), errorcode);
				fclose(simufp);
			}
		}
	}
#ifdef CONFIG_USER_PPPD
	disconnectPPP(7);
#endif
	return 1;
}

#ifdef CONFIG_IPV6
int do_update_simu_result_file_ipv6(int argc, char *argv[])
{
	int entryIndex=0;
	MIB_CE_ATM_VC_T simuEntry;
	char simufileName[128]={0};
	char errorfileName[128]={0};
	char ifname_simu[IFNAMSIZ]={0};
	FILE *simufp=NULL;
	int ret = 0, errorcode = 0;
	char mssage[128]={0};

	printf("%s:%d ifname %s, session id %s, ipv6GW %s\n", __FUNCTION__, __LINE__, argv[1], argv[2], argv[3]);
	
	if (argc != 4)
		return -1;

	printf("%s:%d ifname %s, session id %s, ipv6GW %s\n", __FUNCTION__, __LINE__, argv[1], argv[2], argv[3]);
	
	ret = getSimuWanEntrybyIfname(argv[1], &simuEntry, &entryIndex);
	if(ret != -1){//found simu interface
		if(simuEntry.mbs==1){//manual
			ifGetName(PHY_INTF(simuEntry.ifIndex), ifname_simu, sizeof(ifname_simu));
			snprintf(simufileName, sizeof(simufileName), "/tmp/ppp_manual_diag_ipv6.%s_0", ifname_simu);
			simufp = fopen(simufileName, "w");
			if(simufp!=NULL){
				fprintf(simufp, "unit %d\n", PPP_INDEX(simuEntry.ifIndex));
				snprintf(errorfileName, sizeof(errorfileName), "%s.%s", PPPD_ERROR_LOG, argv[1]);
				errorcode = get_errorcode_from_simu_error_file(errorfileName, mssage);
				if(errorcode == ERROR_ISP_DISCONNECT_IPv4 || errorcode == ERROR_ISP_DISCONNECT_IPv6){
					fprintf(simufp, "state %d\n", pppd_error_to_spppd_error_mapping[errorcode].auto_diag_state);
					fprintf(simufp, "errCode %d\n", pppd_error_to_spppd_error_mapping[errorcode].spppd_errorcode);
					fprintf(simufp, "authMSG ''\n");
				}
				else{
					fprintf(simufp, "state %d\n", DIAG_SUCCESS);
					fprintf(simufp, "errCode %d\n", ERROR_NONE);
					fprintf(simufp, "authMSG ''\n");
				}
				fprintf(simufp, "session %s\n", argv[2]);
				fprintf(simufp, "ipv6GW %s\n", argv[3]);
				fclose(simufp);
			}
		}
		else if(simuEntry.mbs==2){//auto
			//do nothing
		}
	}
#ifdef CONFIG_USER_PPPD
	disconnectPPP(7);
#endif
	return 1;
}
#endif //CONFIG_IPV6
#endif //CONFIG_SUPPORT_AUTO_DIAG

int do_update_ppp_error_code(int argc, char *argv[])
{
	FILE *fp=NULL;
	struct flock fl;
	int fd, unit = 0, errorcode = 0;
	char buff[512]={0};
	char fileName[128]={0};
	char ifname[IFNAMSIZ]={0};
	char message[128]={0};
	int ret = 0;
#if defined(CONFIG_SUPPORT_AUTO_DIAG)
	int entryIndex=0;
	MIB_CE_ATM_VC_T simuEntry;
	char simufileName[128]={0};
	char ifname_simu[IFNAMSIZ]={0};
	FILE *simufp=NULL;
#endif

	//printf("%s:%d errorcode %s, unit %s, message %s\n", __FUNCTION__, __LINE__, argv[2], argv[1], argv[3]);
	
	if (argc != 4)
		return -1;

	unit = atoi(argv[1]);
	errorcode = atoi(argv[2]);
	if(strncmp(argv[3], "NULL", 4) != 0){
		snprintf(message, sizeof(message), "%s", argv[3]);
	}
	//printf("%s:%d errorcode %d, unit %d\n", __FUNCTION__, __LINE__, errorcode, unit);
	if(unit==7 && access( "/tmp/ppp7Finish", F_OK ) == 0){
		printf("%s:%d errorcode %d, unit %d, ppp7Finish\n", __FUNCTION__, __LINE__, errorcode, unit);
		return -1;
	}
	
	//printf("%s:%d errorcode %d, unit %d, message %s\n", __FUNCTION__, __LINE__, errorcode, unit, message);
	snprintf(ifname, sizeof(ifname), "%s%d", ALIASNAME_PPP, unit);
#if defined(CONFIG_SUPPORT_AUTO_DIAG)
	ret = getSimuWanEntrybyIfname(ifname, &simuEntry, &entryIndex);
	if(ret != -1){//found simu interface
		if(simuEntry.mbs==1){//manual
			ifGetName(PHY_INTF(simuEntry.ifIndex), ifname_simu, sizeof(ifname_simu));
			snprintf(simufileName, sizeof(simufileName), "/tmp/ppp_manual_diag.%s_0", ifname_simu);
			simufp = fopen(simufileName, "w");
			if(simufp!=NULL){
				fprintf(simufp, "unit %d\n", unit);
				fprintf(simufp, "state %d\n", pppd_error_to_spppd_error_mapping[errorcode].auto_diag_state);
				fprintf(simufp, "errCode %d\n", pppd_error_to_spppd_error_mapping[errorcode].spppd_errorcode);
				fprintf(simufp, "authMSG '%s'\n", message);
				fclose(simufp);
			}
		}
		else if(simuEntry.mbs==2){//auto
			ifGetName(PHY_INTF(simuEntry.ifIndex), ifname_simu, sizeof(ifname_simu));
			snprintf(simufileName, sizeof(simufileName), "/tmp/ppp_auto_diag.%s_1", ifname_simu);
			simufp = fopen(simufileName, "w");
			if(simufp!=NULL){
				fprintf(simufp, "%d %d\n", unit, errorcode);
				fclose(simufp);
			}
		}
		
	}
#endif
	snprintf(fileName, sizeof(fileName), "%s.%s", PPPD_ERROR_LOG, ifname);
	//printf("%s:%d fileName %s\n", __FUNCTION__, __LINE__, fileName);
	fd = open(fileName, O_RDWR);
	if (fd != -1) 
	{	
		//lock file
		fl.l_type = F_WRLCK;
		fl.l_whence = SEEK_SET;
		fl.l_start = 0;
		fl.l_len = 0;
		fl.l_pid = getpid();
		if (fcntl(fd, F_SETLKW, &fl) == -1)
			printf("pppoe write lock failed\n");
	}
				
	fp=fopen(fileName, "w");
	if(fp != NULL){
#ifdef CONFIG_E8B
		//printf("%s:%d errorcode %d, unit %d, sppd error code %d, error message %s\n", __FUNCTION__, __LINE__, errorcode, unit, pppd_error_to_spppd_error_mapping[errorcode].spppd_errorcode, argv[3]);
		sprintf(buff, "%d:%d:%s\n", unit, pppd_error_to_spppd_error_mapping[errorcode].spppd_errorcode, message);
#else
		sprintf(buff, "%d:%d:%s\n", unit, errorcode, message);
#endif
		fputs(buff, fp);
		fclose(fp);
	}

	if (fd != -1) 
	{
		//unlock file
		fl.l_type = F_UNLCK;
		if (fcntl(fd, F_SETLK, &fl) == -1)
			printf("pppoe write unlock failed\n");
		close(fd);
	}

	return 1;
}

int do_reserved_ppp_last_error_file(int argc, char *argv[])
{
	char cmd[512]={0};
	char fileName[128]={0};
	char fileName_old[128]={0};
	char ifname[IFNAMSIZ]={0};
	int unit = 0;

	if (argc != 2)
		return -1;

	unit = atoi(argv[1]);
	snprintf(ifname, sizeof(ifname), "%s%d", ALIASNAME_PPP, unit);
	
	printf("%s:%d unit %d, ifname %s\n", __FUNCTION__, __LINE__, unit, ifname);
	
	snprintf(fileName, sizeof(fileName), "%s.%s", PPPD_ERROR_LOG, ifname);
	snprintf(fileName_old, sizeof(fileName_old), "%s_old.%s", PPPD_ERROR_LOG, ifname);
	snprintf(cmd, sizeof(cmd), "/sbin/cp %s %s", fileName, fileName_old);
	system(cmd);
	
	return 1;
}

#if defined(CONFIG_USER_PPTP_CLIENT) || defined(CONFIG_USER_XL2TPD)
/*
 *	dynamic update L2TP/PPTP default route rule for [vpn device].
 */
int do_update_vpn_def_rt(int argc, char *argv[])
{
	char intf[IFNAMSIZ]={0}, found=0, dgw=0;
	char vpn_server_name[MAX_DOMAIN_LENGTH]={0};	//server address
	unsigned int EntryNum=0, i=0;
	struct hostent *h=NULL;
	struct in_addr addr;

	if (!argv[1]){
		fprintf(stderr, "[%s] invilid parameters\n", __FUNCTION__);
		return -1;
	}

	if(strncmp(argv[1], ALIASNAME_PPP, strlen(ALIASNAME_PPP))){
		fprintf(stderr, "[%s] %s is not ppp interface\n", __FUNCTION__, argv[1]);
		return -1;
	}

#ifdef CONFIG_USER_XL2TPD
	MIB_L2TP_T l2tp_entry;
	EntryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<EntryNum; i++)
	{
		if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tp_entry) )
			continue;

		ifGetName(l2tp_entry.ifIndex, intf, sizeof(intf));
		if(strncmp(intf, argv[1], strlen(intf)+1))
			continue;

		if (l2tp_entry.dgw != 1) /*web dod must choose default gw flag*/
			continue;
		if(strlen(l2tp_entry.server) > 0)
		{
			found=1;
			dgw = l2tp_entry.dgw;
			strcpy(vpn_server_name, l2tp_entry.server);
			fprintf(stderr,"[%s] %s is over l2tp, and vpn_server_name = %s\n", __FUNCTION__, intf, vpn_server_name);
			goto update_rt;
		}
	}
#endif
#if defined(CONFIG_USER_PPTP_CLIENT) /* Now web still not support PPTP DOD mode. 20190924*/
	MIB_PPTP_T pptp_entry;
	EntryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<EntryNum; i++)
	{
		if ( !mib_chain_get(MIB_PPTP_TBL, i, (void *)&pptp_entry) )
			continue;

		ifGetName(pptp_entry.ifIndex, intf, sizeof(intf));
		if(strncmp(intf, argv[1], strlen(intf)+1))
			continue;

		if (pptp_entry.dgw != 1) /*web dod must choose default gw flag*/
			continue;
		if(strlen(pptp_entry.server) > 0)
		{
			found=1;
			dgw = pptp_entry.dgw;
			strcpy(vpn_server_name, pptp_entry.server);
			fprintf(stderr,"[%s] %s is over pptp, and vpn_server_name = %s\n", __FUNCTION__, intf, vpn_server_name);
			goto update_rt;
		}
	}
#endif

update_rt:
	if(found==1 && dgw==1){
		if (h = gethostbyname(vpn_server_name))
		{
			addr.s_addr = *(unsigned long *)(h->h_addr);
			rtk_add_ppp_vpn_hostroute(intf, &addr);
		}
	}else{
		fprintf(stderr, "[%s] unknown VPN entry\n", __FUNCTION__);
	}
	return 1;
}
#endif /* #if defined(CONFIG_USER_PPTP_CLIENT) || defined(CONFIG_USER_XL2TPD) */
#endif /* defined(CONFIG_USER_PPPD) */
#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
int do_restart_interface_group_dhcpd(int argc, char *argv[])
{
	int i = 0, total = 0, prefix_num=0, idx=0,pid=0;
	MIB_L2BRIDGE_GROUP_T entry = {0};
	MIB_L2BRIDGE_GROUP_Tp pEntry = &entry;
	unsigned int uLTime;
	char ipaddr[16]={0}, netmask[16]={0}, ipstart_str[16]={0}, ipend_str[16]={0};
	FILE *fp=NULL;
	struct in_addr inIp={0}, netwrokIp={0}, inMask={0}, inGroupIP={0}, inGroupIP2={0}, ipStart={0}, ipEnd={0};
	char br_str[255]={0}, tmp_str[32], cmd_buf[255];

	mib_get_s(MIB_ADSL_LAN_DHCP_LEASE, (void *)&uLTime, sizeof(uLTime));
	mib_get_s(MIB_ADSL_LAN_IP,  (void *)&inIp, sizeof(inIp));
	mib_get_s(MIB_ADSL_LAN_SUBNET,  (void *)&inMask, sizeof(inMask));
	mib_get_s(MIB_DHCP_POOL_START, (void *)&ipStart, sizeof(ipStart));
	mib_get_s(MIB_DHCP_POOL_END, (void *)&ipEnd, sizeof(ipEnd));

	if ((fp = fopen(DHCPD_IPV4_INTERFACE_GROUP_CONF, "w")) == NULL)
	{
		fprintf(stderr,"Open file %s failed !\n", DHCPD_IPV4_INTERFACE_GROUP_CONF);
		return -1;
	}
	fprintf(fp,"default-lease-time %u;\n", uLTime);
	fprintf(fp,"max-lease-time %u;\n", 2*uLTime);

	netwrokIp.s_addr = inIp.s_addr&inMask.s_addr;
	snprintf(ipaddr, 24, "%s", inet_ntoa(netwrokIp));
	prefix_num = mask2prefix(inMask);
	snprintf(netmask, 24, "%s", inet_ntoa(inMask));

	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++)
	{
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)pEntry))
			continue;
		if ( pEntry->groupnum == 0)
		{
			continue;
		}
		else
		{
			if (pEntry->groupnum !=0)
			{
				//writing dhcpd.conf for brX
				idx=pEntry->groupnum;
				inGroupIP.s_addr = netwrokIp.s_addr + htonl( idx<<(32-prefix_num));
				snprintf(ipaddr, 24, "%s", inet_ntoa(inGroupIP));
				fprintf(fp,"subnet %s netmask %s {\n", ipaddr, netmask);
				inGroupIP.s_addr = ipStart.s_addr +htonl(idx<<(32-prefix_num));
				snprintf(ipstart_str, 24, "%s", inet_ntoa(inGroupIP));
				inGroupIP2.s_addr = ipEnd.s_addr + htonl(idx<<(32-prefix_num));
				snprintf(ipend_str, 24, "%s", inet_ntoa(inGroupIP2));
				fprintf(fp,"\trange %s %s;\n", ipstart_str, ipend_str);
				inGroupIP.s_addr = inIp.s_addr + htonl(idx<<(32-prefix_num));
				snprintf(ipaddr, 24, "%s", inet_ntoa(inGroupIP));
				fprintf(fp,"\toption routers %s;\n", ipaddr);
				fprintf(fp,"\toption domain-name-servers %s;\n", ipaddr);
				fprintf(fp,"}\n");

				//init the brX ipv4 address
				sprintf(tmp_str, "br%u", pEntry->groupnum);
				va_cmd(IFCONFIG, 4, 1, tmp_str, ipaddr, "netmask" , netmask);
				usleep(100);
				//record the brx to init dhcp server
				sprintf(tmp_str, " br%u", pEntry->groupnum);
				strcat(br_str, tmp_str);
			}
		}
	}
	fclose(fp);
	
	/* restart dhcpd server */
	kill_by_pidfile((const char*)DHCPD_IPV4_INTERFACE_GROUP_PID, SIGKILL);
	va_cmd("/bin/touch", 1, 1, DHCPD_IPV4_INTERFACE_GROUP_LEASES);
	snprintf(cmd_buf, sizeof(cmd_buf),  "%s -4 -cf %s -lf %s -pf %s %s", (char*)DHCPDV6, (char*)DHCPD_IPV4_INTERFACE_GROUP_CONF,
		(char*)DHCPD_IPV4_INTERFACE_GROUP_LEASES, (char*)DHCPD_IPV4_INTERFACE_GROUP_PID, br_str);
	DBG(LOG_DEBUG,"[%s:%d] restart DHCPD on interface group :cmd_buf =%s\n", cmd_buf);
	va_cmd("/bin/sh", 2, 1, "-c", cmd_buf);
	return 1;
}
#endif

#ifdef EMBED

struct pidStruc {
	PID_SHIFT_T shift;
	char *pidFile;
};

struct pidStruc killProcessFile[]=
{
#if defined(CONFIG_USER_OPENJDK8) && (defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC))
	{PID_JAVA, "java.pid"},
#endif
	{PID_DNSMASQ, "dnsmasq.pid"},
	{PID_SNMPD, "snmpd.pid"},
	{PID_WEB, "boa.pid"},
	{PID_CLI, "cli.pid"},
	{PID_DHCPD, "udhcpd.pid"},
	{PID_DHCPRELAY, "dhcrelay.pid"},
	{PID_TELNETD, "telnetd.pid"},
	{PID_FTPD, "ftpd.pid"},
	{PID_TFTPD, "tftpd.pid"},
	{PID_SSHD, "dropbear.pid"},
	{PID_SYSLOGD, "syslogd.pid"},
	{PID_KLOGD, "klogd.pid"},
	{PID_IGMPPROXY, "igmp_pid"},
	{PID_RIPD, "routed.pid"},
	{PID_WATCHDOGD, "wdg.pid"},
	{PID_SNTPD, "vsntp.pid"},
	{PID_MPOAD, "mpoad.pid"},
	{PID_SPPPD, "spppd.pid"},
	{PID_UPNPD, "linuxigd.pid"},
	{PID_UPDATEDD, "updatedd.pid"},
	{PID_CWMP, "cwmp.pid"}, /*tr069/cwmpClient pid,jiunming*/
	{PID_WSCD, "wscd-wlan0.pid"},
	{PID_MINIUPNPD, "mini_upnpd.pid"},
	{PID_SMBD, "smbd.pid"},
	{PID_NMBD, "nmbd.pid"},
#ifdef VOIP_SUPPORT
	{PID_VOIPGWDT, "voip_gwdt.pid"},
	{PID_SOLAR, "solar.pid"},
#endif
#ifdef CONFIG_USER_LOWMEM_UPGRADE
	{PID_ANDLINK, NULL},
	{PID_SECROUTER, NULL},
	{PID_MISC, NULL},
#endif
	{-1, 0}
};

#define CONF_PIDFILE_PATH  "/var/run"
#define SIGKILL		 9
#define SIGTERM		15
int do_killproc(int argc, char *argv[]){
	int  spid, index;
	FILE *spidfile;
	unsigned int thisPid;
	unsigned int pidMask=0;

	if (!argv[1]){
		fprintf(stderr, "[%s] invilid parameters\n", __FUNCTION__);
		return -1;
	}

	pidMask=(unsigned int)strtoul(argv[1], 0L, 10);

	if (chdir (CONF_PIDFILE_PATH) < 0){
		return -1;
	}

#if defined(CONFIG_00R0) && defined(CONFIG_USER_RTK_VOIP) 
//send unregister to sip server 
	system("/bin/echo j > /var/run/solar_control.fifo");
	sleep(2);
#endif


#ifdef CONFIG_USER_WATCHDOG_WDG
	// Mason Yu
	va_cmd_no_echo("/bin/wdg", 1, 1, "off");
#endif
#ifdef CONFIG_USER_MONITORD
	system("/bin/killall -SIGSTOP monitord");
#endif
	system("/bin/touch /tmp/killprocess");

	for( index=0; killProcessFile[index].pidFile; index++ )
	{
		// check for process mask
		thisPid = 1 << killProcessFile[index].shift;
		if (!(thisPid & pidMask))
			continue;

		if ( killProcessFile[index].pidFile ) {
			if ((spidfile = fopen( killProcessFile[index].pidFile, "r"))) {
				// Mason Yu
				if(fscanf(spidfile, "%d\n", &spid) != 1)
					printf("fscanf failed: %s %d\n", __func__, __LINE__);
				fclose(spidfile);
				unlink(killProcessFile[index].pidFile);
				printf("kill=%s spid=%d\n", killProcessFile[index].pidFile, spid);
				//fprintf(myfp, "cfg_killprocess: kill=%s spid=%d\n", killProcessFile[index].pidFile, spid);
				//fflush(myfp);
				kill( spid, SIGTERM);
			}
		}
#ifdef CONFIG_USER_LOWMEM_UPGRADE
		else{
			switch(killProcessFile[index].shift)
			{
			case PID_ANDLINK:
#ifdef CONFIG_USER_DM
				stop_dm();
#endif
#ifdef CONFIG_USER_ANDLINK_PLUGIN
#if defined(CONFIG_USER_AHSAPD)
				stop_ahsnet();
				stop_ahsapd();
#else
				stop_andlink_plugin();
#endif
#endif
				break;

			case PID_SECROUTER:
#ifdef CONFIG_USER_DM
				stop_dm();
#endif
#ifdef CONFIG_USER_GREEN_PLUGIN
				stop_secRouter_plugin();
				system("rm -rf /tmp/netmonitor /tmp/netmonitor.tar.gz /tmp/vasdocker");
#endif
				break;

			case PID_MISC:
				printf("kill misc processes\n");
#ifdef CONFIG_CMCC
				system("killall dns_msgserver");
#endif
				system("killall systemd");
				system("killall timelycheck");
				system("killall autoSimu");
				system("killall lanNetInfo");
				system("killall p0f");
				system("killall rsniffer");
				system("killall crond");
				system("killall loopback");
				system("killall ramonitor");
				break;

			default:
				printf("killProcessFile index %d has not pidFile!\n", index);
				break;
			}
		}
#endif
	}

#ifdef CONFIG_USER_LOWMEM_UPGRADE
	system("echo 3 > /proc/sys/vm/drop_caches");
	printf("[%s:%d] after kill processes, meminfo:\n", __FUNCTION__, __LINE__);
	system("cat /proc/meminfo | grep Mem");
#endif

	return 1;
}

const char tmpxml[] = "/tmp/tmpdecryxor.xml";
int do_file2xml(int argc, char *argv[]){
	FILE	*fpin=NULL;
	char LINE[256], str[64], str2[64];
#ifdef XOR_ENCRYPT
	char tempFile[32];
#endif

	if (!argv[1] || !argv[2]){
		fprintf(stderr, "[%s] invilid parameters\n", __FUNCTION__);
		return -1;
	}

#ifdef XOR_ENCRYPT
	rename(argv[1], tmpxml);
	xor_encrypt((char *)tmpxml, tempFile);
	rename(tempFile, argv[2]);
	unlink(tmpxml);
#else
	if (strcmp(argv[1], argv[2]))
	{
		if(rename(argv[1], argv[2]) != 0)
			printf("Unable to rename the file: %s %d\n", __func__, __LINE__);
	}
#endif

	if ((fpin = fopen (argv[2], "rb")) == NULL)
		return -1;

	fseek(fpin, 0, SEEK_SET);
	fgets(LINE, sizeof(LINE), fpin);
	fclose(fpin);
	if (strncmp(LINE, CONFIG_HEADER, strlen(CONFIG_HEADER)) &&
		strncmp(LINE, CONFIG_HEADER_HS, strlen(CONFIG_HEADER_HS))) {
		// header error, not xml config file
		unlink(argv[2]);
		return -1;
	}

	return 1;
}

int do_xml2file(int argc, char *argv[]){
#ifdef XOR_ENCRYPT
	char tempFile[32];
#endif

	if (!argv[1] || !argv[2]){
		fprintf(stderr, "[%s] invilid parameters\n", __FUNCTION__);
		return -1;
	}

#ifdef XOR_ENCRYPT
	rename(argv[1], tmpxml);
	xor_encrypt((char *)tmpxml, tempFile);
	rename(tempFile, argv[2]);
	unlink(tmpxml);
#else
	if (strcmp(argv[1], argv[2]))
	{
		if(rename(argv[1], argv[2]) != 0)
			printf("Unable to rename the file: %s %d\n", __func__, __LINE__);
	}
#endif

	return 1;
}

#endif

systemd_usock_cmd_table_t systemd_usock_cmd_table[] =
{
#if defined(CONFIG_USER_RTK_RAMONITOR) && defined(CONFIG_USER_RTK_IPV6_WAN_AUTO_DETECT)
	{ "do_ipv6_auto_detect", do_ipv6_auto_detect, "[wan_inf]", "Receive wan [inf] from ramonitord to restart IPv6 WAN with Auto Detect Mode." },
#endif
#ifdef CONFIG_USER_DHCP_ISC
	{ "do_ipv6_iapd", do_ipv6_iapd, "[ip6_prefix] [wan_inf]", "Receive DHCPV6 REPLY message with Prefix Delegation." },
	{ "do_rm_ipv6_iapd", do_rm_ipv6_iapd, "[ip6_prefix] [wan_inf]", "Receive DHCPV6 REPLY message to del old LAN global IP." },
#if 0
#ifdef CONFIG_USER_WIDE_DHCPV6
	{ "do_restart_multi_wide_dhcp6s", do_restart_multi_wide_dhcp6s, NULL, "Restart multiple Wide-DHCPv6 server." },
#endif
#endif
#ifdef CONFIG_USER_DHCPV6_ISC_DHCP411
	{ "do_ipv6_iapd_by_leasefile", do_ipv6_iapd_by_leasefile, "[lease file]", "Receive DHCPV6 REPLY message with Lease file for ISC-DHCPv6 4.1.1" },
	{ "do_rm_ipv6_iapd_by_leasefile", do_rm_ipv6_iapd_by_leasefile, "[lease file]", "Receive DHCPV6 REPLY message to del old LAN global IP with Lease file for ISC-DHCPv6 4.1.1" },
#endif
#endif /* end of CONFIG_USER_DHCP_ISC */
#ifdef CONFIG_USER_RADVD
	{ "do_ipv6_radvd", do_ipv6_radvd, NULL, "Kill and start radvd" },
#endif
#ifdef CONFIG_IPV6
	{ "do_LanV6Server", do_LanV6Server, NULL, "setup Lan IPv6 Service" },
#endif
#ifdef DUAL_STACK_LITE
	{ "do_ipv6_aftr", do_ipv6_aftr, "[wan_inf] [aftr_info]", "Prepare to do IPv6 DS-Lite" },
#endif
#ifdef CONFIG_USER_DDNS
	{ "do_ddns_ctrl", do_ddns_ctrl, "[wan_inf|all] [ipversion(1: ipv4, 2:ipv6, 3:ipv4v6)] [op(0: restart, 1: start, 2: stop)]", "Control DDNS Service" },
#endif
	{ "do_restart_dnsrelay", do_restart_dnsrelay, "[wan_inf|all] [op(0; restart and no delay, 1; restart and delay, 2; reload and no delay(SIGHUP))]", "Restart DNS relay" },
#ifdef CONFIG_NET_IPGRE
	{ "do_set_gre", do_set_gre, "[mode] [idx]", "Setup GRE tunnel" },
#endif
#ifdef CONFIG_USER_MAP_E
	{ "do_mape_static_mode", do_mape_static_mode, "[ifname]", "Setup IPv6 MAP-E STATIC" },
	{ "do_mape_dhcp_mode", do_mape_dhcp_mode, "[ifname]", "Setup IPv6 MAP-E DHCP" },
#endif
#ifdef CONFIG_USER_MAP_T
	{ "do_mapt_static_mode", do_mapt_static_mode, "[ifname]", "Setup IPv6 MAP-T STATIC" },
	{ "do_mapt_dhcp_mode", do_mapt_dhcp_mode, "[ifname]", "Setup IPv6 MAP-T DHCP" },
#endif
	{ "do_update_user_account", do_update_user_account, NULL, "Update System user account /etc/passwd" },
	{ "do_write_boa_passwd_file", do_write_boa_passwd_file, NULL, "Update Boa user account password" },
	{ "do_cs_mib_update_delay", do_cs_mib_update_delay, NULL, "delay mib update commit" },
#ifdef CONFIG_USER_SAMBA
	{ "do_restart_samba", do_restart_samba, NULL, "Restart Samba Server" },
#endif
#if defined(CONFIG_APACHE_FELIX_FRAMEWORK)
	{ "do_restart_osgi_permission", do_restart_osgi_permission, NULL, "Restart osgi permission" },
#endif
#ifdef WLAN_HAPD
#ifdef WLAN_WPS_HAPD
	{ "do_wlan_hostapd_wps_new_settings", do_wlan_hostapd_wps_new_settings, "[wlan_inf]", "Save configuration from hostapd wps" },
	{ "do_wlan_hostapd_wps_success", do_wlan_hostapd_wps_success, "[wlan_inf]", "do something when wps sucess"},
#endif
	{ "do_wlan_channel_change_event", do_wlan_channel_change_event, "[wlan_inf]", "do something when channel is changed" },
	{ "do_wlan_ap_sta_connect_event", do_wlan_ap_sta_connect_event, "[wlan_inf][sta_mac]", "do something when ap sta is connected" },
	{ "do_wlan_ap_sta_disconnect_event", do_wlan_ap_sta_disconnect_event, "[wlan_inf][sta_mac]", "do something when ap sta is disconnected" },
	{ "do_wlan_ap_sta_psk_mismatch_event", do_wlan_ap_sta_psk_mismatch_event, "[wlan_inf][sta_mac]", "do something when ap sta psk is mismatch" },
#endif
#ifdef WLAN_WPAS
#ifdef WLAN_WPS_WPAS
	{ "do_wlan_wpas_wps_success", do_wlan_wpas_wps_success, "[wlan_inf]", "Save configuration from wpa_supplicant wps" },
	{ "do_wlan_store_wpas_wps_status", do_wlan_wpas_wps_success, "[wlan_inf][event string]", "Save wps status from wpa_supplicant" },
#endif
	{ "do_wlan_sta_connect_event", do_wlan_sta_connect_event, "[wlan_inf]", "do something when wpa is connected"},
#endif
#if defined(CONFIG_RTL_MULTI_PHY_ETH_WAN)
	{ "do_web_change_process", do_web_change_process, NULL, "When web change, need re-process dynamic load balance" },
#endif
#if defined(CONFIG_USER_PPPD)
	{ "do_update_ppp_session_id", do_update_ppp_session_id, "[update|del] [ppp dev]", "update or delete ppp session id for [ppp dev]." },
	{ "do_disconn_old_ppp_session", do_disconn_old_ppp_session, "[tty device]", "disconnection old ppp session for [ppp device]." },
#if defined(CONFIG_USER_RTK_SYSCONF) && defined(CONFIG_USER_PPPOMODEM)
	{ "do_dialup_modem", do_dialup_modem, "[tty device]", "Dial up dongle connection on [tty device]." },
	{ "do_modem_link_down", do_modem_link_down, NULL, "Modem connection down." },
#endif
#if defined(CONFIG_SUPPORT_AUTO_DIAG)
	{ "do_update_simu_result_file", do_update_simu_result_file, "[ifname] [session id] [ipaddr] [dns] [gateway]", "update simu ppp result file for [ifname]." },
#ifdef CONFIG_IPV6
	{ "do_update_simu_result_file_ipv6", do_update_simu_result_file_ipv6, "[ifname] [session id] [gateway] ", "update simu pppv6 result file for [ifname]." },
#endif
#endif
	{ "do_update_ppp_error_code", do_update_ppp_error_code, "[ppp unit] [error code] [error message]", "update ppp error code for [ppp unit]." },
	{ "do_reserved_ppp_last_error_file", do_reserved_ppp_last_error_file, "[ppp unit]", "reserved ppp error file for [ppp unit]." },
#if defined(CONFIG_USER_PPTP_CLIENT) || defined(CONFIG_USER_XL2TPD)
	{ "do_update_vpn_def_rt", do_update_vpn_def_rt, "[vpn device]", "dynamic update L2TP/PPTP default route rule for [vpn device]." },
#endif
#if defined(CONFIG_IPV6) &&(defined(CONFIG_USER_RADVD)||defined(CONFIG_USER_DHCP_ISC))
	{ "do_rm_ipv6_config", do_rm_ipv6_config, "[wan_inf]", "Remove related ipv6 config when wan link down." },
#endif
#endif
#if (defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_) ) && defined(_SUPPORT_L2BRIDGING_DHCP_SERVER_)
	{ "do_restart_interface_group_dhcpd", do_restart_interface_group_dhcpd, NULL, "Restart DHCPD on interface group." },
#endif
#ifdef EMBED
	{ "do_killproc", do_killproc, "[mask]", "kill process." },
	{ "do_file2xml", do_file2xml, "[fname] [xname]", "Translate file (fname) to xml (xname)." },
	{ "do_xml2file", do_xml2file, "[xname] [fname]", "Translate xml (xname) to file (fname)." },
#endif
#if defined(CONFIG_USER_IP_QOS)
	{ "do_ipqos_restart", do_ipqos_restart, NULL, "Restart IPQOS" },
#endif
	{ NULL, NULL, NULL, NULL },
};

int systemd_usock_cmd_table_size = (sizeof(systemd_usock_cmd_table)/sizeof(systemd_usock_cmd_table_t));

#if defined(CONFIG_EPON_FEATURE)
int do_service_sla_notify(int argc, char *argv[])
{
	unsigned int serviceSLAEnabled = 0;

	if (argc != 2)
		return -1;

	serviceSLAEnabled = atoi(argv[1]);
	if (!serviceSLAEnabled) {
#if defined(CONFIG_USER_IP_QOS)
		take_qos_effect();
#endif
	}
	
	return 1;
}

eponoamd_usock_cmd_table_t eponoamd_usock_cmd_table[] =
{
	{ "serviceSLA", do_service_sla_notify, NULL, "Handle service SLA enabled/disabled event from eponoamd." },
	{ NULL, NULL, NULL, NULL },
};

int eponoamd_usock_cmd_table_size = (sizeof(eponoamd_usock_cmd_table)/sizeof(eponoamd_usock_cmd_table_t));
#endif

#ifdef CONFIG_USER_IP_QOS
int do_ipqos_restart(int argc, char *argv[])
{
	if (argc < 1)
		return -1;
	DBG(LOG_DEBUG, "Restart IPQOS!\n");

	take_qos_effect();
	return 1;
}
#endif


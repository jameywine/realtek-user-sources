/*
 *      Web server handler routines for IP QoS
 *
 */

/*-- System inlcude files --*/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/wait.h>
#include <memory.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>

#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <net/route.h>
#include <sys/ioctl.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include <time.h>
#include <sys/sysinfo.h>


#include "../webs.h"
#include "webform.h"
#include "mib.h"
#include "utility.h"
#include "subr_net.h"
#include "multilang.h"

#ifdef EMBED
#include <linux/config.h>
#else
#include "../../../../include/linux/autoconf.h"
#endif

#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
#if 0
void startPPtP(MIB_PPTP_T *pentry)
{
	char *argv[20];
	int i=0;

	argv[i++] = "/bin/pptp";
	argv[i++] = pentry->server;
	argv[i++] = "-detach";
	switch (pentry->authtype)
	{
	case 1://pap
		argv[i++] = "+pap";
		break;
	case 2://chap
		argv[i++] = "+chap";
		break;
	case 3://chapmsv2
		argv[i++] = "+chapms-v2";
		break;
	default:
		break;
	}
	argv[i++] = "noaccomp";
	argv[i++] = "novj";
	argv[i++] = "novjccomp";
	argv[i++] = "default-asyncmap";
	argv[i++] = "noauth";
	argv[i++] = "user";
	argv[i++] = pentry->username;
	argv[i++] = "password";
	argv[i++] = pentry->password;
	if (pentry->dgw)
		argv[i++] = "defaultroute";
	argv[i++] = NULL;

	do_nice_cmd("/bin/pptp", argv, 0);
}
#endif

void formPPtP(request * wp, char *path, char *query)
{
#ifdef CONFIG_USER_PPTPD_PPTPD
	char *submitUrl, *strAddPptpClient, *strDelPptpClient, *strVal;
	char *strAddPptpAccount, *strDelPptpAccount, *strSavePptpAccount;
	char *strSetPptpServer;
#else
	char *submitUrl, *strAddPPtP, *strDelPPtP, *strVal;
#endif
	char tmpBuf[100];
	int intVal;
	int pptpEntryNum, pptpRouteEntryNum, i, j;
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
	int l2tpEntryNum;
	MIB_L2TP_T l2tpEntry;
#endif
	MIB_CE_ATM_VC_T vcEntry;
	int wanNum;
	MIB_PPTP_T entry, tmpEntry;
	MIB_CE_PPTP_ROUTE_T routeEntry;
#ifdef CONFIG_USER_PPTPD_PPTPD
	MIB_VPN_ACCOUNT_T account, tmpAccount;
	int accountNum;
#endif
	int deleted = 0;
	int enable;
	int pid;
	unsigned int map=0;//maximum rule num is MAX_PPTP_NUM

	strVal = boaGetVar(wp, "lst", "");

	// enable/disable PPtP
	if (strVal[0]) {
		strVal = boaGetVar(wp, "pptpen", "");

		if ( strVal[0] == '1' ) {//enable
			enable = 1;
		}
		else//disable
			enable = 0;

		mib_set(MIB_PPTP_ENABLE, (void *)&enable);

		pptp_take_effect();
#ifdef CONFIG_USER_PPTPD_PPTPD
		pptpd_take_effect();
#endif

		goto setOK_pptp;
	}


#ifdef CONFIG_USER_PPTPD_PPTPD
	strAddPptpClient = boaGetVar(wp, "addClient", "");
	strDelPptpClient = boaGetVar(wp, "delSelClient", "");
	strAddPptpAccount = boaGetVar(wp, "addAccount", "");
	strDelPptpAccount = boaGetVar(wp, "delSelAccount", "");
	strSavePptpAccount = boaGetVar(wp, "saveAccount", "");
	strSetPptpServer = boaGetVar(wp, "addServer", "");
#else
	strAddPPtP = boaGetVar(wp, "addPPtP", "");
	strDelPPtP = boaGetVar(wp, "delSel", "");
#endif

	memset(&entry, 0, sizeof(entry));
	pptpEntryNum = mib_chain_total(MIB_PPTP_TBL); /* get chain record size */
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
	l2tpEntryNum = mib_chain_total(MIB_L2TP_TBL);
#endif
	wanNum = mib_chain_total(MIB_ATM_VC_TBL);
#ifdef CONFIG_USER_PPTPD_PPTPD
	accountNum = mib_chain_total(MIB_VPN_ACCOUNT_TBL);
#endif


#ifdef CONFIG_USER_PPTPD_PPTPD
	/* Add new pptp client entry */
	if (strAddPptpClient[0]) {
		printf("add pptp client entry.\n");

		strVal = boaGetVar(wp, "c_name", "");
		strcpy(entry.name, strVal);

		strVal = boaGetVar(wp, "c_addr", "");
		strcpy(entry.server, strVal);

		for (i=0; i<pptpEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry) )
				continue;

			if ( !strcmp(tmpEntry.server, entry.server) || !strcmp(tmpEntry.name, entry.name))
			{
				strcpy(tmpBuf, multilang(LANG_PPTP_VPN_INTERFACE_HAS_ALREADY_EXIST));
				goto setErr_pptp;
			}

			map |= (1<< tmpEntry.idx);
		}
// Mason Yu. Add VPN ifIndex
#if 0
#ifdef CONFIG_USER_L2TPD_L2TPD
		for (i=0; i<l2tpEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry) )
				continue;
			map |= (1<<l2tpEntry.idx);
		}
#endif//endof CONFIG_USER_L2TPD_L2TPD
#endif
		strVal = boaGetVar(wp, "c_username", "");
		strcpy(entry.username, strVal);

		strVal = boaGetVar(wp, "c_password", "");
		strcpy(entry.password, strVal);

		strVal = boaGetVar(wp, "c_auth", "");
		entry.authtype = strVal[0] - '0';

		if (entry.authtype == 3) {
	        strVal = boaGetVar(wp, "c_enctype", "");
			entry.enctype = strVal[0] - '0';
		}

		strVal = boaGetVar(wp, "defaultgw", "");
		if (strVal[0]) {
			entry.dgw = 1;
			for (i=0; i<pptpEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry) )
					continue;

				if (tmpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_PPTP_VPN));
					goto setErr_pptp;
				}
			}
			//check if conflicts with wan interface setting
			for (i=0; i<wanNum; i++)
			{
				if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry))
					continue;
				if (vcEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_pptp;
				}
			}
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
			for (i=0; i<l2tpEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry) )
					continue;
				if (l2tpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_L2TP_VPN));
					goto setErr_pptp;
				}
			}
#endif//end of CONFIG_USER_L2TPD_L2TPD
#ifdef CONFIG_NET_IPIP
			{
				MIB_IPIP_T ipEntry;
				int ipEntryNum;
				ipEntryNum = mib_chain_total(MIB_IPIP_TBL);
				for (i=0; i<ipEntryNum; i++) {
					if (!mib_chain_get(MIB_IPIP_TBL, i, (void *)&ipEntry))
						continue;
					if (ipEntry.dgw)
					{
						strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_IPIP_VPN));
						goto setErr_pptp;
					}
				}
			}
#endif//end of CONFIG_NET_IPIP
		}
#ifdef CONFIG_IPV6_VPN
		strVal = boaGetVar(wp, "IpProtocolType", "");
		if (strVal[0]) {
			entry.IpProtocol = strVal[0] - '0';
		}
#endif

		for (i=0; i<MAX_PPTP_NUM; i++) {
			if (!(map & (1<<i))) {
				entry.idx = i;
				break;
			}
		}
		// Mason Yu. Add VPN ifIndex
		// unit declarations for ppp  on if_sppp.h
		// (1) 0 ~ 7: pppoe/pppoa, (2) 8: 3G, (3) 9 ~ 10: PPTP, (4) 11 ~12: L2TP
		entry.ifIndex = TO_IFINDEX(MEDIA_PPTP, (entry.idx+PPTP_VPN_STRAT), PPTP_INDEX(entry.idx));
		//printf("***** PPTP: entry.ifIndex=0x%x\n", entry.ifIndex);

		sprintf(entry.tunnelName, "PPTP-VPN%d", entry.idx+1);
		/*dbus will give us a userID, we record it into our PPTP table.*/
		sprintf(entry.userID, "%d", entry.idx+1);
		AUG_PRT("%s-%d userID=%s tunnelName=%s\n",__func__,__LINE__,entry.userID,entry.tunnelName);

		intVal = mib_chain_add(MIB_PPTP_TBL, (void *)&entry);
		if (intVal == 0) {
			strcpy(tmpBuf, Tadd_chain_error);
			goto setErr_pptp;
		}
		else if (intVal == -1) {
			strcpy(tmpBuf, strTableFull);
			goto setErr_pptp;
		}
		pptpEntryNum = mib_chain_total(MIB_PPTP_TBL);
		//startPPtP(&entry);
		entry.vpn_enable = 1;
		applyPPtP(&entry, 1, pptpEntryNum-1);
		mib_chain_update(MIB_PPTP_TBL, (void *)&entry, pptpEntryNum-1);

		rtk_wan_vpn_set_attach_rules(VPN_TYPE_PPTP, entry.tunnelName, VPN_AC_ALL);

		goto setOK_pptp;
	}
#else
	/* Add new pptp entry */
	if (strAddPPtP[0]) {

		strVal = boaGetVar(wp, "server", "");
		if(strContainXSSChar(strVal)){
	        strcpy(tmpBuf, "Invalid PPTP server!");
	        goto setErr_pptp;
      	}
		//strcpy(entry.server, strVal);
		entry.server[sizeof(entry.server)-1]='\0';
		strncpy(entry.server, strVal, sizeof(entry.server)-1);

		for (i=0; i<pptpEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry) )
				continue;

			if ( !strcmp(tmpEntry.server, entry.server))
			{
				strcpy(tmpBuf, multilang(LANG_PPTP_VPN_INTERFACE_HAS_ALREADY_EXIST));
				goto setErr_pptp;
			}

			map |= (1<< tmpEntry.idx);
		}
// Mason Yu. Add VPN ifIndex
#if 0
#ifdef CONFIG_USER_L2TPD_L2TPD
		for (i=0; i<l2tpEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry) )
				continue;
			map |= (1<<l2tpEntry.idx);
		}
#endif//endof CONFIG_USER_L2TPD_L2TPD
#endif
		strVal = boaGetVar(wp, "username", "");
		//strcpy(entry.username, strVal);
		entry.username[sizeof(entry.username)-1]='\0';
		strncpy(entry.username, strVal, sizeof(entry.username)-1);

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
		strVal = boaGetVar(wp, "password", "");
#else
		strVal = boaGetVar(wp, "pValue", "");
#endif
		//strcpy(entry.password, strVal);
		entry.password[sizeof(entry.password)-1]='\0';
		strncpy(entry.password, strVal, sizeof(entry.password)-1);

		strVal = boaGetVar(wp, "auth", "");
		entry.authtype = strVal[0] - '0';

		if (entry.authtype == 3) {
	        strVal = boaGetVar(wp, "enctype", "");
			entry.enctype = strVal[0] - '0';
		}

		strVal = boaGetVar(wp, "defaultgw", "");
		if (strVal[0]) {
			entry.dgw = 1;
			for (i=0; i<pptpEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry) )
					continue;

				if (tmpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_pptp;
				}
			}
#if 0
			//check if conflicts with wan interface setting
			for (i=0; i<wanNum; i++)
			{
				if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry))
					continue;
				if (vcEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_pptp;
				}
			}
#endif
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
			for (i=0; i<l2tpEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry) )
					continue;
				if (l2tpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_L2TP_VPN));
					goto setErr_pptp;
				}
			}
#endif//end of CONFIG_USER_L2TPD_L2TPD
#ifdef CONFIG_NET_IPIP
			{
				MIB_IPIP_T ipEntry;
				int ipEntryNum;
				ipEntryNum = mib_chain_total(MIB_IPIP_TBL);
				for (i=0; i<ipEntryNum; i++) {
					if (!mib_chain_get(MIB_IPIP_TBL, i, (void *)&ipEntry))
						continue;
					if (ipEntry.dgw)
					{
						strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_IPIP_VPN));
						goto setErr_pptp;
					}
				}
			}
#endif//end of CONFIG_NET_IPIP
		}
#ifdef CONFIG_IPV6_VPN
		strVal = boaGetVar(wp, "IpProtocolType", "");
		if (strVal[0]) {
			entry.IpProtocol = strVal[0] - '0';
		}
#endif

		for (i=0; i<MAX_PPTP_NUM; i++) {
			if (!(map & (1<<i))) {
				entry.idx = i;
				break;
			}
		}
		// Mason Yu. Add VPN ifIndex
		// unit declarations for ppp  on if_sppp.h
		// (1) 0 ~ 7: pppoe/pppoa, (2) 8: 3G, (3) 9 ~ 10: PPTP, (4) 11 ~12: L2TP
		entry.ifIndex = TO_IFINDEX(MEDIA_PPTP, (entry.idx+PPTP_VPN_STRAT), PPTP_INDEX(entry.idx));
		//printf("***** PPTP: entry.ifIndex=0x%x\n", entry.ifIndex);

		sprintf(entry.tunnelName, "PPTP-VPN%d", entry.idx+1);
		/*dbus will give us a userID, we record it into our PPTP table.*/
		sprintf(entry.userID, "%d", entry.idx+1);
		AUG_PRT("%s-%d userID=%s tunnelName=%s\n",__func__,__LINE__,entry.userID,entry.tunnelName);

		intVal = mib_chain_add(MIB_PPTP_TBL, (void *)&entry);
		if (intVal == 0) {
			//strcpy(tmpBuf, Tadd_chain_error);
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", Tadd_chain_error);
			goto setErr_pptp;
		}
		else if (intVal == -1) {
			//strcpy(tmpBuf, strTableFull);
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", strTableFull);
			goto setErr_pptp;
		}
		pptpEntryNum = mib_chain_total(MIB_PPTP_TBL);
		//startPPtP(&entry);
		entry.vpn_enable = 1;
		applyPPtP(&entry, 1, pptpEntryNum-1);
		mib_chain_update(MIB_PPTP_TBL, (void *)&entry, pptpEntryNum-1);

		rtk_wan_vpn_set_attach_rules(VPN_TYPE_PPTP, entry.tunnelName, VPN_AC_ALL);

		goto setOK_pptp;
	}
#endif

	/* Delete client */
#ifdef CONFIG_USER_PPTPD_PPTPD
	if (strDelPptpClient[0])
#else
	if (strDelPPtP[0])
#endif
	{
		printf("delete pptp client entry(total %d).\n", pptpEntryNum);
		for (i=pptpEntryNum-1; i>=0; i--) {
			mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry);
			snprintf(tmpBuf, 20, "s%d", tmpEntry.idx);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				deleted ++;
				#if 0
				sprintf(tmpBuf, "/var/run/pptp.pid.%s", tmpEntry.server);
				pid = read_pid(tmpBuf);
				if (pid>0)
					kill(pid, SIGTERM);
				#else
				tmpEntry.vpn_enable = 1; /* Because applyPPtP will check vpn_enable, we need to set it be 1 temporarily.*/
				applyPPtP(&tmpEntry, 0, i);
				tmpEntry.vpn_enable = 0;
				rtk_wan_vpn_flush_attach_rules(VPN_TYPE_PPTP, tmpEntry.tunnelName, VPN_AC_ALL);
				#endif
				if(mib_chain_delete(MIB_PPTP_TBL, i) != 1) {
					//strcpy(tmpBuf, Tdelete_chain_error);
					snprintf(tmpBuf, sizeof(tmpBuf), "%s", Tdelete_chain_error);
					goto setErr_pptp;
				} else {
					pptpRouteEntryNum = mib_chain_total(MIB_PPTP_ROUTE_TBL);
					for (j=pptpRouteEntryNum-1; j>=0; j--) {
						mib_chain_get(MIB_PPTP_ROUTE_TBL, j, (void *)&routeEntry);
						if(!strcmp(routeEntry.tunnelName, tmpEntry.tunnelName)) {						
							if(mib_chain_delete(MIB_PPTP_ROUTE_TBL, j) != 1) {
								//strcpy(tmpBuf, Tdelete_chain_error);
								snprintf(tmpBuf, sizeof(tmpBuf), "%s", Tdelete_chain_error);
								goto setErr_pptp;
							}
						}
					}
				}
			}
		}

		if (deleted <= 0) {
			//strcpy(tmpBuf, multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			goto setErr_pptp;
		}

		goto setOK_pptp;
	}

#ifdef CONFIG_USER_PPTPD_PPTPD
	/* configure pptp server */
	if (strSetPptpServer[0]) {
		MIB_VPND_T server, pre_server;
		int servernum;
		struct in_addr addr;

		memset(&server, 0, sizeof(MIB_VPND_T));

		server.type = VPN_PPTP;

		strVal = boaGetVar(wp, "s_auth", "");
		server.authtype = strVal[0] - '0';

		if (server.authtype == 3) {
	        strVal = boaGetVar(wp, "s_enctype", "");
			server.enctype = strVal[0] - '0';
		}

		strVal = boaGetVar(wp, "peeraddr", "");
		inet_aton(strVal, &addr);
		server.peeraddr = addr.s_addr;
		printf("%s peeraddr=%x\n", __func__, server.peeraddr);

		strVal = boaGetVar(wp, "localaddr", "");
		inet_aton(strVal, &addr);
		server.localaddr = addr.s_addr;
		printf("%s localaddr=%x\n", __func__, server.localaddr);

		/* check if pptp server is modified */
		servernum = mib_chain_total(MIB_VPN_SERVER_TBL);
		for (i=0; i<servernum; i++) {
			if (!mib_chain_get(MIB_VPN_SERVER_TBL, i, &pre_server))
				continue;
			if (VPN_PPTP == pre_server.type)
				break;
		}
		if (i < servernum) {//we are to modify pptp server
			if ((pre_server.authtype != server.authtype) ||
				(pre_server.enctype != server.enctype) ||
				(pre_server.localaddr != server.localaddr) ||
				(pre_server.peeraddr != server.peeraddr))
			{
				printf("pptp server modified, all pptpd account should be reenabled.\n");
				mib_chain_update(MIB_VPN_SERVER_TBL, &server, i);
				pptpd_take_effect();
			}
		}
		else {//add pptp server
			mib_chain_add(MIB_VPN_SERVER_TBL, &server);
		}

		goto setOK_pptp;
	}

	/* Add new pptp account entry */
	if (strAddPptpAccount[0]) {
		printf("add pptp account.\n");

		memset(&account, 0, sizeof(MIB_VPN_ACCOUNT_T));
		map = 0;

		strVal = boaGetVar(wp, "s_name", "");
		strcpy(account.name, "0");
		strcat(account.name, strVal);

		strVal = boaGetVar(wp, "tunnelen", "");
		account.enable = strVal[0] - '0';

		for (i=0; i<accountNum; i++)
		{
			if ( !mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount) )
				continue;

			if (VPN_L2TP == tmpAccount.type)//
				continue;

			if (!strcmp(tmpAccount.name, account.name))
			{
				strcpy(tmpBuf, multilang(LANG_PPTP_VPN_ACCOUNT_HAS_ALREADY_EXIST));
				goto setErr_pptp;
			}

			map |= (1<< tmpAccount.idx);
		}

		strVal = boaGetVar(wp, "s_username", "");
		strcpy(account.username, strVal);

		strVal = boaGetVar(wp, "s_password", "");
		strcpy(account.password, strVal);

		for (i=0; i<MAX_PPTP_NUM; i++) {
			if (!(map & (1<<i))) {
				account.idx = i;
				break;
			}
		}

		intVal = mib_chain_add(MIB_VPN_ACCOUNT_TBL, (void *)&account);
		if (intVal == 0) {
			strcpy(tmpBuf, Tadd_chain_error);
			goto setErr_pptp;
		}
		else if (intVal == -1) {
			strcpy(tmpBuf, strTableFull);
			goto setErr_pptp;
		}

		applyPptpAccount(&account, 1);

		goto setOK_pptp;
	}

	if (strDelPptpAccount[0]) {
		unsigned int deleted = 0;

		printf("delete pptp account(total %d).\n", accountNum);
		for (i=accountNum-1; i>=0; i--) {
			mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount);
			if (VPN_L2TP == tmpAccount.type)
				continue;
			snprintf(tmpBuf, 100, "sel%d", tmpAccount.idx);
			strVal = boaGetVar(wp, tmpBuf, "");
			if ( strVal[0] ) {
				deleted++;

				applyPptpAccount(&tmpAccount, 0);

				if(mib_chain_delete(MIB_VPN_ACCOUNT_TBL, i) != 1) {
					strcpy(tmpBuf, Tdelete_chain_error);
					goto setErr_pptp;
				}
			}
		}

		if (deleted <= 0) {
			strcpy(tmpBuf, multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			goto setErr_pptp;
		}

		goto setOK_pptp;
	}

	if (strSavePptpAccount[0]) {
		int enaAccount;
		for (i=0; i<accountNum; i++) {
			mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount);
			if (VPN_L2TP == tmpAccount.type)
				continue;
			snprintf(tmpBuf, 100, "en%d", tmpAccount.idx);
			enaAccount = 0;
			strVal = boaGetVar(wp, tmpBuf, "");
			if ( strVal[0] ) {
				enaAccount = 1;
			}

			if (enaAccount == tmpAccount.enable)
				continue;
			else {
				tmpAccount.enable = enaAccount;
				mib_chain_update(MIB_VPN_ACCOUNT_TBL, (void *)&tmpAccount, i);
				if (enaAccount)
					applyPptpAccount(&tmpAccount, 1);
				else
					applyPptpAccount(&tmpAccount, 0);
			}
		}

		goto setOK_pptp;
	}
#endif

	/* pptp client */
	for (i=0; i<pptpEntryNum; i++) {
		mib_chain_get(MIB_PPTP_TBL, i, (void *)&tmpEntry);
		snprintf(tmpBuf, 100, "submitpptp%d", tmpEntry.idx);
		strVal = boaGetVar(wp, tmpBuf, "");
		if ( strVal[0] ) {
			#if 0
			sprintf(tmpBuf, "/var/run/pptp.pid.%s", tmpEntry.server);
			pid = read_pid(tmpBuf);
			if (pid>0)
				kill(pid, SIGTERM);

			if ( !strcmp(strVal, "Connect") ) {
				startPPtP(&tmpEntry);
			}
			#else
			applyPPtP(&tmpEntry, 0, i);
			tmpEntry.vpn_enable = 0;
			if ( !strcmp(strVal, "Connect") )
			{
				tmpEntry.vpn_enable = 1;
				applyPPtP(&tmpEntry, 1, i);
			}

			mib_chain_update(MIB_PPTP_TBL, (void *)&tmpEntry, i);
			#endif
		}
	}

setOK_pptp:

// Magician: Commit immediately
#ifdef COMMIT_IMMEDIATELY
	Commit();
#endif

#ifndef NO_ACTION
	pid = fork();
	if (pid) {
		waitpid(pid, NULL, 0);
	}
	else if (pid == 0) {
		snprintf(tmpBuf, 100, "%s/%s", _CONFIG_SCRIPT_PATH, _FIREWALL_SCRIPT_PROG);
		execl( tmpBuf, _FIREWALL_SCRIPT_PROG, NULL);
		exit(1);
	}
#endif

	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;

setErr_pptp:
	ERR_MSG(tmpBuf);
}

#define PPTP_CONF	"/var/ppp/pptp.conf"
#define FILE_LOCK
/*
 * FILE FORMAT
 * state(established/closed)
 */
int pptpWuiList(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;

	MIB_PPTP_T Entry;
	unsigned int entryNum, i;
	unsigned int pptpEnable, opened=0;
	FILE *fp;
	#ifdef FILE_LOCK
	struct flock flptp;
	int fdptp;
	#endif
	char buff[256];
	char devname[10];
	char status[20];
	//char filename[150];
	char ifname[10];
	char state[20]="Dead";
	char dev_ifname[IFNAMSIZ], web_ifname[15];
	char *web_state[3]={"Disconnected", "Connecting", "Connected"};

	mib_get_s(MIB_PPTP_ENABLE, (void *)&pptpEnable, sizeof(pptpEnable));
	//if (0 == pptpEnable)//pptp vpn is disable, so no activited pptp itf exists.
	//	return 0;

	entryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype == CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		snprintf(ifname, 10, "pptp%d", Entry.idx);
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));

		//init state[]
		snprintf(state, 20, "Dead");

#if 0
		snprintf(filename, 150, PPTP_STATUS, Entry.server);

		fp = fopen(filename, "r");
		if (NULL == fp) {
			strcpy(state, "closed");
		}
		else {
			if (fscanf(fp, "%s", state) != 1)
				strcpy(state, "closed");
			fclose(fp);
		}
#else
	#ifdef FILE_LOCK
		// file locking
		fdptp = open(PPTP_CONF, O_RDWR);
		if (fdptp != -1) {
			flptp.l_type = F_RDLCK;
			flptp.l_whence = SEEK_SET;
			flptp.l_start = 0;
			flptp.l_len = 0;
			flptp.l_pid = getpid();
			if (fcntl(fdptp, F_SETLKW, &flptp) == -1) {
				printf("pptp read lock failed\n");
				close(fdptp);
				fdptp = -1;
			}
		}

		if (-1 != fdptp) {
	#endif
			if (!(fp=fopen(PPTP_CONF, "r")))
				printf("%s not exists.\n", PPTP_CONF);
			else {
				fgets(buff, sizeof(buff), fp);
				while ( fgets(buff, sizeof(buff), fp) != NULL ) {
					//"if", "dev", "uptime", "totaluptime", "status");
					if(sscanf(buff, "%s%*s%*s%*s%s\n", devname, status) != 2) {
						printf("Unsuported pptp configuration format\n");
						break;
					}
					else {
						if (!strcmp(dev_ifname, devname)) {
							strcpy(state, status);
							break;
						}
					}
				}
				fclose(fp);
			}
	#ifdef FILE_LOCK
		}

		// file unlocking
		if (fdptp != -1) {
			flptp.l_type = F_UNLCK;
			if (fcntl(fdptp, F_SETLK, &flptp) == -1)
				printf("pptp read unlock failed\n");
			close(fdptp);
		}
	#endif
#endif

		if (!strncmp(state, "Call_Establish", strlen("Call_Establish"))) {
			// <input type="submit" id="ppp0" value="Disconnect" name="submitppp0" onClick="disButton('ppp0')">
			opened = 2;
		}
		else if (!strncmp(state, "Dead", strlen("Dead")))
			opened = 0;
		else
			opened = 1;

		//snprintf(web_ifname, 15, "pptp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_pptp%d", dev_ifname, Entry.idx);

		if ((1 == opened) || (0 == pptpEnable)) {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s "
				"</tr>",
				Entry.idx, web_ifname, strValToASP(Entry.server), web_state[opened]);
		}
		else {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				//"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s ")
				"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"> "
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
				"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\"></td>\n"
#else
				"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"return on_submit(this)\"></td>\n"
#endif
				"</tr>",
				Entry.idx,
				web_ifname, strValToASP(Entry.server),
				//web_state[opened],
				ifname, (2 == opened) ? "Disconnect" : "Connect", ifname);
		}
	}
	return nBytesSent;
}

int pptpGdbusList(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;

	MIB_PPTP_T Entry;
	unsigned int entryNum, i;
	unsigned int pptpEnable, opened=0;
	FILE *fp;
	#ifdef FILE_LOCK
	struct flock flptp;
	int fdptp;
	#endif
	char buff[256];
	char devname[10];
	char status[20];
	//char filename[150];
	char ifname[10];
	char state[20]="Dead";
	char dev_ifname[IFNAMSIZ], web_ifname[15];
	char *web_state[3]={"Disconnected", "Connecting", "Connected"};

	mib_get_s(MIB_PPTP_ENABLE, (void *)&pptpEnable, sizeof(pptpEnable));
	//if (0 == pptpEnable)//pptp vpn is disable, so no activited pptp itf exists.
	//	return 0;

	entryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		snprintf(ifname, 10, "pptp%d", Entry.idx);
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));

		//init state[]
		snprintf(state, 20, "Dead");

#if 0
		snprintf(filename, 150, PPTP_STATUS, Entry.server);

		fp = fopen(filename, "r");
		if (NULL == fp) {
			strcpy(state, "closed");
		}
		else {
			if (fscanf(fp, "%s", state) != 1)
				strcpy(state, "closed");
			fclose(fp);
		}
#else
	#ifdef FILE_LOCK
		// file locking
		fdptp = open(PPTP_CONF, O_RDWR);
		if (fdptp != -1) {
			flptp.l_type = F_RDLCK;
			flptp.l_whence = SEEK_SET;
			flptp.l_start = 0;
			flptp.l_len = 0;
			flptp.l_pid = getpid();
			if (fcntl(fdptp, F_SETLKW, &flptp) == -1) {
				printf("pptp read lock failed\n");
				close(fdptp);
				fdptp = -1;
			}
		}

		if (-1 != fdptp) {
	#endif
			if (!(fp=fopen(PPTP_CONF, "r")))
				printf("%s not exists.\n", PPTP_CONF);
			else {
				fgets(buff, sizeof(buff), fp);
				while ( fgets(buff, sizeof(buff), fp) != NULL ) {
					//"if", "dev", "uptime", "totaluptime", "status");
					if(sscanf(buff, "%s%*s%*s%*s%s\n", devname, status) != 2) {
						printf("Unsuported pptp configuration format\n");
						break;
					}
					else {
						if (!strcmp(dev_ifname, devname)) {
							strcpy(state, status);
							break;
						}
					}
				}
				fclose(fp);
			}
	#ifdef FILE_LOCK
		}

		// file unlocking
		if (fdptp != -1) {
			flptp.l_type = F_UNLCK;
			if (fcntl(fdptp, F_SETLK, &flptp) == -1)
				printf("pptp read unlock failed\n");
			close(fdptp);
		}
	#endif
#endif

		if (!strncmp(state, "Call_Establish", strlen("Call_Establish"))) {
			// <input type="submit" id="ppp0" value="Disconnect" name="submitppp0" onClick="disButton('ppp0')">
			opened = 2;
		}
		else if (!strncmp(state, "Dead", strlen("Dead")))
			opened = 0;
		else
			opened = 1;

		//snprintf(web_ifname, 15, "pptp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_pptp%d", dev_ifname, Entry.idx);

		if ((1 == opened) || (0 == pptpEnable)) {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s "
				"</tr>",
				Entry.idx, web_ifname, strValToASP(Entry.server),
				(Entry.enctype==VPN_ENCTYPE_NONE)?"NONE":((Entry.enctype==VPN_ENCTYPE_MPPE)?"MPPE":((Entry.enctype==VPN_ENCTYPE_MPPC)?"MPPC":"BOTH")),
				vpn_auth[Entry.authtype],
				(Entry.vpn_mode==VPN_MODE_RANDOM)?"Random":"Steady",
				Entry.priority,
				Entry.idletime,
				(Entry.attach_mode==ATTACH_MODE_ALL) ? "DIP + SMAC" : ((Entry.attach_mode==ATTACH_MODE_DIP) ? "DIP" : ((Entry.attach_mode==ATTACH_MODE_SMAC) ? "SMAC" : "NONE")),
				web_state[opened]);
		}
		else {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"</tr>",
				Entry.idx,
				web_ifname, strValToASP(Entry.server),
				(Entry.enctype==VPN_ENCTYPE_NONE)?"NONE":((Entry.enctype==VPN_ENCTYPE_MPPE)?"MPPE":((Entry.enctype==VPN_ENCTYPE_MPPC)?"MPPC":"BOTH")),
				vpn_auth[Entry.authtype],
				(Entry.vpn_mode==VPN_MODE_RANDOM)?"Random":"Steady",
				Entry.priority,
				Entry.idletime,
				(Entry.attach_mode==ATTACH_MODE_ALL) ? "DIP + SMAC" : ((Entry.attach_mode==ATTACH_MODE_DIP) ? "DIP" : ((Entry.attach_mode==ATTACH_MODE_SMAC) ? "SMAC" : "NONE")),
				web_state[opened]);
		}
	}
	return nBytesSent;
}


#ifdef VPN_MULTIPLE_RULES_BY_FILE
int pptpGdbusAttachList(int eid, request * wp, int argc, char **argv)
{
	MIB_PPTP_T Entry;
	unsigned int entryNum = 0, i = 0, j = 0, priority = 0, rule_mode = 0, pptp_rule_index = 0;
	int pptpEnable = 0;
	char vpn_pptp_file_path[128] = {0}, tmp_tunnel_name[64] = {0}, line_buf[128] = {0}, match_rule[64] = {0}, tmp_attach_mode = 0;
	FILE *fp_file = NULL;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ] = {0}, web_ifname[64] = {0};
	char tmp_attach_pattern[100] = {0}, attach_pattern[MAX_DOMAINS_LENGTH] = {0}, *attach_pattern_ptr = NULL;

	mib_get_s(MIB_PPTP_ENABLE, (void *)&pptpEnable, sizeof(pptpEnable));

	entryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));
		snprintf(web_ifname, sizeof(web_ifname), "%s_pptp%d", dev_ifname, Entry.idx);

		attach_pattern_ptr = &attach_pattern[0];
		snprintf(vpn_pptp_file_path, sizeof(vpn_pptp_file_path), "%s%s", VPN_PPTP_RULE_FILE, Entry.tunnelName);

		fp_file = fopen(vpn_pptp_file_path, "r");
		if (fp_file == NULL)
		{
			printf("%s: Open file = %s failed !!!\n", __FUNCTION__, vpn_pptp_file_path);
		}
		else
		{
			while (fgets(line_buf, sizeof(line_buf), fp_file) != NULL)
			{
				//fprintf(fp, "%s %d %d %d %d %d %d %d %d %s\n", vpn_tunnel_info->tunnelName, static_set, i, priority, attach_mode, rule_mode, reserve_idx, pkt_cnt, pkt_pass_lasttime, match_rule);
				if (sscanf(line_buf, "%s %*d %d %d %d %d %*d %*d %*d %s", &tmp_tunnel_name, &pptp_rule_index, &priority, &tmp_attach_mode, &rule_mode,  &match_rule) != 6)
					continue;

				if(!strcmp(tmp_tunnel_name, Entry.tunnelName)) {
					//DIP case
					if(Entry.attach_mode == ATTACH_MODE_DIP) {
						if(match_rule[0] != '\0' && (rule_mode == ATTACH_RULE_MODE_SINGLE_DIP || rule_mode ==  ATTACH_RULE_MODE_DIP_RANGE|| rule_mode == ATTACH_RULE_MODE_DIP_RANGE_SUBNET || rule_mode == ATTACH_RULE_MODE_DOMAIN)) {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
						//SMAC case
					} else if (Entry.attach_mode == ATTACH_MODE_SMAC) {
						if(match_rule[0] != '\0' && (rule_mode == ATTACH_RULE_MODE_SMAC)) {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
					}
					//DIP + SMAC case
					else if (Entry.attach_mode == ATTACH_MODE_ALL)
					{
						if(match_rule[0] != '\0') {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
					}
				}
			}
			if (fp_file)
			{
				fclose(fp_file);
				fp_file = NULL;
			}
		}

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"30%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
			web_ifname,
			attach_pattern
			);
		memset(attach_pattern, 0, sizeof(attach_pattern));
	}
	return nBytesSent;

}
#else
int pptpGdbusAttachList(int eid, request * wp, int argc, char **argv)
{
	MIB_PPTP_T Entry;
	MIB_CE_PPTP_ROUTE_T routeEntry;
	unsigned int entryNum, routentryNum, i, j;
	int pptpEnable, pptp_phase=0;
	char pptp_status[20], devname[10];
	char *state[3]={"Disconnected", "Connecting", "Connected"};
	FILE *fp;
	int fd;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ], web_ifname[15];
	char tmp_attach_pattern[100], attach_pattern[500], *attach_pattern_ptr;
	char ip_addr_string[16] = {0}; // only used for IPv4

	mib_get_s(MIB_PPTP_ENABLE, (void *)&pptpEnable, sizeof(pptpEnable));

	entryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		// Mason Yu. Add VPN ifIndex
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));
		//snprintf(web_ifname, 15, "pptp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_pptp%d", dev_ifname, Entry.idx);

		routentryNum = mib_chain_total(MIB_PPTP_ROUTE_TBL);
		attach_pattern_ptr = &attach_pattern[0];
		for (j=0; j<routentryNum; j++)
		{
			if (!mib_chain_get(MIB_PPTP_ROUTE_TBL, j, (void *)&routeEntry))
			{
				boaError(wp, 400, "Get chain record error!\n");
				return -1;
			}
			
			if(!strcmp(routeEntry.tunnelName, Entry.tunnelName)) {
				if(Entry.attach_mode == ATTACH_MODE_DIP) {
					if(routeEntry.url[0] != '\0') {
						snprintf(tmp_attach_pattern, 100, "%s;", routeEntry.url);
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					} else if(routeEntry.ipv4_src_start && routeEntry.ipv4_src_end) {
						if (routeEntry.ipv4_src_start == routeEntry.ipv4_src_end)
							snprintf(tmp_attach_pattern, 100, "%s;", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
						else
						{
							snprintf(ip_addr_string, sizeof(ip_addr_string), "%s", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
							snprintf(tmp_attach_pattern, 100, "%s~%s;", ip_addr_string, inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_end)));
						}
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}
				} else if (Entry.attach_mode == ATTACH_MODE_SMAC) {
					snprintf(tmp_attach_pattern, 100, "%02X:%02X:%02X:%02X:%02X:%02X;", routeEntry.sMAC[0], routeEntry.sMAC[1], routeEntry.sMAC[2]
																						, routeEntry.sMAC[3], routeEntry.sMAC[4], routeEntry.sMAC[5]);
					sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
					attach_pattern_ptr += strlen(tmp_attach_pattern);
				}
				else if (Entry.attach_mode == ATTACH_MODE_ALL)
				{
					//DIP case
					if(routeEntry.url[0] != '\0') {
						snprintf(tmp_attach_pattern, 100, "%s;", routeEntry.url);
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					} else if(routeEntry.ipv4_src_start && routeEntry.ipv4_src_end) {
						if (routeEntry.ipv4_src_start == routeEntry.ipv4_src_end)
							snprintf(tmp_attach_pattern, 100, "%s;", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
						else
						{
							snprintf(ip_addr_string, sizeof(ip_addr_string), "%s", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
							snprintf(tmp_attach_pattern, 100, "%s~%s;", ip_addr_string, inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_end)));
						}
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}
					//SMAC case
					if (isValidMacAddr(routeEntry.sMAC)) {
						snprintf(tmp_attach_pattern, 100, "%02X:%02X:%02X:%02X:%02X:%02X;", routeEntry.sMAC[0], routeEntry.sMAC[1], routeEntry.sMAC[2]
								, routeEntry.sMAC[3], routeEntry.sMAC[4], routeEntry.sMAC[5]);
						sprintf(attach_pattern_ptr, "%s;", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}
				}
			}
		}

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"30%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
			web_ifname,
			strValToASP(attach_pattern)
			);
			memset(attach_pattern, 0, sizeof(attach_pattern));
	}
	return nBytesSent;
}
#endif

#ifdef CONFIG_USER_PPTPD_PPTPD
int pptpServerList(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	MIB_VPN_ACCOUNT_T Entry;
	unsigned int entryNum, i;

	entryNum = mib_chain_total(MIB_VPN_ACCOUNT_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if (VPN_L2TP == Entry.type)
			continue;

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"sel%d\" value=1></td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"en%d\" %s value=1></td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
			Entry.idx,
			Entry.name+1, Entry.idx, Entry.enable?"checked":"",
			Entry.username, Entry.password);
	}
}
#endif
#endif

#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
//#define L2TP_PID_FILENAME	"/var/run/openl2tpd.pid"
//#define L2TP_CONF			"/var/openl2tpd.conf"
#define L2TP_CONF				"/var/ppp/l2tp.conf"

void formL2TP(request * wp, char *path, char *query)
{
#ifdef CONFIG_USER_L2TPD_LNS
		char *submitUrl, *strAddL2tpClient, *strDelL2tpClient, *strVal;
		char *strAddL2tpAccount, *strDelL2tpAccount, *strSaveL2tpAccount;
		char *strSetL2tpServer;
#else
	char *submitUrl, *strAdd, *strDel, *strVal;
#endif
	char tmpBuf[100];
	int intVal, i;
	unsigned int entryNum, l2tpEntryNum, l2tpRouteEntryNum;
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	unsigned int pptpEntryNum;
	MIB_PPTP_T ptpEntry;
#endif
	MIB_CE_ATM_VC_T vcEntry;
	unsigned int wanNum;
	MIB_L2TP_T entry, tmpEntry;	
	MIB_CE_L2TP_ROUTE_T routeEntry;
#ifdef CONFIG_USER_L2TPD_LNS
	MIB_VPN_ACCOUNT_T account, tmpAccount;
	int accountNum;
#endif
	int enable;
	int pid;
	unsigned int map=0;//maximum rule num is MAX_L2TP_NUM
#ifdef CONFIG_USER_L2TPD_LNS	
	int l2tpType;
#endif

#ifdef CONFIG_USER_L2TPD_LNS
	strVal = boaGetVar(wp, "ltype", "");
	mib_get_s(MIB_L2TP_MODE, (void *)&l2tpType, sizeof(l2tpType));
	if ((strVal[0]-'0') != l2tpType) {
		snprintf(tmpBuf, sizeof(tmpBuf), "%s", XL2TPD_PID);
		kill_by_pidfile(tmpBuf, SIGTERM);
		l2tpType = (int)(strVal[0]-'0');
		mib_set(MIB_L2TP_MODE, (void *)&l2tpType);
	}
#endif

	strVal = boaGetVar(wp, "lst", "");

	// enable/disable L2TP
	if (strVal[0]) {
		strVal = boaGetVar(wp, "l2tpen", "");

		if ( strVal[0] == '1' ) {//enable
			enable = 1;
		}
		else//disable
			enable = 0;

		mib_set(MIB_L2TP_ENABLE, (void *)&enable);
AUG_PRT("%s-%d l2tp enable=%d\n",__func__,__LINE__,enable);
		l2tp_take_effect();
		goto setOK_l2tp;
	}
AUG_PRT("%s-%d\n",__func__,__LINE__);

#ifdef CONFIG_USER_L2TPD_LNS
	strAddL2tpClient = boaGetVar(wp, "addClient", "");
	strDelL2tpClient = boaGetVar(wp, "delSelClient", "");
	strAddL2tpAccount = boaGetVar(wp, "addAccount", "");
	strDelL2tpAccount = boaGetVar(wp, "delSelAccount", "");
	strSaveL2tpAccount = boaGetVar(wp, "saveAccount", "");
	strSetL2tpServer = boaGetVar(wp, "addServer", "");
#else
	strAdd = boaGetVar(wp, "addL2TP", "");
	strDel = boaGetVar(wp, "delSel", "");
#endif

	memset(&entry, 0, sizeof(entry));
	l2tpEntryNum = mib_chain_total(MIB_L2TP_TBL); /* get chain record size */
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	pptpEntryNum = mib_chain_total(MIB_PPTP_TBL);
#endif
	wanNum = mib_chain_total(MIB_ATM_VC_TBL);
#ifdef CONFIG_USER_L2TPD_LNS
		accountNum = mib_chain_total(MIB_VPN_ACCOUNT_TBL);
#endif

	/* Add new l2tp entry */
#ifdef CONFIG_USER_L2TPD_LNS
	if (strAddL2tpClient[0])
#else
	if (strAdd[0])
#endif
	{
#ifdef CONFIG_USER_L2TPD_LNS
		strVal = boaGetVar(wp, "c_name", "");
		strcpy(entry.name, strVal);
#endif
		strVal = boaGetVar(wp, "server", "");
		if(strContainXSSChar(strVal)){
	        strcpy(tmpBuf, "Invalid L2TP server!");
	        goto setErr_l2tp;
      	}
		//strcpy(entry.server, strVal);
		entry.server[sizeof(entry.server)-1]='\0';
		strncpy(entry.server, strVal, sizeof(entry.server)-1);

		for (i=0; i<l2tpEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&tmpEntry) )
				continue;

			if ( !strcmp(tmpEntry.server, entry.server)
#ifdef CONFIG_USER_L2TPD_LNS
				|| !strcmp(tmpEntry.name, entry.name)
#endif
				)
			{
				strcpy(tmpBuf, multilang(LANG_L2TP_VPN_INTERFACE_HAS_ALREADY_EXIST));
				goto setErr_l2tp;
			}

			map |= (1<< tmpEntry.idx);
		}
		strVal = boaGetVar(wp, "tunnel_auth", "");
		if (strVal[0])
			entry.tunnel_auth = 1;

		if (entry.tunnel_auth) {
			strVal = boaGetVar(wp, "tunnel_secret", "");
			//strcpy(entry.secret, strVal);
			entry.secret[sizeof(entry.secret)-1]='\0';
			strncpy(entry.secret, strVal, sizeof(entry.secret)-1);
		}

		strVal = boaGetVar(wp, "auth", "");
		entry.authtype = strVal[0] - '0';

		if (entry.authtype == 3) {
	        strVal = boaGetVar(wp, "enctype", "");
			entry.enctype = strVal[0] - '0';
		}

		strVal = boaGetVar(wp, "username", "");
		//strcpy(entry.username, strVal);
		entry.username[sizeof(entry.username)-1]='\0';
		strncpy(entry.username, strVal, sizeof(entry.username)-1);

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
		strVal = boaGetVar(wp, "password", "");
#else
		strVal = boaGetVar(wp, "pValue", "");
#endif
		//strcpy(entry.password, strVal);
		entry.password[sizeof(entry.password)-1]='\0';
		strncpy(entry.password, strVal, sizeof(entry.password)-1);

		strVal = boaGetVar(wp, "pppconntype", "");
		entry.conntype = strVal[0] - '0';

		if (entry.conntype == 1)
		{
			unsigned int idletime;
			// Mason Yu. If the connection is dial-on-demand, set dgw=1.
			entry.dgw = 1;
			strVal = boaGetVar(wp, "idletime", "");
			if (strVal[0]) {
				sscanf(strVal, "%u", &entry.idletime);
				//sscanf(strVal, "%u", &idletime);
				//printf("idletime is %d\n", idletime);
				//entry.idletime = idletime;
			}
		}

		strVal = boaGetVar(wp, "mtu", "");
		if (strVal[0]) {
			unsigned int mtu;
			sscanf(strVal, "%u", &entry.mtu);
			//sscanf(strVal, "%u", &mtu);
			//printf("mtu is %d\n", mtu);
			//entry.mtu = mtu;
		}

		strVal = boaGetVar(wp, "defaultgw", "");
		if (strVal[0]) {
			entry.dgw = 1;
		}

		if (entry.dgw == 1) {
			for (i=0; i<l2tpEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_L2TP_TBL, i, (void *)&tmpEntry) )
					continue;

				if (tmpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_l2tp;
				}
			}
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
			for (i=0; i<pptpEntryNum; i++)
			{
				if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&ptpEntry))
					continue;
				if (ptpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_PPTP_VPN));
					goto setErr_l2tp;
				}
			}
#endif//endof CONFIG_USER_PPTP_CLIENT_PPTP
#ifdef CONFIG_NET_IPIP
			{
				MIB_IPIP_T ipEntry;
				int ipEntryNum;
				ipEntryNum = mib_chain_total(MIB_IPIP_TBL);
				for (i=0; i<ipEntryNum; i++) {
					if (!mib_chain_get(MIB_IPIP_TBL, i, (void *)&ipEntry))
						continue;
					if (ipEntry.dgw)
					{
						strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_IPIP_VPN));
						goto setErr_l2tp;
					}
				}
			}
#endif//end of CONFIG_NET_IPIP
#if 0
			//check if conflicts with wan interface setting
			for (i=0; i<wanNum; i++)
			{
				if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry))
					continue;
				if (vcEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_l2tp;
				}
			}
#endif
#ifdef CONFIG_USER_SELECT_DEFAULT_GW_MANUALLY
			//check if conflicts with wan interface setting
			for (i=0; i<wanNum; i++)
			{
				if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry))
					continue;
				if (vcEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_l2tp;
				}
			}
#endif
		}

#ifdef CONFIG_IPV6_VPN
		strVal = boaGetVar(wp, "IpProtocolType", "");
		if (strVal[0]) {
			entry.IpProtocol = strVal[0] - '0';
		}
#endif

		for (i=0; i<MAX_L2TP_NUM; i++) {
			if (!(map & (1<<i))) {
				entry.idx = i;
				break;
			}
		}
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
		strVal = boaGetVar(wp, "overipsecLAC", "");
		if ( strVal[0] )
			entry.overIPSec = 1;

		if(entry.overIPSec == 1){
			strVal = boaGetVar(wp, "encodepskValueLAC", "");
			if (strVal[0]) {
				if(strVal[0]){
					rtk_util_data_base64decode(strVal, entry.IKEPreshareKey, sizeof(entry.IKEPreshareKey));
					entry.IKEPreshareKey[sizeof(entry.IKEPreshareKey)-1] = '\0';
				}
			}
			else
			{
				strVal = boaGetVar(wp, "IKEPreshareKeyLAC", "");
				if(strVal[0]){
					strncpy(entry.IKEPreshareKey, strVal, IPSEC_NAME_LEN);
				}
			}
		}
#endif
		// Mason Yu. Add VPN ifIndex
		// unit declarations for ppp  on if_sppp.h
		// (1) 0 ~ 7: pppoe/pppoa, (2) 8: 3G, (3) 9 ~ 10: PPTP, (4) 11 ~12: L2TP
		entry.ifIndex = TO_IFINDEX(MEDIA_L2TP, (entry.idx+L2TP_VPN_STRAT), L2TP_INDEX(entry.idx));
		//printf("***** L2TP: entry.ifIndex=0x%x\n", entry.ifIndex);
		sprintf(entry.tunnelName, "L2TP-VPN%d", entry.idx+1);
		/*dbus will give us a userID, we record it into our L2TP table.*/
		sprintf(entry.userID, "%d", entry.idx+1);
		AUG_PRT("%s-%d userID=%s tunnelName=%s\n",__func__,__LINE__,entry.userID,entry.tunnelName);
		intVal = mib_chain_add(MIB_L2TP_TBL, (void *)&entry);
		if (intVal == 0) {
			//strcpy(tmpBuf, Tadd_chain_error);
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", Tadd_chain_error);
			goto setErr_l2tp;
		}
		else if (intVal == -1) {
			//strcpy(tmpBuf, strTableFull);
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", strTableFull);
			goto setErr_l2tp;
		}
		l2tpEntryNum = mib_chain_total(MIB_L2TP_TBL); /* get chain record size */

		entry.vpn_enable = 1;
		mib_chain_update(MIB_L2TP_TBL, (void *)&entry, l2tpEntryNum-1);

		rtk_wan_vpn_set_attach_rules(VPN_TYPE_L2TP, entry.tunnelName, VPN_AC_ALL);
#ifdef CONFIG_USER_XL2TPD
		l2tp_take_effect();
#endif

		goto setOK_l2tp;
	}

	/* Delete entry */
#ifdef CONFIG_USER_L2TPD_LNS
	if (strDelL2tpClient[0])
#else
	if (strDel[0])
#endif
	{
		int i, j;
		unsigned int deleted = 0;

		printf("delete l2tp client entry(total %d).\n", l2tpEntryNum);
		for (i=l2tpEntryNum-1; i>=0; i--) {
			mib_chain_get(MIB_L2TP_TBL, i, (void *)&tmpEntry);
			snprintf(tmpBuf, 20, "s%d", tmpEntry.idx);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				deleted ++;
				entry.vpn_enable = 1; /* Because applyL2TP will check vpn_enable, we need to set it be 1 temporarily.*/
				applyL2TP(&tmpEntry, 0, i);
				entry.vpn_enable = 0;
				rtk_wan_vpn_flush_attach_rules(VPN_TYPE_L2TP, tmpEntry.tunnelName, VPN_AC_ALL);

				if(mib_chain_delete(MIB_L2TP_TBL, i) != 1) {
					strcpy(tmpBuf, Tdelete_chain_error);
					goto setErr_l2tp;
				} else {
#ifdef CONFIG_USER_STRONGSWAN
#if defined(CONFIG_USER_XL2TPD)
					l2tpIPSec_LAC_strongswan_take_effect();
#endif
#endif
					l2tpRouteEntryNum = mib_chain_total(MIB_L2TP_ROUTE_TBL);
					for (j=l2tpRouteEntryNum-1; j>=0; j--) {
						mib_chain_get(MIB_L2TP_ROUTE_TBL, j, (void *)&routeEntry);
						
						if(!strcmp(routeEntry.tunnelName, tmpEntry.tunnelName)) {						
							if(mib_chain_delete(MIB_L2TP_ROUTE_TBL, j) != 1) {
								//strcpy(tmpBuf, Tdelete_chain_error);
								snprintf(tmpBuf, sizeof(tmpBuf), "%s", Tdelete_chain_error);
								goto setErr_l2tp;
							}
						}
					}
				}
			}
		}

		if (deleted <= 0) {
			//strcpy(tmpBuf, multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			snprintf(tmpBuf, sizeof(tmpBuf), "%s", multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			goto setErr_l2tp;
		}
#ifdef CONFIG_USER_XL2TPD
		l2tp_take_effect();
#endif

		goto setOK_l2tp;
	}

#ifdef CONFIG_USER_L2TPD_LNS
	/* configure l2tp server */
	if (strSetL2tpServer[0]) {
		MIB_VPND_T server, pre_server;
		int servernum;
		struct in_addr addr;

		memset(&server, 0, sizeof(MIB_VPND_T));

		server.type = VPN_L2TP;

		strVal = boaGetVar(wp, "s_name", "");
		strcpy(server.name, strVal);
		
		strVal = boaGetVar(wp, "s_auth", "");
		server.authtype = strVal[0] - '0';

		if (server.authtype == 3) {
			strVal = boaGetVar(wp, "s_enctype", "");
			server.enctype = strVal[0] - '0';
		}

		strVal = boaGetVar(wp, "s_tunnelAuth", "");
		if ( strVal[0] )
			server.tunnel_auth = 1;

		if(server.tunnel_auth == 1){
			strVal = boaGetVar(wp, "s_authKey", "");
			strcpy(server.tunnel_key, strVal);
		}

		strVal = boaGetVar(wp, "peeraddr", "");
		inet_aton(strVal, &addr);
		server.peeraddr = addr.s_addr;

		strVal = boaGetVar(wp, "peerendaddr", "");
		//printf("%s:%d peerendaddr %s\n", __FUNCTION__, __LINE__, strVal);
		if(strVal[0] !=0){
			//printf("%s:%d peerendaddr %s\n", __FUNCTION__, __LINE__, strVal);
			inet_aton(strVal, &addr);
			server.endaddr = addr.s_addr;
		}

		strVal = boaGetVar(wp, "localaddr", "");
		inet_aton(strVal, &addr);
		server.localaddr = addr.s_addr;

#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
		strVal = boaGetVar(wp, "overipsecLNS", "");
		if ( strVal[0] )
			server.overIPSec = 1;

		if(server.overIPSec == 1){
			strVal = boaGetVar(wp, "encodepskValueLNS", "");
			if (strVal[0]) {
				if(strVal[0]){
					rtk_util_data_base64decode(strVal, server.IKEPreshareKey, sizeof(server.IKEPreshareKey));
					server.IKEPreshareKey[sizeof(server.IKEPreshareKey)-1] = '\0';
				}
			}
			else
			{
				strVal = boaGetVar(wp, "IKEPreshareKeyLNS", "");
				if(strVal[0]){
					strncpy(server.IKEPreshareKey, strVal, IPSEC_NAME_LEN);
				}
			}
		}
#endif


		/* check if l2tp server is modified */
		servernum = mib_chain_total(MIB_VPN_SERVER_TBL);
		for (i=0; i<servernum; i++) {
			if (!mib_chain_get(MIB_VPN_SERVER_TBL, i, &pre_server))
				continue;
			if (VPN_L2TP == pre_server.type)
				break;
		}
		if (i < servernum) {//we are to modify l2tp server
			if ((pre_server.authtype != server.authtype) ||
				(pre_server.enctype != server.enctype) ||
				(pre_server.tunnel_auth != server.tunnel_auth) ||
				(pre_server.tunnel_key != server.tunnel_key) ||
				(pre_server.localaddr != server.localaddr) ||
				(pre_server.peeraddr != server.peeraddr))
			{
				printf("l2tp server modified, all l2tpd account should be reenabled.\n");
				mib_chain_update(MIB_VPN_SERVER_TBL, &server, i);
				l2tp_lns_take_effect();
			}
		}
		else {//add l2tp server
			mib_chain_add(MIB_VPN_SERVER_TBL, &server);
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
			l2tpIPSec_LNS_strongswan_take_effect();
#endif
		}

		goto setOK_l2tp;
	}
	/* Add new l2tp account entry */
	if (strAddL2tpAccount[0]) {
		memset(&account, 0, sizeof(MIB_VPN_ACCOUNT_T));
		map = 0;

		account.type = VPN_L2TP;

		strVal = boaGetVar(wp, "s_name", "");
		strcpy(account.name, "1");
		strcat(account.name, strVal);

		strVal = boaGetVar(wp, "s_accout_name", "");
		if(strVal[0])
			strcpy(account.name, strVal);

		strVal = boaGetVar(wp, "tunnelen", "");
		account.enable = strVal[0] - '0';

		for (i=0; i<accountNum; i++)
		{
			if ( !mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount) )
				continue;

			if (VPN_PPTP == tmpAccount.type)//
				continue;

			if (!strcmp(tmpAccount.name, account.name))
			{
				strcpy(tmpBuf, multilang(LANG_L2TP_VPN_ACCOUNT_HAS_ALREADY_EXIST));
				goto setErr_l2tp;
			}

			map |= (1<< tmpAccount.idx);
		}

		strVal = boaGetVar(wp, "s_username", "");
		strcpy(account.username, strVal);

		strVal = boaGetVar(wp, "s_password", "");
		strcpy(account.password, strVal);

		for (i=0; i<MAX_L2TP_NUM; i++) {
			if (!(map & (1<<i))) {
				account.idx = i;
				break;
			}
		}

		intVal = mib_chain_add(MIB_VPN_ACCOUNT_TBL, (void *)&account);
		if (intVal == 0) {
			strcpy(tmpBuf, Tadd_chain_error);
			goto setErr_l2tp;
		}
		else if (intVal == -1) {
			strcpy(tmpBuf, strTableFull);
			goto setErr_l2tp;
		}

		if(account.enable == 1)
			applyL2tpAccount(&account, 1);

		goto setOK_l2tp;
	}

	if (strDelL2tpAccount[0]) {
		unsigned int deleted = 0;

		for (i=accountNum-1; i>=0; i--) {
			mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount);
			if (VPN_PPTP == tmpAccount.type)
				continue;
			snprintf(tmpBuf, 100, "sel%d", tmpAccount.idx);
			strVal = boaGetVar(wp, tmpBuf, "");
			if ( strVal[0] ) {
				deleted++;

				if(tmpAccount.enable == 1)
					applyL2tpAccount(&tmpAccount, 0);
				if(mib_chain_delete(MIB_VPN_ACCOUNT_TBL, i) != 1) {
					strcpy(tmpBuf, Tdelete_chain_error);
					goto setErr_l2tp;
				}
			}
		}

		if (deleted <= 0) {
			strcpy(tmpBuf, multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			goto setErr_l2tp;
		}

		goto setOK_l2tp;
	}

	if (strSaveL2tpAccount[0]) {
		int enaAccount;
		for (i=0; i<accountNum; i++) {
			mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&tmpAccount);
			if (VPN_PPTP == tmpAccount.type)
				continue;
			snprintf(tmpBuf, 100, "en%d", tmpAccount.idx);
			enaAccount = 0;
			strVal = boaGetVar(wp, tmpBuf, "");
			if ( strVal[0] ) {
				enaAccount = 1;
			}

			if (enaAccount == tmpAccount.enable)
				continue;
			else {
				tmpAccount.enable = enaAccount;
				mib_chain_update(MIB_VPN_ACCOUNT_TBL, (void *)&tmpAccount, i);
				if (enaAccount)
					applyL2tpAccount(&tmpAccount, 1);
				else
					applyL2tpAccount(&tmpAccount, 0);
			}
		}

		goto setOK_l2tp;
	}
#endif

	for (i=0; i<l2tpEntryNum; i++) {
		mib_chain_get(MIB_L2TP_TBL, i, (void *)&tmpEntry);
		snprintf(tmpBuf, 100, "submitl2tp%d", tmpEntry.idx);
		strVal = boaGetVar(wp, tmpBuf, "");
#if defined(CONFIG_USER_L2TPD_L2TPD)
		if ( strVal[0] ) {
			if (tmpEntry.conntype != MANUAL) {
				applyL2TP(&tmpEntry, 0, i);		// delete ppp interface
				tmpEntry.vpn_enable = 0;
				if ( !strcmp(strVal, "Connect") )
				{
					tmpEntry.vpn_enable = 1;
					applyL2TP(&tmpEntry, 1, i);	// add	a ppp interface
				}
			}
			else if (tmpEntry.conntype == MANUAL) {
				if ( !strcmp(strVal, "Disconnect") )
				{
					tmpEntry.vpn_enable = 1;
					applyL2TP(&tmpEntry, 3, i);	// disconnect(down) for dial on demand
					tmpEntry.vpn_enable = 0;
				}
				if ( !strcmp(strVal, "Connect") ) {
					tmpEntry.vpn_enable = 1;
					applyL2TP(&tmpEntry, 0, i);    // delete
					applyL2TP(&tmpEntry, 1, i);   	// new
					applyL2TP(&tmpEntry, 2, i);   	// connect(up) for dial on demand
				}
			}
			mib_chain_update(MIB_L2TP_TBL, (void *)&tmpEntry, i);
		}
#elif defined(CONFIG_USER_XL2TPD)
		if ( strVal[0] ) {
			if ( !strcmp(strVal, "Connect") && tmpEntry.conntype != MANUAL) {
				applyL2TP(&tmpEntry, 1, i); // add	a ppp interface
			}
			else if (!strcmp(strVal, "Disconnect") && tmpEntry.conntype != MANUAL) {
				applyL2TP(&tmpEntry, 0, i); 	// delete ppp interface
			}
			else if (tmpEntry.conntype == MANUAL) {
				if ( !strcmp(strVal, "Disconnect") )
					applyL2TP(&tmpEntry, 3, i); // disconnect(down) for dial on demand
				if ( !strcmp(strVal, "Connect") ) {
					applyL2TP(&tmpEntry, 0, i);    // delete
					applyL2TP(&tmpEntry, 1, i); 	// new
					applyL2TP(&tmpEntry, 2, i); 	// connect(up) for dial on demand
				}
			}
		}
#endif
	}

setOK_l2tp:

// Magician: Commit immediately
#ifdef COMMIT_IMMEDIATELY
	Commit();
#endif

#ifndef NO_ACTION
	pid = fork();
	if (pid) {
		waitpid(pid, NULL, 0);
	}
	else if (pid == 0) {
		snprintf(tmpBuf, 100, "%s/%s", _CONFIG_SCRIPT_PATH, _FIREWALL_SCRIPT_PROG);
		execl( tmpBuf, _FIREWALL_SCRIPT_PROG, NULL);
		exit(1);
	}
#endif

	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;

setErr_l2tp:
	ERR_MSG(tmpBuf);
}

int lns_name_list(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#if defined(CONFIG_USER_L2TPD_LNS)
	MIB_VPND_T server;
	int total=0, i=0;

	total = mib_chain_total(MIB_VPN_SERVER_TBL);
	for (i=0 ; i<total ; i++) {
		if (!mib_chain_get(MIB_VPN_SERVER_TBL, i, (void *)&server))
			continue;

		if(server.type != VPN_L2TP)
			continue;

		nBytesSent += boaWrite(wp, "<option value=\"%s\">%s</option>\n", server.name, server.name);
	}
#endif
	return nBytesSent;
}

int l2tpWithIPSecLAC(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
#ifdef CONFIG_CMCC_ENTERPRISE
	nBytesSent += boaWrite(wp,	"<ul class=\"x_form_line\" onmouseover=\"$H('');\" onmouseout=\"$H();\">\n"
								"	<li class=\"x_form_caption\">over IPSec</li>\n"
								"	<li class=\"x_form_input\">\n"
								"		<input type=\"checkbox\" name=\"overipsecLAC\">\n"
								"	</li>\n"
								"</ul>\n"
								"<ul class=\"x_form_line\" onmouseover=\"$H('');\" onmouseout=\"$H();\">\n"
								"	<li class=\"x_form_caption\">IKEPreshareKey</li>\n"
								"	<li class=\"x_form_input\">\n"
								"		<input name=\"IKEPreshareKeyLAC\" type=\"text\" size=\"32\" maxlength=\"256\">\n"
								"	</li>\n"
								"</ul>\n");
#else
	nBytesSent += boaWrite(wp,	"<tr>\n"
								"	<th>over IPSec:</th>\n"
								"	<td><input type=\"checkbox\" name=\"overipsecLAC\"></td>\n"
								"</tr>\n"
								"<tr>\n"
								"	<th>IKEPreshareKey:</th>\n"
								"	<td><input name=\"IKEPreshareKeyLAC\" type=\"text\" size=\"32\" maxlength=\"256\"></td>\n"
								"</tr>\n");
#endif
#endif
	return nBytesSent;
}

int l2tpWithIPSecLNS(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
#ifdef CONFIG_CMCC_ENTERPRISE
	nBytesSent += boaWrite(wp,	"<ul class=\"x_form_line\" onmouseover=\"$H('');\" onmouseout=\"$H();\">\n"
								"	<li class=\"x_form_caption\">over IPSec</li>\n"
								"	<li class=\"x_form_input\">\n"
								"		<input type=\"checkbox\" name=\"overipsecLNS\">\n"
								"	</li>\n"
								"</ul>\n"
								"<ul class=\"x_form_line\" onmouseover=\"$H('');\" onmouseout=\"$H();\">\n"
								"	<li class=\"x_form_caption\">IKEPreshareKey</li>\n"
								"	<li class=\"x_form_input\">\n"
								"		<input name=\"IKEPreshareKeyLNS\" type=\"text\" size=\"32\" maxlength=\"256\">\n"
								"	</li>\n"
								"</ul>\n");
#else
	nBytesSent += boaWrite(wp,	"<tr>\n"
								"	<th>over IPSec:</th>\n"
								"	<td><input type=\"checkbox\" name=\"overipsecLNS\"></td>\n"
								"</tr>\n"
								"<tr>\n"
								"	<th>IKEPreshareKey:</th>\n"
								"	<td><input name=\"IKEPreshareKeyLNS\" type=\"text\" size=\"32\" maxlength=\"256\"></td>\n"
								"</tr>\n");
#endif
#endif

	return nBytesSent;
}

int l2tpWithIPSecLACTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
	nBytesSent += boaWrite(wp,	"<th align=center width=\"5%\">overIPSec</th>\n");
#endif

	return nBytesSent;
}

int l2tpWuiList(int eid, request * wp, int argc, char **argv)
{
	MIB_L2TP_T Entry;
	unsigned int entryNum, i;
	int l2tpEnable, l2tp_phase=0;
	char ifname[10], l2tp_status[20], devname[10], buff[256];
	char *state[3]={"Disconnected", "Connecting", "Connected"};
	FILE *fp;
	struct flock fl;
	int fd;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ], web_ifname[15], action_str[15];
	int action_int;

	mib_get_s(MIB_L2TP_ENABLE, (void *)&l2tpEnable, sizeof(l2tpEnable));

	entryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype == CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		snprintf(ifname, 10, "l2tp%d", Entry.idx);
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));

		l2tp_phase = 0;

		// file locking
		fd = open(L2TP_CONF, O_RDWR);
		if (fd != -1) {
			fl.l_type = F_RDLCK;
			fl.l_whence = SEEK_SET;
			fl.l_start = 0;
			fl.l_len = 0;
			fl.l_pid = getpid();
			if (fcntl(fd, F_SETLKW, &fl) == -1) {
				printf("l2tp read lock failed\n");
				close(fd);
				fd = -1;
			}
		}

		if (-1 != fd) {
			if (!(fp=fopen(L2TP_CONF, "r")))
				printf("%s not exists.\n", L2TP_CONF);
			else {
				fgets(buff, sizeof(buff), fp);
				while ( fgets(buff, sizeof(buff), fp) != NULL ) {
					//"if", "dev", "uptime", "totaluptime", "status");
					if(sscanf(buff, "%s%*s%*s%*s%s\n", devname, l2tp_status) != 2) {
						printf("Unsuported l2tp configuration format\n");
						break;
					}
					else {
						// Mason Yu
						//printf("ifname=%s, devname=%s, l2tp_status=%s\n", ifname, devname, l2tp_status);
						if (!strcmp(dev_ifname, devname)) {
							if (!strncmp(l2tp_status, "session_establish", strlen("session_establish")))
								l2tp_phase = 2;
							else if (!strncmp(l2tp_status, "dead", strlen("dead")))
								l2tp_phase = 0;
							else
								l2tp_phase = 1;
							break;
						}
					}
				}
				fclose(fp);
			}
		}

		// file unlocking
		if (fd != -1) {
			fl.l_type = F_UNLCK;
			if (fcntl(fd, F_SETLK, &fl) == -1)
				printf("l2tp read unlock failed\n");
			close(fd);
		}

		//snprintf(web_ifname, 15, "l2tp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_l2tp%d", dev_ifname, Entry.idx);

#if defined(CONFIG_USER_L2TPD_L2TPD)
		//if (Entry.conntype == MANUAL) {
			if( 2 == l2tp_phase)
				//snprintf(action_str, 15, "Disconnect");
				action_int =LANG_DISCONNECT;
			else
				//snprintf(action_str, 15, "Connect");
				action_int =LANG_CONNECT;
		//}
		//else {
		//	if( 2 == l2tp_phase)
		//		snprintf(action_str, 15, "Disable");
		//	else
		//		snprintf(action_str, 15, "Enable");
		//}
#elif defined(CONFIG_USER_XL2TPD)
			struct in_addr inAddr;
			if (getInAddr(dev_ifname, IP_ADDR, (void *)&inAddr) == 1)
				action_int = LANG_DISCONNECT;
			else
				action_int = LANG_CONNECT;
#endif

		if ((1 == l2tp_phase) || (0 == l2tpEnable)) {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%d</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
				  "<td align=center width=\"5%%\">%s</td>\n"
#endif
				  "<td align=center width=\"8%%\">%s</td>\n"
				"</tr>",
				Entry.idx,
//#ifdef CONFIG_USER_L2TPD_LNS
#if 1
				strValToASP(Entry.name),
#else
				web_ifname,
#endif
				strValToASP(Entry.server),
				multilang(Entry.tunnel_auth ? LANG_CHALLENGE : LANG_NONE),
				vpn_auth[Entry.authtype], Entry.mtu,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF), 
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
				(Entry.overIPSec ? "Yes" : "No"),
#endif
				state[l2tp_phase]);
		}
		else {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
				  "<td align=center width=\"5%%\">%d</td>\n"
				  "<td align=center width=\"5%%\">%s</td>\n"
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
				  "<td align=center width=\"5%%\">%s</td>\n"
#endif
				  //"<td align=center width=\"8%%\">%s ")
				  "<td align=center width=\"8%%\"> "
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
				"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\"></td>\n"
#else
				"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"return on_submit(this)\"></td>\n"
#endif
				"</tr>",
				Entry.idx,
//#ifdef CONFIG_USER_L2TPD_LNS
#if 1
				strValToASP(Entry.name),
#else
				web_ifname,
#endif
				strValToASP(Entry.server),
				multilang(Entry.tunnel_auth ? LANG_CHALLENGE : LANG_NONE),
				vpn_auth[Entry.authtype], Entry.mtu,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF),
#if defined(CONFIG_USER_XL2TPD) && defined(CONFIG_USER_STRONGSWAN)
				(Entry.overIPSec ? "Yes" : "No"),
#endif
				//state[l2tp_phase],
				ifname,
				//multilang((2 == l2tp_phase) ? "Disconnect" : "Connect"), ifname);
				multilang(action_int), ifname);
		}
	}
	return nBytesSent;
}

int l2tpGdbusList(int eid, request * wp, int argc, char **argv)
{
	MIB_L2TP_T Entry;
	unsigned int entryNum, i;
	int l2tpEnable, l2tp_phase=0;
	char ifname[10], l2tp_status[20], devname[10], buff[256];
	char *state[3]={"Disconnected", "Connecting", "Connected"};
	FILE *fp;
	struct flock fl;
	int fd;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ], web_ifname[15], action_str[15];
	int action_int;

	mib_get_s(MIB_L2TP_ENABLE, (void *)&l2tpEnable, sizeof(l2tpEnable));

	entryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		snprintf(ifname, 10, "l2tp%d", Entry.idx);
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));

		l2tp_phase = 0;

		// file locking
		fd = open(L2TP_CONF, O_RDWR);
		if (fd != -1) {
			fl.l_type = F_RDLCK;
			fl.l_whence = SEEK_SET;
			fl.l_start = 0;
			fl.l_len = 0;
			fl.l_pid = getpid();
			if (fcntl(fd, F_SETLKW, &fl) == -1) {
				printf("l2tp read lock failed\n");
				close(fd);
				fd = -1;
			}
		}

		if (-1 != fd) {
			if (!(fp=fopen(L2TP_CONF, "r")))
				printf("%s not exists.\n", L2TP_CONF);
			else {
				fgets(buff, sizeof(buff), fp);
				while ( fgets(buff, sizeof(buff), fp) != NULL ) {
					//"if", "dev", "uptime", "totaluptime", "status");
					if(sscanf(buff, "%s%*s%*s%*s%s\n", devname, l2tp_status) != 2) {
						printf("Unsuported l2tp configuration format\n");
						break;
					}
					else {
						// Mason Yu
						//printf("ifname=%s, devname=%s, l2tp_status=%s\n", ifname, devname, l2tp_status);
						if (!strcmp(dev_ifname, devname)) {
							if (!strncmp(l2tp_status, "session_establish", strlen("session_establish")))
								l2tp_phase = 2;
							else if (!strncmp(l2tp_status, "dead", strlen("dead")))
								l2tp_phase = 0;
							else
								l2tp_phase = 1;
							break;
						}
					}
				}
				fclose(fp);
			}
		}

		// file unlocking
		if (fd != -1) {
			fl.l_type = F_UNLCK;
			if (fcntl(fd, F_SETLK, &fl) == -1)
				printf("l2tp read unlock failed\n");
			close(fd);
		}

		//snprintf(web_ifname, 15, "l2tp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_l2tp%d", dev_ifname, Entry.idx);

		//if (Entry.conntype == MANUAL) {
			if( 2 == l2tp_phase)
				//snprintf(action_str, 15, "Disconnect");
				action_int =LANG_DISCONNECT;
			else
				//snprintf(action_str, 15, "Connect");
				action_int =LANG_CONNECT;
		//}
		//else {
		//	if( 2 == l2tp_phase)
		//		snprintf(action_str, 15, "Disable");
		//	else
		//		snprintf(action_str, 15, "Enable");
		//}

		if ((1 == l2tp_phase) || (0 == l2tpEnable)) {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"</tr>",
				Entry.idx,
#ifdef CONFIG_USER_L2TPD_LNS
				Entry.name,
#else
				web_ifname,
#endif
				Entry.server,
				multilang(Entry.tunnel_auth ? LANG_CHALLENGE : LANG_NONE),
				vpn_auth[Entry.authtype], Entry.mtu,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF), 
				(Entry.vpn_mode==VPN_MODE_RANDOM)?"Random":"Steady",
				Entry.priority,
				Entry.idletime,
				(Entry.attach_mode==ATTACH_MODE_ALL) ? "DIP + SMAC" : ((Entry.attach_mode==ATTACH_MODE_DIP) ? "DIP" : ((Entry.attach_mode==ATTACH_MODE_SMAC) ? "SMAC" : "NONE")),
				state[l2tp_phase]);
		}
		else {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%d</td>\n"
				  "<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				  "<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"</tr>",
				Entry.idx,
#ifdef CONFIG_USER_L2TPD_LNS
				Entry.name,
#else
				web_ifname,
#endif
				Entry.server,
				multilang(Entry.tunnel_auth ? LANG_CHALLENGE : LANG_NONE),
				vpn_auth[Entry.authtype], Entry.mtu,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF),
				(Entry.vpn_mode==VPN_MODE_RANDOM)?"Random":"Steady",
				Entry.priority,
				Entry.idletime,
				(Entry.attach_mode==ATTACH_MODE_ALL) ? "DIP + SMAC" : ((Entry.attach_mode==ATTACH_MODE_DIP) ? "DIP" : ((Entry.attach_mode==ATTACH_MODE_SMAC) ? "SMAC" : "NONE")),
				state[l2tp_phase]
				);
		}
	}
	return nBytesSent;
}

#ifdef VPN_MULTIPLE_RULES_BY_FILE
int l2tpGdbusAttachList(int eid, request * wp, int argc, char **argv)
{
	MIB_L2TP_T Entry;
	unsigned int entryNum = 0, i = 0, j = 0, priority = 0, rule_mode = 0, l2tp_rule_index = 0;
	int l2tpEnable = 0;
	char vpn_l2tp_file_path[128] = {0}, tmp_tunnel_name[64] = {0}, line_buf[128] = {0}, match_rule[64] = {0}, tmp_attach_mode = 0;
	FILE *fp_file = NULL;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ] = {0}, web_ifname[64] = {0};
	char tmp_attach_pattern[100] = {0}, attach_pattern[MAX_DOMAINS_LENGTH] = {0}, *attach_pattern_ptr = NULL;
	//char ip_addr_string[16] = {0}; // only used for IPv4

	mib_get_s(MIB_L2TP_ENABLE, (void *)&l2tpEnable, sizeof(l2tpEnable));

	entryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));
		snprintf(web_ifname, sizeof(web_ifname), "%s_l2tp%d", dev_ifname, Entry.idx);

		attach_pattern_ptr = &attach_pattern[0];
		snprintf(vpn_l2tp_file_path, sizeof(vpn_l2tp_file_path), "%s%s", VPN_L2TP_RULE_FILE, Entry.tunnelName);

		fp_file = fopen(vpn_l2tp_file_path, "r");
		if (fp_file == NULL)
		{
			printf("%s: Open file = %s failed !!!\n", __FUNCTION__, vpn_l2tp_file_path);
		}
		else
		{
			while (fgets(line_buf, sizeof(line_buf), fp_file) != NULL)
			{
				//fprintf(fp, "%s %d %d %d %d %d %d %d %d %s\n", vpn_tunnel_info->tunnelName, static_set, i, priority, attach_mode, rule_mode, reserve_idx, pkt_cnt, pkt_pass_lasttime, match_rule);
				if (sscanf(line_buf, "%s %*d %d %d %d %d %*d %*d %*d %s", &tmp_tunnel_name, &l2tp_rule_index, &priority, &tmp_attach_mode, &rule_mode,  &match_rule) != 6)
					continue;

				if(!strcmp(tmp_tunnel_name, Entry.tunnelName)) {
					//DIP case
					if(Entry.attach_mode == ATTACH_MODE_DIP) {
						if(match_rule[0] != '\0' && (rule_mode == ATTACH_RULE_MODE_SINGLE_DIP || rule_mode ==  ATTACH_RULE_MODE_DIP_RANGE|| rule_mode == ATTACH_RULE_MODE_DIP_RANGE_SUBNET || rule_mode == ATTACH_RULE_MODE_DOMAIN)) {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
						//SMAC case
					} else if (Entry.attach_mode == ATTACH_MODE_SMAC) {
						if(match_rule[0] != '\0' && (rule_mode == ATTACH_RULE_MODE_SMAC)) {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
					}
					//DIP + SMAC case
					else if (Entry.attach_mode == ATTACH_MODE_ALL)
					{
						if(match_rule[0] != '\0') {
							snprintf(tmp_attach_pattern, 100, "%s;", match_rule);
							sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
							attach_pattern_ptr += strlen(tmp_attach_pattern);
						}
					}
				}
			}
			if (fp_file)
			{
				fclose(fp_file);
				fp_file = NULL;
			}
		}

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"30%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
#ifdef CONFIG_USER_L2TPD_LNS
			strValToASP(Entry.name),
#else
			web_ifname,
#endif
			strValToASP(attach_pattern)
			);
		memset(attach_pattern, 0, sizeof(attach_pattern));
	}
	return nBytesSent;

}
#else
int l2tpGdbusAttachList(int eid, request * wp, int argc, char **argv)
{
	MIB_L2TP_T Entry;
	MIB_CE_L2TP_ROUTE_T routeEntry;
	unsigned int entryNum, routentryNum, i, j;
	int l2tpEnable = 0;
	char devname[10];
	char *state[3]={"Disconnected", "Connecting", "Connected"};
	FILE *fp;
	int nBytesSent=0;
	char dev_ifname[IFNAMSIZ], web_ifname[15];
	char tmp_attach_pattern[100], attach_pattern[500], *attach_pattern_ptr;
	char ip_addr_string[16] = {0}; // only used for IPv4

	mib_get_s(MIB_L2TP_ENABLE, (void *)&l2tpEnable, sizeof(l2tpEnable));

	entryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if(Entry.conntype != CONNECT_ON_DEMAND_PKT_COUNT)
			continue;

		// Mason Yu. Add VPN ifIndex
		ifGetName(Entry.ifIndex, dev_ifname, sizeof(dev_ifname));
		//snprintf(web_ifname, 15, "l2tp%d(%s)", Entry.idx, dev_ifname);
		snprintf(web_ifname, 15, "%s_l2tp%d", dev_ifname, Entry.idx);

		routentryNum = mib_chain_total(MIB_L2TP_ROUTE_TBL);
		attach_pattern_ptr = &attach_pattern[0];
		for (j=0; j<routentryNum; j++)
		{
			if (!mib_chain_get(MIB_L2TP_ROUTE_TBL, j, (void *)&routeEntry))
			{
				boaError(wp, 400, "Get chain record error!\n");
				return -1;
			}
			
			if(!strcmp(routeEntry.tunnelName, Entry.tunnelName)) {
				if(Entry.attach_mode == ATTACH_MODE_DIP) {
					if(routeEntry.url[0] != '\0') {
						snprintf(tmp_attach_pattern, 100, "%s;", routeEntry.url);
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					} else if(routeEntry.ipv4_src_start && routeEntry.ipv4_src_end) {
						if (routeEntry.ipv4_src_start == routeEntry.ipv4_src_end)
							snprintf(tmp_attach_pattern, 100, "%s;", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
						else
						{
							snprintf(ip_addr_string, sizeof(ip_addr_string), "%s", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
							snprintf(tmp_attach_pattern, 100, "%s~%s;", ip_addr_string, inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_end)));
						}
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}					
				} else if (Entry.attach_mode == ATTACH_MODE_SMAC) {
					snprintf(tmp_attach_pattern, 100, "%02X:%02X:%02X:%02X:%02X:%02X;", routeEntry.sMAC[0], routeEntry.sMAC[1], routeEntry.sMAC[2]
																						, routeEntry.sMAC[3], routeEntry.sMAC[4], routeEntry.sMAC[5]);
					sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
					attach_pattern_ptr += strlen(tmp_attach_pattern);
				}
#if 1
				else if (Entry.attach_mode == ATTACH_MODE_ALL)
				{
					//DIP case
					if(routeEntry.url[0] != '\0') {
						snprintf(tmp_attach_pattern, 100, "%s;", routeEntry.url);
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					} else if(routeEntry.ipv4_src_start && routeEntry.ipv4_src_end) {
						if (routeEntry.ipv4_src_start == routeEntry.ipv4_src_end)
							snprintf(tmp_attach_pattern, 100, "%s;", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
						else
						{
							snprintf(ip_addr_string, sizeof(ip_addr_string), "%s", inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_start)));
							snprintf(tmp_attach_pattern, 100, "%s~%s;", ip_addr_string, inet_ntoa(*((struct in_addr*)&routeEntry.ipv4_src_end)));
						}
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}
					//SMAC case
					if (isValidMacAddr(routeEntry.sMAC)) {
						snprintf(tmp_attach_pattern, 100, "%02X:%02X:%02X:%02X:%02X:%02X;", routeEntry.sMAC[0], routeEntry.sMAC[1], routeEntry.sMAC[2]
								, routeEntry.sMAC[3], routeEntry.sMAC[4], routeEntry.sMAC[5]);
						sprintf(attach_pattern_ptr, "%s", tmp_attach_pattern);
						attach_pattern_ptr += strlen(tmp_attach_pattern);
					}
				}
#endif
			}
		}

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"30%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
#ifdef CONFIG_USER_L2TPD_LNS
			strValToASP(Entry.name),
#else
			web_ifname,
#endif
			strValToASP(attach_pattern)
			);
			memset(attach_pattern, 0, sizeof(attach_pattern));
	}
	return nBytesSent;
}
#endif

#ifdef CONFIG_USER_L2TPD_LNS
int l2tpServerList(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	MIB_VPN_ACCOUNT_T Entry;
	unsigned int entryNum, i;

	entryNum = mib_chain_total(MIB_VPN_ACCOUNT_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_VPN_ACCOUNT_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		if (VPN_PPTP == Entry.type)
			continue;

		nBytesSent += boaWrite(wp, "<tr>"
			"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"sel%d\" value=1></td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"en%d\" %s value=1></td>\n"
			"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"<td align=center width=\"8%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
			"</tr>",
			Entry.idx,
			Entry.name, Entry.idx, Entry.enable?"checked":"",
			Entry.username, Entry.password);
	}
	return nBytesSent;
}
#endif
#endif //end of CONFIG_USER_L2TPD_L2TPD

#ifdef CONFIG_XFRM
#define	CONFIG_DIR	"/var/config"
#define IPSECCERT_FNAME	CONFIG_DIR"/cert.pem"
#define IPSECKEY_FNAME	CONFIG_DIR"/privKey.pem"

#define UPLOAD_MSG(url) { \
	boaHeader(wp); \
	boaWrite(wp, "<body><blockquote><h4>Upload a file successfully!" \
                "<form><input type=button value=\"  OK  \" OnClick=window.location.replace(\"%s\")></form></blockquote></body>", url);\
	boaFooter(wp); \
	boaDone(wp, 200); \
}

//copy from fmmgmt.c
//find the start and end of the upload file.
FILE *uploadGetCertFile(request *wp, unsigned int *startPos, unsigned *endPos)
{
	FILE *fp=NULL;
	struct stat statbuf;
	unsigned char *buf;
	int c;
	char boundary[80];


	if (wp->method == M_POST)
	{
		int i;

		if(fstat(wp->post_data_fd, &statbuf) != 0)
			printf("fstat failed: %s %d\n", __func__, __LINE__);
		lseek(wp->post_data_fd, 0, SEEK_SET);

		printf("file size=%ld\n", statbuf.st_size);
		fp=fopen(wp->post_file_name, "rb");
		if(fp==NULL) goto error_without_close;

		memset(boundary, 0, sizeof(boundary));
		if( fgets(boundary, 80, fp)==NULL ) goto error;
		if( boundary[0]!='-' || boundary[1]!='-') goto error;

		i= strlen( boundary ) - 1;
		while( boundary[i]=='\r' || boundary[i]=='\n' )
		{
			boundary[i]='\0';
			i--;
		}
		printf( "boundary=%s\n", boundary );
	}
	else goto error_without_close;

   	//printf("_uploadGet\n");
	do
	{
		if(feof(fp))
		{
			printf("Cannot find start of file\n");
			goto error;
		}
		c= fgetc(fp);
		if (c!=0xd)
			continue;
		c= fgetc(fp);
		if (c!=0xa)
			continue;
		c= fgetc(fp);
		if (c!=0xd)
			continue;
		c= fgetc(fp);
		if (c!=0xa)
			continue;
		break;
	}while(1);
	(*startPos)=ftell(fp);

	if(fseek(fp,statbuf.st_size-0x200,SEEK_SET)<0)
		goto error;

	do
	{
		if(feof(fp))
		{
			printf("Cannot find end of file\n");
			goto error;
		}
		c= fgetc(fp);
		if (c!=0xd)
			continue;
		c= fgetc(fp);
		if (c!=0xa)
			continue;

		{
			int i, blen;

			blen= strlen( boundary );
			for( i=0; i<blen; i++)
			{
				c= fgetc(fp);
				//printf("%c(%u)", c, c);
				if (c!=boundary[i])
				{
					ungetc( c, fp );
					break;
				}
			}
			//printf("\r\n");
			if( i!=blen ) continue;
		}

		break;
	}while(1);
	(*endPos)=ftell(fp)-strlen(boundary)-2;

	return fp;
error:
        fclose(fp);
error_without_close:
   	return NULL;
}

#ifdef CONFIG_USER_STRONGSWAN
#include <pthread.h>
#define CONFIG_SWAN_DIR         "/var/config"
#define CONFIG_SWAN_KEY_DIR     CONFIG_SWAN_DIR"/ca.pem"
#define CONFIG_SWAN_CA_DIR	    CONFIG_SWAN_DIR"/ca.cert.pem"
#define IPSECCERT_SWAN_FNAME	"/var/swanctl/x509ca/cacert.pem"
#define IPSECKEY_SWAN_FNAME	    "/var/swanctl/private/ca.pem"

void formIPSecSwanCert(request * wp, char *path, char *query)
{
    char *strData;
    char tmpBuf[100];
    FILE *fp=NULL,*fp_input;
    unsigned char *buf = NULL;
    unsigned int startPos,endPos,nLen,nRead;
    if ((fp = uploadGetCertFile(wp, &startPos, &endPos)) == NULL)
    {
        strcpy(tmpBuf, "Upload error!");
        goto setErr_ipseccert;
    }

    nLen = endPos - startPos;
    //printf("filesize is %d\n", nLen);
    buf = malloc(nLen+1);
    if (!buf)
    {
        strcpy(tmpBuf, "Malloc failed!");
        goto setErr_ipseccert;
    }

    fseek(fp, startPos, SEEK_SET);
    nRead = fread((void *)buf, 1, nLen, fp);
    buf[nRead]=0;
    if (nRead != nLen)
        printf("Read %d bytes, expect %d bytes\n", nRead, nLen);

    //printf("write to %d bytes from %08x\n", nLen, buf);

    fp_input=fopen(CONFIG_SWAN_CA_DIR,"w");
    if (!fp_input)
    {
        strcpy(tmpBuf, "create cert file fail!");
        goto setErr_ipseccert;
    }

    fprintf(fp_input,buf);
    printf("create file %s\n", CONFIG_SWAN_CA_DIR);
    free(buf);
    fclose(fp_input);
	fclose(fp);

    strData = boaGetVar(wp, "submit-url", "/ipsec_swan.asp");
    UPLOAD_MSG(strData);// display reconnect msg to remote
    return;

setErr_ipseccert:
	if(fp) fclose(fp);
	if(buf) free(buf);
    ERR_MSG(tmpBuf);
}

void formIPSecSwanKey(request * wp, char *path, char *query)
{
    char *strData;
    char tmpBuf[100];
    FILE *fp=NULL,*fp_input;
    unsigned char *buf = NULL;
    unsigned int startPos,endPos,nLen,nRead;
    if ((fp = uploadGetCertFile(wp, &startPos, &endPos)) == NULL)
    {
        strcpy(tmpBuf, "Upload error!");
        goto setErr_ipseckey;
    }

    nLen = endPos - startPos;
    //printf("filesize is %d\n", nLen);
    buf = malloc(nLen+1);
    if (!buf)
    {
        strcpy(tmpBuf, "Malloc failed!");
        goto setErr_ipseckey;
    }

    fseek(fp, startPos, SEEK_SET);
    nRead = fread((void *)buf, 1, nLen, fp);
    buf[nRead]=0;
    if (nRead != nLen)
        printf("Read %d bytes, expect %d bytes\n", nRead, nLen);

    //printf("write to %d bytes from %08x\n", nLen, buf);

    fp_input=fopen(CONFIG_SWAN_KEY_DIR,"w");
    if (!fp_input)
    {
        strcpy(tmpBuf, "create key file fail!");
        goto setErr_ipseckey;
    }
    fprintf(fp_input,buf);
    printf("create file %s\n", CONFIG_SWAN_KEY_DIR);
    free(buf);
    fclose(fp_input);
	fclose(fp);

    strData = boaGetVar(wp, "submit-url", "/ipsec_swan.asp");
    UPLOAD_MSG(strData);// display reconnect msg to remote
    return;

setErr_ipseckey:
	if(fp) fclose(fp);
	if(buf) free(buf);
    ERR_MSG(tmpBuf);
}

void formIPSecSwanGenCert(request * wp, char *path, char *query)
{

	char *strVal = NULL;
	char *submitUrl = NULL;
	char tmpcmd[256];
	char CountryCA[32];
	char OrganizationCA[32];

	strVal = boaGetVar(wp, "Country", "");
	if(strVal[0]){
		memset(CountryCA, 0, sizeof(CountryCA));
		strncpy(CountryCA, strVal, sizeof(CountryCA) -1);
	}

	strVal = boaGetVar(wp, "Organization", "");
	if(strVal[0]){
		memset(OrganizationCA, 0, sizeof(OrganizationCA));
		strncpy(OrganizationCA, strVal, sizeof(OrganizationCA) -1);
	}

	system("cp -f /var/config/ca.pem /var/swanctl/private");
	system("cp -f /var/config/ca.cert.pem /var/swanctl/x509ca");

	//first generate local.priv.pem,then use local.priv.pem to generate local.cacert.pem
	system("rm -f /var/swanctl/private/local.priv.pem");
	system("rm -f /var/swanctl/x509/local.cacert.pem");
	system("ipsec pki --gen --outform pem > /var/swanctl/private/local.priv.pem");
	sprintf(tmpcmd,"ipsec pki --pub --in /var/swanctl/private/local.priv.pem | ipsec pki --issue --cacert /var/config/ca.cert.pem --cakey /var/config/ca.pem --dn \"C=%s, O=%s, CN=client\" --outform pem > /var/swanctl/x509/local.cacert.pem", CountryCA, OrganizationCA);
	system(tmpcmd);

	ipsec_strongswan_take_effect();
	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;
}
static void _fillIPsecEntryInfo(request * wp, MIB_IPSEC_SWAN_Tp pEntry)
{
	char *strVal;

	strVal = boaGetVar(wp, "Enable", "");
	if(strVal[0]){
		pEntry->Enable = 1;
	}
	else{
		pEntry->Enable = 0;
	}

	strVal = boaGetVar(wp, "IPSecType", "");
	if(strVal[0]){
		pEntry->IPSecType = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "RemoteSubnet", "");
	if(strVal[0]){
		strncpy(pEntry->RemoteSubnet, strVal, IPSEC_SUBNET_CNT_MAX*IPSEC_SUBNET_LEN -1);
	}

	strVal = boaGetVar(wp, "LocalSubnet", "");
	if(strVal[0]){
		strncpy(pEntry->LocalSubnet, strVal, IPSEC_SUBNET_CNT_MAX*IPSEC_SUBNET_LEN -1);
	}

	strVal = boaGetVar(wp, "RemoteIP", "");
	if(strVal[0]){
		strncpy(pEntry->RemoteIP, strVal, IPSEC_IP_LEN -1);
	}

	strVal = boaGetVar(wp, "RemoteDomain", "");
	if(strVal[0]){
		strncpy(pEntry->RemoteDomain, strVal, IPSEC_NAME_LEN -1);
	}

	strVal = boaGetVar(wp, "IPSecOutInterface", "");
	if(strVal[0]){
		pEntry->IPSecOutInterface = atoi(strVal);
	}

	strVal = boaGetVar(wp, "IPSecEncapsulationMode", "");
	if(strVal[0]){
		pEntry->IPSecEncapsulationMode = strVal[0]-'0';
	}

	//IKE Phase 1
	strVal = boaGetVar(wp, "IKEVersion", "");
	if(strVal[0]){
		pEntry->IKEVersion = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "ExchangeMode", "");
	if(strVal[0]){
		pEntry->ExchangeMode = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKEAuthenticationAlgorithm", "");
	if(strVal[0]){
		pEntry->IKEAuthenticationAlgorithm = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKEAuthenticationMethod", "");
	if(strVal[0]){
		pEntry->IKEAuthenticationMethod = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKEEncryptionAlgorithm", "");
	if(strVal[0]){
		pEntry->IKEEncryptionAlgorithm = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKEDHGroup", "");
	if(strVal[0]){
		pEntry->IKEDHGroup = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKEIDType", "");
	if(strVal[0]){
		pEntry->IKEIDType = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IKELocalName", "");
	if(strVal[0]){
		strncpy(pEntry->IKELocalName, strVal, IPSEC_NAME_LEN -1);
	}

	strVal = boaGetVar(wp, "IKERemoteName", "");
	if(strVal[0]){
		strncpy(pEntry->IKERemoteName, strVal, IPSEC_NAME_LEN -1);
	}

	strVal = boaGetVar(wp, "IKEPreshareKey", "");
	if(strVal[0]){
		strncpy(pEntry->IKEPreshareKey, strVal, IPSEC_NAME_LEN);
	}

	strVal = boaGetVar(wp, "IKESAPeriod", "");
	if(strVal[0]){
		pEntry->IKESAPeriod = atoi(strVal);
	}

	//IKE Phase 2
	strVal = boaGetVar(wp, "IPSecTransform", "");
	if(strVal[0]){
		pEntry->IPSecTransform = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "ESPAuthenticationAlgorithm", "");
	if(strVal[0]){
		pEntry->ESPAuthenticationAlgorithm = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "ESPEncryptionAlgorithm", "");
	if(strVal[0]){
		pEntry->ESPEncryptionAlgorithm = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "AHAuthenticationAlgorithm", "");
	if(strVal[0]){
		pEntry->AHAuthenticationAlgorithm = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IPSecPFS", "");
	if(strVal[0]){
		pEntry->IPSecPFS = strVal[0]-'0';
	}

	strVal = boaGetVar(wp, "IPSecSATimePeriod", "");
	if(strVal[0]){
		pEntry->IPSecSATimePeriod = atoi(strVal);
	}

	strVal = boaGetVar(wp, "IPSecSATrafficPeriod", "");
	if(strVal[0]){
		pEntry->IPSecSATrafficPeriod = atoi(strVal);
	}

	//DPD
	strVal = boaGetVar(wp, "DPDEnable", "");
	if(strVal[0]){
		pEntry->DPDEnable = 1;
	}
	else{
		pEntry->DPDEnable = 0;
	}

	strVal = boaGetVar(wp, "DPDThreshold", "");
	if(strVal[0]){
		pEntry->DPDThreshold = atoi(strVal);
	}

	strVal = boaGetVar(wp, "DPDRetry", "");
	if(strVal[0]){
		pEntry->DPDRetry = atoi(strVal);
	}

	pEntry->ConnectionStatus = IPSEC_CONN_STATUS_DISCONNECTED;

	return;
}

void formIPsecStrongswan(request * wp, char *path, char *query)
{
	char *strVal;
	char *oprate;
	char *submitUrl;
	int negoType = 0, intVal;
	long netmask;
	char tmpBuf[100];
	struct in_addr ipAddr;
	int i, index, entryNum;
	MIB_IPSEC_SWAN_T entry;
    int found = 0;

	oprate = boaGetVar(wp, "OperatorStyle", "");
	memset(&entry, 0, sizeof(MIB_IPSEC_SWAN_T));

	strVal = boaGetVar(wp, "entrys", "");
	index = atoi(strVal);

	if(0 == strcmp(oprate, "add")){
		_fillIPsecEntryInfo(wp, &entry);
		mib_chain_add(MIB_IPSEC_SWAN_TBL, (void *)&entry);
		goto setOK_IPsec;
	}
	else if(0 == strcmp(oprate, "modify")){
		if(index >= MAX_IPSEC_NUM) goto setErr_IPsec;
		_fillIPsecEntryInfo(wp, &entry);
		mib_chain_update(MIB_IPSEC_SWAN_TBL, &entry, index);
		goto setOK_IPsec;
	}
	else if(0 == strcmp(oprate, "delete")){
		if(index >= MAX_IPSEC_NUM) goto setErr_IPsec;
		if(mib_chain_delete(MIB_IPSEC_SWAN_TBL, index) != 1) {
			strcpy(tmpBuf, Tdelete_chain_error);
			goto setErr_IPsec;
		}
		goto setOK_IPsec;
	}

setOK_IPsec:

	ipsec_strongswan_take_effect();

// Magician: Commit immediately
#ifdef COMMIT_IMMEDIATELY
	Commit();
#endif

	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;

setErr_IPsec:
	ERR_MSG(tmpBuf);
}

int ipsecSwanConfList(int eid, request * wp, int argc, char **argv){
	int i, entryNum;

	entryNum = mib_chain_total(MIB_IPSEC_SWAN_TBL);

	boaWrite(wp, "<option value=\"999\" selected>Add IPSec VPN</option>\n");

	for (i=0; i<entryNum; i++){
		boaWrite(wp, "<option value=\"%d\">entry_%d</option>\n", i, i);
	}

	return 0;
}

int ipsecSwanWanList(int eid, request * wp, int argc, char **argv){
	int i, entryNum;
	char wanname[MAX_WAN_NAME_LEN];
	MIB_CE_ATM_VC_T entry;

	entryNum = mib_chain_total(MIB_ATM_VC_TBL);

	for(i = 0; i < entryNum; i++){
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry)){
			continue;
		}

		getWanName(&entry, wanname);

		boaWrite(wp, "<option value=\"%d\" %s>%s</option>\n", entry.ifIndex, entry.dgw?"selected":"", wanname);
	}

	return 0;
}

#define _PTS			", new it(\"%s\", \"%s\")"
#define _PTI			", new it(\"%s\", %d)"
#define _PME(name)		#name, entry.name
int ipsecSwanConfDetail(int eid, request * wp, int argc, char **argv){
	MIB_IPSEC_SWAN_T entry;
	int i, entryNum;

	//update status first
	update_ipsec_swan_status();

	entryNum = mib_chain_total(MIB_IPSEC_SWAN_TBL);

	for(i = 0; i < entryNum; i++){
		if (!mib_chain_get(MIB_IPSEC_SWAN_TBL, i, (void *)&entry)){
			goto end;
		}

		boaWrite(wp, "push(new it_nr(\"entry_%d\""\
				_PTI _PTI _PTS _PTS\
				_PTS _PTS _PTI \
				_PTI _PTI _PTI _PTI \
				_PTI _PTI _PTI \
				_PTI _PTS _PTS _PTS\
				_PTI _PTI _PTI \
				_PTI _PTI _PTI \
				_PTI _PTI _PTI \
				_PTI _PTI _PTI \
				"));\n",
				i, _PME(Enable),_PME(IPSecType),_PME(RemoteSubnet),_PME(LocalSubnet),
				_PME(RemoteIP),_PME(RemoteDomain),_PME(IPSecOutInterface),
				_PME(IPSecEncapsulationMode),_PME(IKEVersion),_PME(ExchangeMode),_PME(IKEAuthenticationAlgorithm),
				_PME(IKEAuthenticationMethod),_PME(IKEEncryptionAlgorithm),_PME(IKEDHGroup),
				_PME(IKEIDType),_PME(IKELocalName),_PME(IKERemoteName),_PME(IKEPreshareKey),
				_PME(IKESAPeriod),_PME(IPSecTransform),_PME(ESPAuthenticationAlgorithm),
				_PME(ESPEncryptionAlgorithm),_PME(AHAuthenticationAlgorithm),_PME(IPSecPFS),
				_PME(IPSecSATimePeriod),_PME(IPSecSATrafficPeriod),_PME(DPDEnable),
				_PME(DPDThreshold),_PME(DPDRetry),_PME(ConnectionStatus));
	}

end:
	return 0;
}

#endif
#endif

#if 0 //def CONFIG_XFRM
void formIPsec(request * wp, char *path, char *query)
{
	char *strVal;
	char *addConf, *deleteConf, *enable, *disable, *refresh;
	char *submitUrl;
	int negoType = 0, intVal;
	long netmask;
	char tmpBuf[100];
	struct in_addr ipAddr;
	int i, entryNum;
	MIB_IPSEC_T Entry;
	
	addConf = boaGetVar(wp, "saveConf", "");
	deleteConf = boaGetVar(wp, "delConf", "");
	enable = boaGetVar(wp, "enableConf", "");
	disable = boaGetVar(wp, "disableConf", "");
	memset(&Entry, 0, sizeof(MIB_IPSEC_T));
	if(addConf[0]){
		strVal = boaGetVar(wp, "negoType", "");
		if(strVal[0] == '1')
			Entry.negotiationType= 1;  //0:IKE; 1:Manual

		strVal = boaGetVar(wp, "transMode", ""); //0-tunnel; 1-transport;
		Entry.transportMode= strVal[0] - '0';

		strVal = boaGetVar(wp, "rtunnelAddr", "");
		if(strVal[0]) {
			if (!inet_aton(strVal, (struct in_addr *)&Entry.remoteTunnel)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
		}

		strVal = boaGetVar(wp, "remoteip", "");
		if (strVal[0]) {
			if (!inet_aton(strVal, (struct in_addr *)&Entry.remoteIP)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
		}
		
		strVal = boaGetVar(wp, "remotemask", "");
		if (strVal[0]) {
			if(!inet_aton(strVal, &ipAddr)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
			netmask = ntohl(ipAddr.s_addr);
			intVal = 0;
			for(intVal = 0; intVal < 32 && !((netmask >> intVal) & 1); intVal++);
			Entry.remoteMask = 32 - intVal;
		}
		
		strVal = boaGetVar(wp, "ltunnelAddr", "");
		if (strVal[0]) {
			if (!inet_aton(strVal, (struct in_addr *)&Entry.localTunnel)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
		}

		strVal = boaGetVar(wp, "localip", "");
		if (strVal[0]) {
			if (!inet_aton(strVal, (struct in_addr *)&Entry.localIP)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
		}

		strVal = boaGetVar(wp, "localmask", "");
		if (strVal[0]) {
			if(!inet_aton(strVal, &ipAddr)) {
				strcpy(tmpBuf, strInvalIP);
				goto setErr_IPsec;
			}
			netmask = ntohl(ipAddr.s_addr);
			intVal = 0;
			for(intVal = 0; intVal < 32 && !((netmask >> intVal) & 1); intVal++);
			Entry.localMask = 32 - intVal;
		}

		strVal = boaGetVar(wp, "encapsType", "");
			Entry.encapMode = strVal[0] - '0';

		strVal = boaGetVar(wp, "filterProtocol", "");
			Entry.filterProtocol= strVal[0] - '0';

		if(Entry.filterProtocol==1 || Entry.filterProtocol==2){
			strVal = boaGetVar(wp, "filterPort", "");
			if (strVal[0]) {		
				sscanf(strVal, "%d", &Entry.filterPort);
			}
		}

		if(Entry.negotiationType ==0){
			//IKE mode
			strVal = boaGetVar(wp, "psk", "");
			if(strlen(strVal)>128){
				strcpy(tmpBuf, multilang(LANG_PSK_LENGTH_ERROR_TOO_LONG)); //length error, too long!
				goto setErr_IPsec;
			}
			strncpy(Entry.psk, strVal, 130);

			strVal = boaGetVar(wp, "saProposal0", "");
			Entry.saProposal[0]= strVal[0] - '0';

			strVal = boaGetVar(wp, "negoMode", "");
			Entry.ikeMode = strVal[0] - '0';

			strVal = boaGetVar(wp, "ikeAliveTime", "");
			if (strVal[0]) {		
				sscanf(strVal, "%d", &Entry.ikeAliveTime);
			}

			strVal = boaGetVar(wp, "ikeProposal0", "");
			Entry.ikeProposal[0]= strVal[0] - '0';

			strVal = boaGetVar(wp, "ikeProposal1", "");
			Entry.ikeProposal[1]= strVal[0] - '0';
			
			strVal = boaGetVar(wp, "ikeProposal2", "");
			Entry.ikeProposal[2]= strVal[0] - '0';
			
			strVal = boaGetVar(wp, "ikeProposal3", "");
			Entry.ikeProposal[3]= strVal[0] - '0';

			strVal = boaGetVar(wp, "saProposal1", "");
			Entry.saProposal[1]= strVal[0] - '0';
			
			strVal = boaGetVar(wp, "saProposal2", "");
			Entry.saProposal[2]= strVal[0] - '0';
			
			strVal = boaGetVar(wp, "saProposal3", "");
			Entry.saProposal[3]= strVal[0] - '0';

			strVal = boaGetVar(wp, "saAliveTime", "");
			if (strVal[0]) {		
				sscanf(strVal, "%d", &Entry.saAliveTime);
			}

			strVal = boaGetVar(wp, "saAliveByte", "");
			if (strVal[0]) {		
				sscanf(strVal, "%d", &Entry.saAliveByte);
			}
		}else{
			//manual mode	
			if(Entry.encapMode%2 == 1){
				strVal = boaGetVar(wp, "esp_e_algo", "");
				Entry.espEncrypt = strVal[0] - '0';
				
				strVal = boaGetVar(wp, "esp_ekey", "");
				strcpy(Entry.espEncryptKey, strVal);

				strVal = boaGetVar(wp, "esp_a_algo", "");
				Entry.espAuth= strVal[0] - '0';

				strVal = boaGetVar(wp, "esp_akey", "");
				strcpy(Entry.espAuthKey, strVal);

				strVal = boaGetVar(wp, "spi_out_esp", "");
				if (strVal[0]) {		
					sscanf(strVal, "%d", &Entry.espOUTSPI);
				}

				strVal = boaGetVar(wp, "spi_in_esp", "");
				if (strVal[0]) {		
					sscanf(strVal, "%d", &Entry.espINSPI);
				}
			}
			
			if(Entry.encapMode/2 == 1){
				strVal = boaGetVar(wp, "ah_algo", "");
				Entry.ahAuth= strVal[0] - '0';

				strVal = boaGetVar(wp, "ah_key", "");
				strcpy(Entry.ahAuthKey, strVal);

				strVal = boaGetVar(wp, "spi_out_ah", "");
				if (strVal[0]) {		
					sscanf(strVal, "%d", &Entry.ahOUTSPI);
				}

				strVal = boaGetVar(wp, "spi_in_ah", "");
				if (strVal[0]) {		
					sscanf(strVal, "%d", &Entry.ahINSPI);
				}
			}
		}

		Entry.enable = Entry.state = 1;
		intVal = mib_chain_add(MIB_IPSEC_TBL, (void *)&Entry);
		if (intVal == 0) {
			strcpy(tmpBuf, Tadd_chain_error);
			goto setErr_IPsec;
		}
		else if (intVal == -1) {
			strcpy(tmpBuf, strTableFull);
			goto setErr_IPsec;
		}

		ipsec_take_effect();
		goto setOK_IPsec;
	}
	if(deleteConf[0]){
		//delete a configuration
		entryNum = mib_chain_total(MIB_IPSEC_TBL);	
		for (i=entryNum-1; i>=0; i--) {
			mib_chain_get(MIB_IPSEC_TBL, i, (void *)&Entry);
			snprintf(tmpBuf, 100, "row_%d", i);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				if(mib_chain_delete(MIB_IPSEC_TBL, i) != 1) {
					strcpy(tmpBuf, Tdelete_chain_error);
					goto setErr_IPsec;
				}
			}
		}
		ipsec_take_effect();
		goto setOK_IPsec;
	}
	if(enable[0]){
		//enable a configuration
		entryNum = mib_chain_total(MIB_IPSEC_TBL);	
		for (i=0; i<entryNum; i++) {
			mib_chain_get(MIB_IPSEC_TBL, i, (void *)&Entry);
			snprintf(tmpBuf, 100, "row_%d", i);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				if(Entry.enable == 0){
					Entry.state = 1;
					mib_chain_update(MIB_IPSEC_TBL, &Entry, i);
				}
			}
		}
		ipsec_take_effect();
		goto setOK_IPsec;
	}
	if(disable[0]){
		//disable a configuration
		entryNum = mib_chain_total(MIB_IPSEC_TBL);	
		for (i=entryNum-1; i>=0; i--) {
			mib_chain_get(MIB_IPSEC_TBL, i, (void *)&Entry);
			snprintf(tmpBuf, 100, "row_%d", i);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				if(Entry.enable == 1){
					Entry.state = Entry.enable = 0;
					mib_chain_update(MIB_IPSEC_TBL, &Entry, i);
				}
			}
		}
		ipsec_take_effect();
		goto setOK_IPsec;
	}

	if(refresh[0]){
		//refresh
		
	}

setOK_IPsec:

// Magician: Commit immediately
#ifdef COMMIT_IMMEDIATELY
	Commit();
#endif

	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;

setErr_IPsec:
	ERR_MSG(tmpBuf);
}

int ipsec_wanList(int eid, request * wp, int argc, char **argv){
	int nBytesSent=0;
	int wanMode;
	unsigned int entryNum, i;
	MIB_CE_ATM_VC_T Entry;
	char ifName[16];
	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	wanMode = GetWanMode();
	
	for(i=0; i<entryNum; i++){
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry)){
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}
		if(((!(wanMode&1))&&MEDIA_INDEX(Entry.ifIndex)==MEDIA_ATM)
			||((!(wanMode&2))&&MEDIA_INDEX(Entry.ifIndex)==MEDIA_ETH))
			continue;
		getDisplayWanName((void *)&Entry, ifName);
		nBytesSent += boaWrite(wp,
			"<option value=\"%s\">%s</option>",
			Entry.WanName, ifName);
	}
	return nBytesSent;
}

int ipsec_ikePropList(int eid, request * wp, int argc, char **argv){
	int nBytesSent=0;
	int i;

	for(i=0; i<5; i++){
		nBytesSent += boaWrite(wp,	
			"<option value=\"%d\">%s</option>",
			i, ikeProps[i].name);
	}
}

int ipsec_saPropList(int eid, request * wp, int argc, char **argv){
	int nBytesSent=0;
	int i;

	char *strVal;
	int encapMode;

	strVal = boaGetVar(wp, "encapsType", "");
			encapMode = strVal[0] - '0';

	for(i=0; i<5; i++){
		nBytesSent += boaWrite(wp,			
			"<option value=\"%d\">%s</option>",			
			i, saProps[i].name);	
	}
}

int ipsec_infoList(int eid, request * wp, int argc, char **argv){
	int nBytesSent=0;
	char *strVal;
	MIB_IPSEC_T Entry;
	int i, intVal, entryNum, encap = 0;
	char local[20], remote[20], remoteTunnel[20], localTunnel[20];
	char *enableStr[2]={"Disable", "Enable"};
	char *stateStr[2]={"Unestablished", "Established"};
	char *negoType[2]={"AUTO", "Manual"};
	char *encapStr[3]={"ESP", "AH", "ESP+AH"};
	char *transportMode[2]={"tunnel", "transport"};
	char *filterProtocol[4]={"any", "tcp", "udp", "icmp"};
	char filterPort[10];

	entryNum = mib_chain_total(MIB_IPSEC_TBL);
	for (i=0; i<entryNum; i++){
		if (!mib_chain_get(MIB_IPSEC_TBL, i, (void *)&Entry)){
			boaError(wp, 400, "Get chain record error!\n");	
			return -1;
		}

		strVal = inet_ntoa(*(struct in_addr*)Entry.remoteIP);
		strncpy(remote, strVal, 20);

		strVal = inet_ntoa(*(struct in_addr*)Entry.localIP);
		strncpy(local, strVal, 20);

		strVal = inet_ntoa(*(struct in_addr*)Entry.remoteTunnel);
		strncpy(remoteTunnel, strVal, 20);

		strVal = inet_ntoa(*(struct in_addr*)Entry.localTunnel);
		strncpy(localTunnel, strVal, 20);
		
		if(Entry.filterPort != 0)
			snprintf(filterPort, 10, "%d", Entry.filterPort);
		else
			snprintf(filterPort, 10, "%s", "any");

		nBytesSent = boaWrite(wp, "<tr>"
			"<td class=\"infoContent\"><input type=\"checkbox\" name=\"row_%d\" value=1></td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"<td class=\"infoContent\">%s</td>\n"
			"</tr>",	
			i, enableStr[Entry.enable], stateStr[Entry.state], negoType[Entry.negotiationType], remoteTunnel, remote, localTunnel, local,
			encapStr[Entry.encapMode-1], filterProtocol[Entry.filterProtocol], filterPort);
	}
}

#endif

#ifdef CONFIG_NET_IPIP
//max MAX_IPIP_NUM IPIP tunnels.
static unsigned char IPIP_STATUS[MAX_IPIP_NUM]={0};
int applyIPIP(MIB_IPIP_T *pentry, int enable);

void ipip_take_effect()
{
	MIB_IPIP_T entry;
	unsigned int entrynum, i;//, j;
	int enable;

	if ( !mib_get_s(MIB_IPIP_ENABLE, (void *)&enable, sizeof(enable)) )
		return;

	entrynum = mib_chain_total(MIB_IPIP_TBL);

	//delete all firstly
	for (i=0; i<entrynum; i++)
	{
		if ( !mib_chain_get(MIB_IPIP_TBL, i, (void *)&entry) )
			return;

		applyIPIP(&entry, 0);
	}

	if (enable) {
		for (i=0; i<entrynum; i++)
		{
			if ( !mib_chain_get(MIB_IPIP_TBL, i, (void *)&entry) )
				return;

			applyIPIP(&entry, 1);
		}
	}
}

int applyIPIP(MIB_IPIP_T *pentry, int enable)
{
	char *action;
	char local[20];
	char remote[20];
	char ifname[IFNAMSIZ];
	char nat_cmd[100];

	if (enable) {
		IPIP_STATUS[pentry->idx] = 1;
		action = "add";
	}
	else {
		IPIP_STATUS[pentry->idx] = 0;
		action = "del";
	}

	snprintf(local, 20, "%s", inet_ntoa(*((struct in_addr *)&pentry->saddr)));
	snprintf(remote, 20, "%s", inet_ntoa(*((struct in_addr *)&pentry->daddr)));
	ifGetName(pentry->ifIndex, ifname, sizeof(ifname));	// Mason Yu. Add VPN ifIndex

	if (!enable) {
		printf("%s:ifconfig %s down\n", __func__, ifname);
		va_cmd("/bin/ifconfig", 2, 1, ifname, "down");
	}

	printf("%s:ip tunnel %s %s mode ipip remote %s local %s\n", __func__, action, ifname, remote, local);
	va_cmd("/bin/ip", 9, 1, "tunnel", action, ifname, "mode", "ipip", "remote", remote, "local", local);

	if (enable) {
		printf("%s:ifconfig %s up\n", __func__, ifname);
		va_cmd("/bin/ifconfig", 2, 1, ifname, "up");

		/*if def gw enabled, then add new default route now. don't do SNAT for original packet.*/
		if (pentry->dgw) {
			printf("%s:route del default.\n", __func__);
			va_cmd("/bin/route", 2, 1, "del", "default");

			printf("%s:route add default %s\n", __func__, ifname);
			va_cmd("/bin/route", 3, 1, "add", "default", ifname);

#ifdef NEW_PORTMAPPING
			extern void modPolicyRouteTable(const char *pptp_ifname, struct in_addr *real_addr);
			modPolicyRouteTable(ifname, (struct in_addr *)&pentry->saddr);
#endif//endof NEW_PORTMAPPING

			sprintf(nat_cmd, "iptables -D FORWARD -o %s -p tcp --syn -j TCPMSS --set-mss 1480", ifname);
			printf("%s:%s\n", __func__, nat_cmd);
			system(nat_cmd);

			sprintf(nat_cmd, "iptables -I FORWARD 1 -o %sd -p tcp --syn -j TCPMSS --set-mss 1480", ifname);
			printf("%s:%s\n", __func__, nat_cmd);
			system(nat_cmd);
		}
	}

	return 1;
}

void formIPIP(request * wp, char *path, char *query)
{
	char *submitUrl, *strAddIPIP, *strDelIPIP, *strVal;
	char tmpBuf[100];
	int intVal;
	unsigned int ipEntryNum, i;
	MIB_IPIP_T entry, tmpEntry;
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
	unsigned int l2tpEntryNum;
	MIB_L2TP_T l2tpEntry;
#endif//end of CONFIG_USER_L2TPD_L2TPD
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	unsigned int pptpEntryNum;
	MIB_PPTP_T pptpEntry;
#endif//end of CONFIG_USER_PPTP_CLIENT_PPTP
	MIB_CE_ATM_VC_T vcEntry;
	unsigned int wanNum;
	int enable;
	int pid;
	unsigned int map=0;//maximum rule num is MAX_IPIP_NUM
	char ifname[IFNAMSIZ];

	strVal = boaGetVar(wp, "lst", "");

	// enable/disable IPIP
	if (strVal[0]) {
		strVal = boaGetVar(wp, "ipipen", "");

		if ( strVal[0] == '1' ) {//enable
			enable = 1;
		}
		else//disable
			enable = 0;

		mib_set(MIB_IPIP_ENABLE, (void *)&enable);

		ipip_take_effect();

		goto setOK_ipip;
	}

	strAddIPIP = boaGetVar(wp, "addIPIP", "");
	strDelIPIP = boaGetVar(wp, "delSel", "");

	memset(&entry, 0, sizeof(entry));
	ipEntryNum = mib_chain_total(MIB_IPIP_TBL); /* get chain record size */
#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
	l2tpEntryNum = mib_chain_total(MIB_L2TP_TBL); /* get chain record size */
#endif//end of CONFIG_USER_L2TPD_L2TPD
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
	pptpEntryNum = mib_chain_total(MIB_PPTP_TBL); /* get chain record size */
#endif//end of CONFIG_USER_PPTP_CLIENT_PPTP
	wanNum = mib_chain_total(MIB_ATM_VC_TBL);

	/* Add new ipip entry */
	if (strAddIPIP[0]) {
		printf("add ipip entry.\n");

		for (i=0; i<ipEntryNum; i++)
		{
			if ( !mib_chain_get(MIB_IPIP_TBL, i, (void *)&tmpEntry) )
				continue;

			/*
			if ( !strcmp(tmpEntry.tunnel_name, entry.tunnel_name))
			{
				strcpy(tmpBuf, "ipip vpn interface has already exist!");
				goto setErr_ipip;
			}
			*/

			map |= (1<< tmpEntry.idx);
		}

		// Mason Yu. Add VPN ifIndex
		for (i=0; i<MAX_IPIP_NUM; i++) {
			if (!(map & (1<<i))) {
				entry.idx = i;
				break;
			}
		}
		entry.ifIndex = TO_IFINDEX(MEDIA_IPIP, 0xff, IPIP_INDEX(entry.idx));
		//printf("***** IPIP: entry.ifIndex=0x%x\n", entry.ifIndex);

		strVal = boaGetVar(wp, "remote", "");
		inet_aton(strVal, &entry.daddr);

		strVal = boaGetVar(wp, "local", "");
		inet_aton(strVal, &entry.saddr);

		strVal = boaGetVar(wp, "defaultgw", "");
		if (strVal[0]) {
			entry.dgw = 1;
			for (i=0; i<ipEntryNum; i++)
			{
				if ( !mib_chain_get(MIB_IPIP_TBL, i, (void *)&tmpEntry) )
					continue;

				if (tmpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_ipip;
				}
			}

			//check if conflicts with wan interface setting
			for (i=0; i<wanNum; i++)
			{
				if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry))
					continue;
				if (vcEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST));
					goto setErr_ipip;
				}
			}

#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
			for (i=0; i<l2tpEntryNum; i++)
			{
				if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&l2tpEntry))
					continue;
				if (l2tpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_L2TP_VPN));
					goto setErr_ipip;
				}
			}
#endif//end of CONFIG_USER_L2TPD_L2TPD
#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
			for (i=0; i<pptpEntryNum; i++)
			{
				if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&pptpEntry))
					continue;
				if (pptpEntry.dgw)
				{
					strcpy(tmpBuf, multilang(LANG_DEFAULT_GW_HAS_ALREADY_EXIST_FOR_PPTP_VPN));
					goto setErr_ipip;
				}
			}
#endif//end of CONFIG_USER_PPTP_CLIENT_PPTP
		}

		intVal = mib_chain_add(MIB_IPIP_TBL, (void *)&entry);
		if (intVal == 0) {
			strcpy(tmpBuf, Tadd_chain_error);
			goto setErr_ipip;
		}
		else if (intVal == -1) {
			strcpy(tmpBuf, strTableFull);
			goto setErr_ipip;
		}

		applyIPIP(&entry, 1);

		goto setOK_ipip;
	}

	/* Delete entry */
	if (strDelIPIP[0])
	{
		int i;
		unsigned int deleted = 0;

		printf("delete ipip entry(total %d).\n", ipEntryNum);
		for (i=ipEntryNum-1; i>=0; i--) {
			mib_chain_get(MIB_IPIP_TBL, i, (void *)&tmpEntry);
			snprintf(tmpBuf, 20, "s%d", tmpEntry.idx);
			strVal = boaGetVar(wp, tmpBuf, "");

			if (strVal[0] == '1') {
				deleted ++;
				applyIPIP(&tmpEntry, 0);
				if(mib_chain_delete(MIB_IPIP_TBL, i) != 1) {
					strcpy(tmpBuf, Tdelete_chain_error);
					goto setErr_ipip;
				}
			}
		}

		if (deleted <= 0) {
			strcpy(tmpBuf, multilang(LANG_THERE_IS_NO_ITEM_SELECTED_TO_DELETE));
			goto setErr_ipip;
		}

		goto setOK_ipip;
	}

	for (i=0; i<ipEntryNum; i++) {
		mib_chain_get(MIB_IPIP_TBL, i, (void *)&tmpEntry);
		ifGetName(tmpEntry.ifIndex, ifname, sizeof(ifname));	// Mason Yu. Add VPN ifIndex
		snprintf(tmpBuf, 100, "submit%s", ifname);
		strVal = boaGetVar(wp, tmpBuf, "");
		if ( strVal[0] ) {
			applyIPIP(&tmpEntry, 0);
			if ( !strcmp(strVal, "Connect") )
				applyIPIP(&tmpEntry, 1);
		}
	}

setOK_ipip:

// Magician: Commit immediately
#ifdef COMMIT_IMMEDIATELY
	Commit();
#endif

#ifndef NO_ACTION
	pid = fork();
	if (pid) {
		waitpid(pid, NULL, 0);
	}
	else if (pid == 0) {
		snprintf(tmpBuf, 100, "%s/%s", _CONFIG_SCRIPT_PATH, _FIREWALL_SCRIPT_PROG);
		execl( tmpBuf, _FIREWALL_SCRIPT_PROG, NULL);
		exit(1);
	}
#endif

	submitUrl = boaGetVar(wp, "submit-url", "");   // hidden page
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
	return;

setErr_ipip:
	ERR_MSG(tmpBuf);
}


int ipipList(int eid, request * wp, int argc, char **argv)
{
	MIB_IPIP_T Entry;
	unsigned int entryNum, i;
	char remote[20], local[20];
	int enable;
	int nBytesSent=0;
	char ifname[IFNAMSIZ];
	unsigned int ipipEnable;

	mib_get_s(MIB_IPIP_ENABLE, (void *)&ipipEnable, sizeof(ipipEnable));
	entryNum = mib_chain_total(MIB_IPIP_TBL);
	for (i=0; i<entryNum; i++)
	{
		if (!mib_chain_get(MIB_IPIP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		snprintf(local, 20, "%s", inet_ntoa(*((struct in_addr *)&Entry.saddr)));
		snprintf(remote, 20, "%s", inet_ntoa(*((struct in_addr *)&Entry.daddr)));
		ifGetName(Entry.ifIndex, ifname, sizeof(ifname));   // Mason Yu. Add VPN ifIndex

		if (ipipEnable) {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				//"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s ")
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"> "
				"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\"></td>\n"
				"</tr>",
				Entry.idx, ifname, local, remote,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF), ifname,
				//IPIP_STATUS[Entry.idx]?"ON":"OFF",
				multilang(IPIP_STATUS[Entry.idx] ? LANG_DISCONNECT : LANG_CONNECT),
				ifname);
		}
		else {
			nBytesSent += boaWrite(wp, "<tr>"
				"<td align=center width=\"3%%\" bgcolor=\"#C0C0C0\"><font size=\"2\"><input type=\"checkbox\" name=\"s%d\" value=1></td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s</td>\n"
				"<td align=center width=\"5%%\" bgcolor=\"#C0C0C0\"><font size=\"2\">%s "
				"</tr>",
				Entry.idx, ifname, local, remote,
				multilang(Entry.dgw ? LANG_ON : LANG_OFF), multilang(LANG_OFF));
		}

	}

	return nBytesSent;
}
#endif //end of CONFIG_NET_IPIP



/*
 *      Web server handler routines for DHCP Server stuffs
 *      Authors: Kaohj	<kaohj@realtek.com.tw>
 *
 */


/*-- System inlcude files --*/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <signal.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <time.h>
#include <net/route.h>
#include <sys/ioctl.h>
#include <signal.h>
#include <sys/ioctl.h>

/*-- Local inlcude files --*/
#include "../webs.h"
#include "webform.h"
#include "mib.h"
#include "multilang.h"
#include <rtk/utility.h>
#include "subr_net.h"
#ifdef CONFIG_RTK_DNS_TRAP
#include "sockmark_define.h"
#endif
#ifdef __i386__
#define _LITTLE_ENDIAN_
#endif


/*-- Macro declarations --*/
#ifdef _LITTLE_ENDIAN_
#define ntohdw(v) ( ((v&0xff)<<24) | (((v>>8)&0xff)<<16) | (((v>>16)&0xff)<<8) | ((v>>24)&0xff) )

#else
#define ntohdw(v) (v)
#endif

void formDhcpd(request * wp, char *path, char *query)
{
	char	*strDhcp, *submitUrl, *strIp;
	struct in_addr inIp, inMask, inGatewayIp;
#ifdef DHCPS_POOL_COMPLETE_IP
	struct in_addr inPoolStart, inPoolEnd, dhcpmask, ori_dhcpmask;
	char *str_dhcpmask;
#endif
	DHCPV4_TYPE_T dhcp, curDhcp;
	char tmpBuf[100];
#ifndef NO_ACTION
	int pid;
#endif
	unsigned char vChar;
//star: for dhcp change
	unsigned char origvChar;
	unsigned int origInt;
	char origstr[30];
	// char *origstrDomain=origstr;
	struct in_addr origGatewayIp;
	int dhcpd_changed_flag=0;
	char *strdhcpenable;
	unsigned char mode;
#ifdef CONFIG_USER_DHCPCLIENT_MODE
	unsigned char value[64];
	int dhcpc_pid;
#endif
#ifdef RTK_SMART_ROAMING
	FILE *fp=NULL;
#endif

	char	*strdhcpRangeStart, *strdhcpRangeEnd, *strLTime, *strDomain;
	memset(&inPoolStart,0,sizeof(struct in_addr));
	strdhcpenable = boaGetVar(wp, "dhcpdenable", "");
	mib_get_s( MIB_DHCP_MODE, (void *)&origvChar, sizeof(origvChar));

	if(strdhcpenable[0])
	{
		sscanf(strdhcpenable, "%u", &origInt);
		mode = (unsigned char)origInt;
		if(mode!=origvChar)
			dhcpd_changed_flag = 1;
		if ( !mib_set(MIB_DHCP_MODE, (void *)&mode)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
  			strncpy(tmpBuf, strSetDhcpModeerror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}
	}

	// Read current DHCP setting for reference later
	// Modified by Mason Yu for dhcpmode
	//if ( !mib_get_s( MIB_ADSL_LAN_DHCP, (void *)&vChar, sizeof(vChar)) ) {
	if ( !mib_get_s( MIB_DHCP_MODE, (void *)&vChar, sizeof(vChar)) ) {
		tmpBuf[sizeof(tmpBuf)-1]='\0';
		strncpy(tmpBuf, strGetDhcpModeerror,sizeof(tmpBuf)-1);
		goto setErr_dhcpd;
	}
	curDhcp = (DHCPV4_TYPE_T) vChar;

	dhcp = curDhcp;

	if ( dhcp == DHCP_LAN_SERVER ) {
		// Get/Set DHCP client range
		unsigned int uVal, uLTime;
		unsigned char uStart, uEnd;

		// Kaohj
		#ifndef DHCPS_POOL_COMPLETE_IP
		strdhcpRangeStart = boaGetVar(wp, "dhcpRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			sscanf(strdhcpRangeStart, "%u", &uVal);
			uStart = (unsigned char)uVal;
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcpRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			sscanf(strdhcpRangeEnd, "%u", &uVal);
			uEnd = (unsigned char)uVal;
		}
		#else
		strdhcpRangeStart = boaGetVar(wp, "dhcpRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			if ( !inet_aton(strdhcpRangeStart, &inPoolStart) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strSetStarIperror,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcpRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			if ( !inet_aton(strdhcpRangeEnd, &inPoolEnd) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strSetEndIperror,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		#endif

		strLTime = boaGetVar(wp, "ltime", "");
		if ( strLTime[0] ) {
			sscanf(strLTime, "%u", &uLTime);
		}

		strDomain = boaGetVar(wp, "dname", "");

		if(!mib_get_s( MIB_ADSL_LAN_IP,  (void *)&inIp, sizeof(inIp))) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strGetIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		if(!mib_get_s( MIB_ADSL_LAN_SUBNET,  (void *)&inMask, sizeof(inMask))) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strGetMaskerror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		// Kaohj
		#ifndef DHCPS_POOL_COMPLETE_IP
		// update DHCP server config file
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			unsigned char *ip, *mask;
			int diff;

			diff = (int) ( uEnd - uStart );
			ip = (unsigned char *)&inIp;
			mask = (unsigned char *)&inMask;
			if (diff <= 0 ||
				(ip[3]&mask[3]) != (uStart&mask[3]) ||
				(ip[3]&mask[3]) != (uEnd&mask[3]) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRange,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		#else
		// check the pool range
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			//tylo, for single-PC DHCP
			//if (inPoolStart.s_addr >= inPoolEnd.s_addr) {
			if (ntohl(inPoolStart.s_addr) > ntohl(inPoolEnd.s_addr)) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRange,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}

		// Magician: Subnet mask for DHCP.
		str_dhcpmask = boaGetVar(wp, "dhcpSubnetMask", "");

		if(!inet_aton(str_dhcpmask, &dhcpmask))
		{
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, multilang(LANG_INVALID_SUBNET_MASK_VALUE),sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		if (!isValidHostID(strdhcpRangeStart, str_dhcpmask)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, multilang(LANG_INVALID_IP_SUBNET_MASK_COMBINATION),sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		if((inPoolStart.s_addr & dhcpmask.s_addr) != (inPoolEnd.s_addr & dhcpmask.s_addr))
		{
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, multilang(LANG_INVALID_DHCP_CLIENT_END_ADDRESSIT_SHOULD_BE_LOCATED_IN_THE_SAME_SUBNET_OF_CURRENT_IP_ADDRESS),sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}
		#endif

#ifdef IP_BASED_CLIENT_TYPE
		unsigned char pcstart,pcend,cmrstart,cmrend,stbstart,stbend,phnstart,phnend;

		//PC
		strdhcpRangeStart = boaGetVar(wp, "dhcppcRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			sscanf(strdhcpRangeStart, "%u", &uVal);
			pcstart = (unsigned char)uVal;
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcppcRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			sscanf(strdhcpRangeEnd, "%u", &uVal);
			pcend = (unsigned char)uVal;
		}
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			unsigned char *ip, *mask;
			int diff;

			diff = (int) ( pcend - pcstart );
			ip = (unsigned char *)&inIp;
			mask = (unsigned char *)&inMask;
			if (diff <= 0 ||
				(ip[3]&mask[3]) != (pcstart&mask[3]) ||
				(ip[3]&mask[3]) != (pcend&mask[3]) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRangepc,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		//CMR
		strdhcpRangeStart = boaGetVar(wp, "dhcpcmrRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			sscanf(strdhcpRangeStart, "%u", &uVal);
			cmrstart = (unsigned char)uVal;
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcpcmrRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			sscanf(strdhcpRangeEnd, "%u", &uVal);
			cmrend = (unsigned char)uVal;
		}
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			unsigned char *ip, *mask;
			int diff;

			diff = (int) ( cmrend - cmrstart );
			ip = (unsigned char *)&inIp;
			mask = (unsigned char *)&inMask;
			if (diff <= 0 ||
				(ip[3]&mask[3]) != (cmrstart&mask[3]) ||
				(ip[3]&mask[3]) != (cmrend&mask[3]) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRangecmr,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		//STB
		strdhcpRangeStart = boaGetVar(wp, "dhcpstbRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			sscanf(strdhcpRangeStart, "%u", &uVal);
			stbstart = (unsigned char)uVal;
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcpstbRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			sscanf(strdhcpRangeEnd, "%u", &uVal);
			stbend = (unsigned char)uVal;
		}
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			unsigned char *ip, *mask;
			int diff;

			diff = (int) ( stbend - stbstart );
			ip = (unsigned char *)&inIp;
			mask = (unsigned char *)&inMask;
			if (diff <= 0 ||
				(ip[3]&mask[3]) != (stbstart&mask[3]) ||
				(ip[3]&mask[3]) != (stbend&mask[3]) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRangestb,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		//PHN
		strdhcpRangeStart = boaGetVar(wp, "dhcpphnRangeStart", "");
		if ( strdhcpRangeStart[0] ) {
			sscanf(strdhcpRangeStart, "%u", &uVal);
			phnstart = (unsigned char)uVal;
		}
		strdhcpRangeEnd = boaGetVar(wp, "dhcpphnRangeEnd", "");
		if ( strdhcpRangeEnd[0] ) {
			sscanf(strdhcpRangeEnd, "%u", &uVal);
			phnend = (unsigned char)uVal;
		}
		if ( strdhcpRangeStart[0] && strdhcpRangeEnd[0] ) {
			unsigned char *ip, *mask;
			int diff;

			diff = (int) ( phnend - phnstart );
			ip = (unsigned char *)&inIp;
			mask = (unsigned char *)&inMask;
			if (diff <= 0 ||
				(ip[3]&mask[3]) != (phnstart&mask[3]) ||
				(ip[3]&mask[3]) != (phnend&mask[3]) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidRangephn,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		//check if the type ip pool out of ip pool range
		if((pcstart<uStart)||(cmrstart<uStart)||(stbstart<uStart)||(phnstart<uStart)
			||(pcend>uEnd)||(cmrend>uEnd)||(stbend>uEnd)||(phnend>uEnd)){
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidTypeRange,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
		}
		//check if the type ip pool overlap
		unsigned char ippool[4][2]={{pcstart,pcend},{cmrstart,cmrend},{stbstart,stbend},{phnstart,phnend}};
		unsigned char tmp1,tmp2;
		int i,j,min;
		for(i=0;i<4;i++)
		{
			min = i;
			for(j=i;j<4;j++)
			{
				if(ippool[j][0] < ippool[min][0])
					min = j;
			}
			if(min!=i){
				tmp1=ippool[i][0];
				tmp2=ippool[i][1];
				ippool[i][0]=ippool[min][0];
				ippool[i][1]=ippool[min][1];
				ippool[min][0]=tmp1;
				ippool[min][1]=tmp2;
			}
		}

		for(i=0;i<3;i++)
		{
			if(ippool[i][1]>=ippool[i+1][0]){
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strOverlapRange,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}

		//set the type ip pool
		mib_get_s(CWMP_CT_PC_MINADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != pcstart)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_PC_MINADDR, (void *)&pcstart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetPcStartIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_PC_MAXADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != pcend)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_PC_MAXADDR, (void *)&pcend)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetPcEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_CMR_MINADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != cmrstart)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_CMR_MINADDR, (void *)&cmrstart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetCmrStartIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_CMR_MAXADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != cmrend)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_CMR_MAXADDR, (void *)&cmrend)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetCmrEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_STB_MINADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != stbstart)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_STB_MINADDR, (void *)&stbstart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetStbStartIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_STB_MAXADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != stbend)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_STB_MAXADDR, (void *)&stbend)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetStbEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_PHN_MINADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != phnstart)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_PHN_MINADDR, (void *)&phnstart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetPhnStartIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(CWMP_CT_PHN_MAXADDR, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != phnend)
			dhcpd_changed_flag = 1;
		if ( !mib_set(CWMP_CT_PHN_MAXADDR, (void *)&phnend)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetPhnEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

#endif

		// Kaohj
		#ifndef DHCPS_POOL_COMPLETE_IP
		mib_get_s(MIB_ADSL_LAN_CLIENT_START, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != uStart)
			dhcpd_changed_flag = 1;
		if ( !mib_set(MIB_ADSL_LAN_CLIENT_START, (void *)&uStart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetStarIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(MIB_ADSL_LAN_CLIENT_END, (void *)&origvChar, sizeof(origvChar));
		if(origvChar != uEnd)
			dhcpd_changed_flag = 1;
		if ( !mib_set(MIB_ADSL_LAN_CLIENT_END, (void *)&uEnd)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}
		#else
		mib_get_s(MIB_DHCP_POOL_START, (void *)&inIp, sizeof(inIp));
		if(inIp.s_addr != inPoolStart.s_addr)
			dhcpd_changed_flag = 1;
		if ( !mib_set( MIB_DHCP_POOL_START, (void *)&inPoolStart)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetStarIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}
		mib_get_s(MIB_DHCP_POOL_END, (void *)&inIp, sizeof(inIp));
		if(inIp.s_addr != inPoolEnd.s_addr)
			dhcpd_changed_flag = 1;
		if ( !mib_set( MIB_DHCP_POOL_END, (void *)&inPoolEnd)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetEndIperror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		// Magician: Subnet mask for DHCP.
		mib_get_s(MIB_DHCP_SUBNET_MASK, (void *)&ori_dhcpmask, sizeof(ori_dhcpmask));
		if( ori_dhcpmask.s_addr != dhcpmask.s_addr )
			dhcpd_changed_flag = 1;

		if( !mib_set(MIB_DHCP_SUBNET_MASK, (void *)&dhcpmask))
		{
			sprintf(tmpBuf, " %s (DHCP subnetmask).",Tset_mib_error);
			goto setErr_dhcpd;
		}
		#endif

		mib_get_s(MIB_ADSL_LAN_DHCP_LEASE, (void *)&origInt, sizeof(origInt));
		if(origInt != uLTime)
			dhcpd_changed_flag = 1;
		if ( !mib_set(MIB_ADSL_LAN_DHCP_LEASE, (void *)&uLTime)) {
			tmpBuf[sizeof(tmpBuf)-1]='\0';
			strncpy(tmpBuf, strSetLeaseTimeerror,sizeof(tmpBuf)-1);
			goto setErr_dhcpd;
		}

		mib_get_s(MIB_ADSL_LAN_DHCP_DOMAIN, (void *)origstr, sizeof(origstr));

		if ( !mib_set(MIB_ADSL_LAN_DHCP_DOMAIN, (void *)strDomain)) {
						tmpBuf[sizeof(tmpBuf)-1]='\0';
                        strncpy(tmpBuf, strSetDomainNameerror,sizeof(tmpBuf)-1);
                        goto setErr_dhcpd;
                }

		if(strcmp(origstr, strDomain)!=0)
		{
			dhcpd_changed_flag = 1;

	#ifdef CONFIG_RTK_DNS_TRAP
			char cmdbuf[128] = {0},strDomain_tmp[MAX_NAME_LEN]={0};
			snprintf(strDomain_tmp,sizeof(strDomain_tmp), "%s",strDomain);
			strtolower(strDomain_tmp,strlen(strDomain_tmp));
			if(strchr(strDomain_tmp, '.')==NULL)
				strcat(strDomain_tmp,".com");
			create_hosts_file(strDomain_tmp);
			snprintf(cmdbuf, sizeof(cmdbuf), "echo \"%s\" > /proc/driver/realtek/domain_name",strDomain_tmp);
			system(cmdbuf);
	#ifndef CONFIG_RTK_SKB_MARK2
			snprintf(cmdbuf,sizeof(cmdbuf),"echo %d > /proc/fc/ctrl/skbmark_fwdByPs",SOCK_MARK_METER_INDEX_END);
			system(cmdbuf);
	#endif
	#endif

	#ifdef CONFIG_USER_LLMNR
			restartLlmnr();
	#endif
	#ifdef CONFIG_USER_MDNS
			restartMdns();
	#endif
	
		}

		// Added by Mason Yu for DHCP Server Gateway Address
		// Set Gateway address
		strIp = boaGetVar(wp, "ip", "");
		if ( strIp[0] ) {

	#ifndef DHCPS_POOL_COMPLETE_IP	
			if ( !inet_aton(strIp, &inGatewayIp) || !isValidHostID(strIp, inet_ntoa(inMask))) {
	#else
			if ( !inet_aton(strIp, &inGatewayIp) || !isValidHostID(strIp, str_dhcpmask)) {
	#endif
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalidGatewayerror,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
	
			mib_get_s(MIB_ADSL_LAN_DHCP_GATEWAY,(void*)&origGatewayIp, sizeof(origGatewayIp));
			if(origGatewayIp.s_addr != inGatewayIp.s_addr)
				dhcpd_changed_flag = 1;
			if ( !mib_set( MIB_ADSL_LAN_DHCP_GATEWAY, (void *)&inGatewayIp)) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strSetGatewayerror,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
		// Kaohj
#ifdef DHCPS_DNS_OPTIONS
		strDhcp = boaGetVar(wp, "dhcpdns", "");
		strDhcp[0] -= '0';
		mib_get_s(MIB_DHCP_DNS_OPTION, (void *)&origvChar, sizeof(origvChar));
		if (origvChar != strDhcp[0])
			dhcpd_changed_flag = 1;
		mib_set(MIB_DHCP_DNS_OPTION, (void *)strDhcp);
		if (strDhcp[0] == 1) { // set manually
			strIp = boaGetVar(wp, "dns1", "");
			if ( !inet_aton(strIp, &inIp) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, Tinvalid_dns,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
			mib_get_s(MIB_DHCPS_DNS1, (void *)&origGatewayIp, sizeof(origGatewayIp));
			if (origGatewayIp.s_addr != inIp.s_addr)
				dhcpd_changed_flag = 1;
			mib_set(MIB_DHCPS_DNS1, (void *)&inIp);
			inIp.s_addr = INADDR_NONE;
			strIp = boaGetVar(wp, "dns2", "");
			if (strIp[0]) {
				if ( !inet_aton(strIp, &inIp) ) {
					tmpBuf[sizeof(tmpBuf)-1]='\0';
					strncpy(tmpBuf, Tinvalid_dns,sizeof(tmpBuf)-1);
					goto setErr_dhcpd;
				}
				mib_get_s(MIB_DHCPS_DNS2, (void *)&origGatewayIp, sizeof(origGatewayIp));
				if (origGatewayIp.s_addr != inIp.s_addr)
					dhcpd_changed_flag = 1;
				mib_set(MIB_DHCPS_DNS2, (void *)&inIp);
				inIp.s_addr = INADDR_NONE;
				strIp = boaGetVar(wp, "dns3", "");
				if (strIp[0]) {
					if ( !inet_aton(strIp, &inIp) ) {
						tmpBuf[sizeof(tmpBuf)-1]='\0';
						strncpy(tmpBuf, Tinvalid_dns,sizeof(tmpBuf)-1);
						goto setErr_dhcpd;
					}
				}
				mib_get_s(MIB_DHCPS_DNS3, (void *)&origGatewayIp, sizeof(origGatewayIp));
				if (origGatewayIp.s_addr != inIp.s_addr)
					dhcpd_changed_flag = 1;
				mib_set(MIB_DHCPS_DNS3, (void *)&inIp);
			}
			else {
				mib_get_s(MIB_DHCPS_DNS2, (void *)&origGatewayIp, sizeof(origGatewayIp));
				if (origGatewayIp.s_addr != inIp.s_addr)
					dhcpd_changed_flag = 1;
				mib_set(MIB_DHCPS_DNS2, (void *)&inIp);
				mib_set(MIB_DHCPS_DNS3, (void *)&inIp);
			}
		}
#endif // of DHCPS_DNS_OPTIONS
	}
	else if( dhcp == DHCPV4_LAN_RELAY ){
		struct in_addr dhcps,origdhcps;
		char *str;

		str = boaGetVar(wp, "dhcps", "");
		if ( str[0] ) {
			if ( !inet_aton(str, &dhcps) || (check_ip_is_in_lan_subnet(&dhcps)==1) ) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
				strncpy(tmpBuf, strInvalDhcpsAddress,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
			mib_get_s(MIB_ADSL_WAN_DHCPS, (void*)&origdhcps, sizeof(origdhcps));
			if(origdhcps.s_addr != dhcps.s_addr)
				dhcpd_changed_flag = 1;
			if ( !mib_set(MIB_ADSL_WAN_DHCPS, (void *)&dhcps)) {
				tmpBuf[sizeof(tmpBuf)-1]='\0';
	  			strncpy(tmpBuf, strSetDhcpserror,sizeof(tmpBuf)-1);
				goto setErr_dhcpd;
			}
		}
	}
#ifdef CONFIG_USER_DHCPCLIENT_MODE
	snprintf(value, 64, "%s.%s", (char*)DHCPC_PID, ALIASNAME_BR0);
	dhcpc_pid = read_pid((char*)value);
	if (dhcpc_pid > 0)
		kill(dhcpc_pid, SIGTERM);

	if( dhcp == DHCPV4_LAN_CLIENT ){
		setupDHCPClient();
	}else{
		/* recover LAN IP address */
		restart_lanip();
	}
#endif
#ifdef RTK_SMART_ROAMING
	if(!(fp = fopen(CAPWAP_APP_DHCP_CONFIG, "w"))){
		sprintf(tmpBuf, "open %s file fail\n",CAPWAP_APP_DHCP_CONFIG);
		goto setErr_dhcpd;
	}

	if(mib_get_s( MIB_DHCP_MODE, (void *)&vChar, sizeof(vChar))){
		fprintf(fp, "%d", vChar);
	}

	fclose(fp);
#endif

	vChar = (unsigned char) dhcp;
	// Modify by Mason Yu for dhcpmode
	//if ( !mib_set(MIB_ADSL_LAN_DHCP, (void *)&vChar)) {
	if ( !mib_set(MIB_DHCP_MODE, (void *)&vChar)) {
		tmpBuf[sizeof(tmpBuf)-1]='\0';
  		strncpy(tmpBuf, strSetDhcpModeerror,sizeof(tmpBuf)-1);
		goto setErr_dhcpd;
	}
#ifndef NO_ACTION
	pid = fork();
	if (pid)
		waitpid(pid, NULL, 0);
	else if (pid == 0) {
		snprintf(tmpBuf, 100, "%s/%s", _CONFIG_SCRIPT_PATH, _CONFIG_SCRIPT_PROG);
#ifdef HOME_GATEWAY
		execl( tmpBuf, _CONFIG_SCRIPT_PROG, "gw", "bridge", NULL);
#else
		execl( tmpBuf, _CONFIG_SCRIPT_PROG, "ap", "bridge", NULL);
#endif
		exit(1);
	}
#endif

	if(dhcpd_changed_flag == 1)
	{
#ifdef COMMIT_IMMEDIATELY
		Commit();
#endif

		restart_dhcp();
		submitUrl = boaGetVar(wp, "submit-url", "");
		OK_MSG(submitUrl);
	}
	else
	{
		submitUrl = boaGetVar(wp, "submit-url", "");
		if (submitUrl[0])
			boaRedirect(wp, submitUrl);
		else
			boaDone(wp, 200);
	}

	return;

setErr_dhcpd:
	ERR_MSG(tmpBuf);
}

/////////////////////////////////////////////////////////////////////////////
int dhcpClientList(int eid, request * wp, int argc, char **argv)
{
#ifdef EMBED
	struct stat status;
	int nBytesSent=0;
	int entryNum=0,i=0, logID=0, if_total=1, br_found=0;
	MIB_CE_MAC_BASE_DHCP_T Entry;
	int element=0, ret;
	char ipAddr[40], macAddr[40], entryMac[40], liveTime[80], *buf=NULL, *ptr=NULL, ifname[IFNAMSIZ]={0}, ifname_str[IFNAMSIZ]={0};
	char br_ifname[IFNAMSIZ]={0};
	unsigned long fsize;
	unsigned char mac_addr[6];
	
	if(getDhcpClientLeasesDB(&buf, &fsize) <= 0)
		goto err;

	ptr = buf;
	entryNum = mib_chain_total(MIB_MAC_BASE_DHCP_TBL);
	while (1) {
		uint32_t active_time = 0;
		ret = getOneDhcpClient(&ptr, &fsize, ipAddr, macAddr, liveTime, &active_time);
		sscanf(macAddr, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx", &mac_addr[0], &mac_addr[1], &mac_addr[2], &mac_addr[3], &mac_addr[4], &mac_addr[5]);
#if defined(_SUPPORT_L2BRIDGING_PROFILE_) || defined(_SUPPORT_INTFGRPING_PROFILE_)
		if_total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
#endif
		for (i=0 ; i < if_total; i++ )
		{
			sprintf(br_ifname, "br%d", i);
			if (get_host_connected_interface(br_ifname, mac_addr, ifname) == 0)
			{
				br_found=1;
				break;
			}
		}

		if (br_found)
		{
			logID = rtk_lan_LogID_get_by_if_name(ifname);
			if (logID >=0 )
				sprintf(ifname_str, "LAN%d", virt2user[logID]);
			else
				sprintf(ifname_str, "%s", ifname);
		}
		else
			memset(ifname_str, 0, sizeof(ifname_str));
		if (ret < 0)
			break;
		if (ret == 0)
			continue;
#if defined(CONFIG_RTK_DEV_AP)
		//check MIB_MAC_BASE_DHCP_TBL, set liveTime to -1(infinity) if mac matches.
		if(entryNum)
			for(i=0; i<entryNum; i++)
			{
				if (!mib_chain_get(MIB_MAC_BASE_DHCP_TBL, i, (void *)&Entry))
				{
  					printf("%s:Get chain(MIB_MAC_BASE_DHCP_TBL) record error!\n", __FUNCTION__);
					free(buf);
					return 0;
				}
				snprintf(entryMac, 20, "%02x:%02x:%02x:%02x:%02x:%02x",
					Entry.macAddr_Dhcp[0],Entry.macAddr_Dhcp[1],Entry.macAddr_Dhcp[2],
					Entry.macAddr_Dhcp[3],Entry.macAddr_Dhcp[4], Entry.macAddr_Dhcp[5]);
				if((strcmp(macAddr, entryMac)==0)&&(Entry.Enabled == 1))
				{
					//match
					snprintf(liveTime, 10, "%s", "--");
				}
					
			}
			printf("liveTime=%s\n", liveTime);
			if (strcmp(liveTime, "4294967295") ==0)
				snprintf(liveTime, 10, "%s", "--");
#endif

		nBytesSent += boaWrite(wp,
#ifndef CONFIG_GENERAL_WEB
			"<tr bgcolor=#b7b7b7><td><font size=2>%s</td><td><font size=2>%s</td><td><font size=2>%s</td></tr>",
#else
#if defined(CONFIG_00R0)
			"<tr><td>%s</td><td>%s</td><td>%s</td><td>%s</td></tr>",
#else
			"<tr><td>%s</td><td>%s</td><td>%s</td></tr>",
#endif
#if defined(CONFIG_00R0)
			ifname_str,
#endif
			ipAddr, macAddr, liveTime);
#endif
		element++;
	}

err:
	if (element == 0) {
		nBytesSent += boaWrite(wp,
#ifndef CONFIG_GENERAL_WEB
			"<tr bgcolor=#b7b7b7><td><font size=2>%s</td><td><font size=2>----</td><td><font size=2>----</td></tr>", multilang(LANG_NONE));
#else
			"<tr><td>%s</td><td>----</td><td>----</td></tr>", multilang(LANG_NONE));
#endif
	}
	if (buf)
		free(buf);

	return nBytesSent;
#else
	return 0;
#endif
}

/////////////////////////////////////////////////////////////////////////////
void formReflashClientTbl(request * wp, char *path, char *query)
{
	char *submitUrl;

	submitUrl = boaGetVar(wp, "submit-url", "");
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
}

//////////////////////////////////////////////////////////////////////////////
int isDhcpClientExist(char *name)
{
/*
	char tmpBuf[100];
	struct in_addr intaddr;

	if ( getInAddr(name, IP_ADDR, (void *)&intaddr ) ) {
		snprintf(tmpBuf, 100, "%s/%s-%s.pid", _DHCPC_PID_PATH, _DHCPC_PROG_NAME, name);
		if ( getPid(tmpBuf) > 0)
			return 1;
	}
*/
	return 0;
}


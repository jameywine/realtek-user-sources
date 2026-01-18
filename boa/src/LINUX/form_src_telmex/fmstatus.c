/*
 *      Web server handler routines for System status
 *
 */

#include "../webs.h"
#include "webform.h"
#include "mib.h"
#include "utility.h"
#include "debug.h"
#include <sys/ioctl.h>
#include <linux/if.h>
#include <linux/if_bridge.h>
#include "adsl_drv.h"
#include <stdio.h>
#include <fcntl.h>
#include "signal.h"
#include "../defs.h"
#include "multilang.h"
#include <unistd.h>
#include <sys/sysinfo.h>
#include "../subr_net.h"

static const char IF_UP[] = "up";
static const char IF_DOWN[] = "down";
static const char IF_NA[] = "n/a";
#ifdef EMBED
#ifdef CONFIG_USER_PPPOMODEM
const char PPPOM_CONF[] = "/var/ppp/pppom.conf";
#endif //CONFIG_USER_PPPOMODEM
#endif
#ifdef CONFIG_TELMEX_DEV
#include "rtk/ponmac.h"
#include "rtk/gpon.h"
#include "rtk/epon.h"
#include "rtk/stat.h"
#include "rtk/switch.h"
#if defined(CONFIG_COMMON_RT_API)
#include <rtk/rt/rt_stat.h>
#include <rtk/rt/rt_epon.h>
#include <rtk/rt/rt_gpon.h>
#include <rtk/rt/rt_switch.h>
#endif
#endif

//#if defined(CONFIG_RTL_8676HWNAT)
void formLANPortStatus(request * wp, char *path, char *query)
{
	char *submitUrl, *strSubmitR, *strSubmitApply;
	unsigned char lanport_cap_tbl[SW_LAN_PORT_NUM];
	strSubmitR = boaGetVar(wp, "refresh", "");
	// Refresh
	if (strSubmitR[0]) {
		goto setOk_filter;
	}

	strSubmitApply = boaGetVar(wp, "apply", "");
	// Apply
	if (strSubmitApply[0]) {
		char *str;
		int i;

		memset(lanport_cap_tbl, 0, sizeof(lanport_cap_tbl));
		for(i=0; i<SW_LAN_PORT_NUM; i++)
		{
			char nameStr[32];
			snprintf(nameStr, sizeof(nameStr), "port_status_config%d", i);
			str = boaGetVar(wp, nameStr, "");
			if(str)
			{
				lanport_cap_tbl[i] = atoi(str);
#ifdef CONFIG_TELMEX_DEV
				if (lanport_cap_tbl[i] == 0)
					syslog(LOG_INFO , "Lan port status change to 10Mbps Half Duplex");
				else if (lanport_cap_tbl[i] == 1)
					syslog(LOG_INFO , "Lan port status change to 10Mbps Full Duplex");
				else if (lanport_cap_tbl[i] == 2)
					syslog(LOG_INFO , "Lan port status change to 100Mbps Half Duplex");
				else if (lanport_cap_tbl[i] == 3)
					syslog(LOG_INFO , "Lan port status change to 100Mbps Full Duplex");
				else if (lanport_cap_tbl[i] == 5)
					syslog(LOG_INFO , "Lan port status change to 1000Mbps Full Duplex");
				else if (lanport_cap_tbl[i] == 6)
					syslog(LOG_INFO , "Lan port status change to Auto Negociation");

#endif
			}
			else
				lanport_cap_tbl[i] = LINK_AUTO;
		}

		mib_set(MIB_LAN_PORT_CAPABILITY, (void *)lanport_cap_tbl);
		applyLanPortSetting();
#ifdef COMMIT_IMMEDIATELY
		Commit();
#endif
	}
setOk_filter:
	submitUrl = boaGetVar(wp, "submit-url", "");
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
  	return;
}
int showLANPortStatus(int eid, request * wp, int argc, char **argv)
{
	int i;
	unsigned char strbuf[256];
	unsigned char strcfgbuf[512];
	for(i=0; i<SW_LAN_PORT_NUM; i++){
		getLANPortStatus(i, strbuf);
		getLANPortConfig(i, strcfgbuf);
#ifndef CONFIG_GENERAL_WEB
		boaWrite(wp,"<tr bgcolor=\"#EEEEEE\">\n"
	    "<td width=20%%><font size=2><b>LAN%d</b></td>\n"
	    "<td width=40%%><font size=2>%s</td>"
	    "<td width=40%%><font size=2>%s</td>\n</tr>", virt2user[i], strbuf, strcfgbuf);
#else
		boaWrite(wp,"<tr>\n"
	    "<td width=20%%>LAN%d</td>\n"
	    "<td width=40%%><font size=2>%s</td>"
	    "<td width=40%%><font size=2>%s</td>\n</tr>", virt2user[i], strbuf, strcfgbuf);
#endif
	}
	return 0;
}
//#endif

void formStatus(request * wp, char *path, char *query)
{
	char *submitUrl, *strSubmitR, tmpBuf[100];
#ifdef CONFIG_PPP
	char *strSubmitP;
	struct data_to_pass_st msg;
	char buff[256];
	unsigned int i, flag, inf;
	FILE *fp;
#endif
#ifdef CONFIG_USER_PPPD
	int vcTotal;
	MIB_CE_ATM_VC_T Entry;
	char tmp[8], tmp2[15];
	char ppppid_str[32];
	int ppp_pid=0;
	int status=1;
#endif
#ifdef CONFIG_USER_PPPOMODEM
	unsigned int cflag[MAX_PPP_NUM+MAX_MODEM_PPPNUM] = {0};
#else
	unsigned int cflag[MAX_PPP_NUM] = {0};
#endif //CONFIG_USER_PPPOMODEM

#ifdef CONFIG_PPP
#ifdef CONFIG_USER_SPPPD
	// for PPP connecting/disconnecting
#ifdef CONFIG_USER_PPPOMODEM
	for (i=0; i<(MAX_PPP_NUM+MAX_MODEM_PPPNUM); i++)
#else
	for (i=0; i<MAX_PPP_NUM; i++)
#endif //CONFIG_USER_PPPOMODEM
	{
		char tmp[15], tp[10];

		sprintf(tp, "ppp%d", i);
		cflag[i] = -1; //initial cflag -> -1, because when ppp index = 0, cflag[i] will = 0.
		if (find_ppp_from_conf(tp)) {
			if (fp=fopen("/tmp/ppp_up_log", "r")) {
				while ( fgets(buff, sizeof(buff), fp) != NULL ) {
					if(sscanf(buff, "%d %d", &inf, &flag) != 2)
						break;
					else {
						if (inf == i)
							cflag[i] = flag;
					}
				}
				fclose(fp);
			}
			sprintf(tmp, "submitppp%d", i);
			strSubmitP = boaGetVar(wp, tmp, "");
			if ( strSubmitP[0] ) {
				if ((strcmp(strSubmitP, multilang(LANG_CONNECT)) == 0)) {
					if (cflag[i] != -1) { /* not be -1 means have value from /tmp/ppp_up_log */
						snprintf(msg.data, BUF_SIZE, "spppctl up %u", i);
						usleep(3000000);
						TRACE(STA_SCRIPT, "%s\n", msg.data);
						write_to_pppd(&msg);
							//add by ramen to resolve for clicking "connect" button twice.
					}
				} else if (strcmp(strSubmitP, multilang(LANG_DISCONNECT)) == 0) {

					snprintf(msg.data, BUF_SIZE, "spppctl down %u", i);
					TRACE(STA_SCRIPT, "%s\n", msg.data);
					write_to_pppd(&msg);
						//add by ramen to resolve for clicking "disconnect" button twice.
				} else {
					strcpy(tmpBuf, multilang(LANG_INVALID_PPP_ACTION));
					goto setErr_filter;
				}
			}
		}
	}
#endif // CONFIG_USER_SPPPD
#ifdef CONFIG_USER_PPPD
	vcTotal = mib_chain_total(MIB_ATM_VC_TBL);
	for (i = 0; i < vcTotal; i++) {
	/* get the specified chain record */
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&Entry))
			return;

		if (Entry.cmode != CHANNEL_MODE_PPPOE && Entry.cmode != CHANNEL_MODE_PPPOA)
			continue;

		ifGetName(Entry.ifIndex, tmp, sizeof(tmp));
		sprintf(tmp2, "submit%s", tmp);
		strSubmitP = boaGetVar(wp, tmp2, "");
		if ( strSubmitP[0] ) {
			snprintf(ppppid_str, 32, "%s/ppp%u.pid", PPPD_CONFIG_FOLDER, PPP_INDEX(Entry.ifIndex));
			ppp_pid = read_pid((char *)ppppid_str);

			if ((strcmp(strSubmitP, multilang(LANG_CONNECT)) == 0)) {
				if ((0 != access((const char *)ppppid_str, F_OK)) && (Entry.pppCtype == MANUAL)) {
					ifGetName(PHY_INTF(Entry.ifIndex), tmp, sizeof(tmp));
					connectPPP(tmp, &Entry, Entry.cmode);
				}
			} else if (strcmp(strSubmitP, multilang(LANG_DISCONNECT)) == 0) {
				if (ppp_pid > 0)
					kill(ppp_pid, SIGHUP);
			} else {
				strcpy(tmpBuf, multilang(LANG_INVALID_PPP_ACTION));
				goto setErr_filter;
			}
		}
	}
#endif	// CONFIG_USER_PPPD
#endif

	strSubmitR = boaGetVar(wp, "refresh", "");
	// Refresh
	if (strSubmitR[0]) {
		goto setOk_filter;
	}

setOk_filter:
	submitUrl = boaGetVar(wp, "submit-url", "");
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
  	return;

setErr_filter:
	ERR_MSG(tmpBuf);
}

void formDate(request * wp, char *path, char *query)
{
	char *strVal, *submitUrl;
	time_t tm;
	struct tm tm_time;
	struct timespec ts;

	time(&tm);
	memcpy(&tm_time, localtime(&tm), sizeof(tm_time));

	strVal = boaGetVar(wp, "sys_month", "");
	if (strVal[0])
		tm_time.tm_mon = atoi(strVal);

	strVal = boaGetVar(wp, "sys_day", "");
	if (strVal[0])
		tm_time.tm_mday = atoi(strVal);

	strVal = boaGetVar(wp, "sys_year", "");
	if (strVal[0])
		tm_time.tm_year = atoi(strVal) - 1900;

	strVal = boaGetVar(wp, "sys_hour", "");
	if (strVal[0])
		tm_time.tm_hour = atoi(strVal);

	strVal = boaGetVar(wp, "sys_minute", "");
	if (strVal[0])
		tm_time.tm_min = atoi(strVal);

	strVal = boaGetVar(wp, "sys_second", "");
	if (strVal[0])
		tm_time.tm_sec = atoi(strVal);

	tm = mktime(&tm_time);

	ts.tv_sec = tm;
	ts.tv_nsec = 0;
	if (tm < 0 || clock_settime(CLOCK_REALTIME, &ts) < 0) {
		perror("cannot set date");
	}

	OK_MSG1(multilang(LANG_SYSTEM_DATE_HAS_BEEN_MODIFIED_SUCCESSFULLY_PLEASE_REFLESH_YOUR_STATUS_PAGE), (char *)NULL);
	return;
}

int cpuUtility(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#ifdef CPU_UTILITY	
	unsigned char buffer[256+1]="";

	if (getSYS2Str(SYS_CPU_UTIL, buffer))
		sprintf(buffer, "");
#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "<tr bgcolor=\"#EEEEEE\">\n");
	nBytesSent += boaWrite(wp, "	<td width=40%%><font size=2><b>%s</b></td>\n", multilang(LANG_CPU_UTILITY));
	nBytesSent += boaWrite(wp, "	<td width=60%%><font size=2>%s</td>\n", buffer);
#else
	nBytesSent += boaWrite(wp, "<tr>\n");
	nBytesSent += boaWrite(wp, "    <th width=40%%>%s</th>\n", multilang(LANG_CPU_UTILITY));
	nBytesSent += boaWrite(wp, "	<td width=60%%><font size=2>\n");
	//progress bar
	nBytesSent += boaWrite(wp, "	<div class=\"progress\" style=\"width: 80%%; background-color: rgba(180,180,180,0.9);margin-bottom:0px ;height:15px;\">\n");
	nBytesSent += boaWrite(wp, "	<div class=\"progress-bar progress-bar-success progress-bar-striped progress-bar-animated active\" role=\"progressbar\" aria-valuenow=\"%d\" aria-valuemin=\"0\" aria-valuemax=\"100\" style=\"width:%s\"><font color=\"#FFFFFF\" size=2>%s</font></div>\n", get_cpu_usage(), buffer, buffer);
	nBytesSent += boaWrite(wp, "	</div>\n");
	//progress bar end
	nBytesSent += boaWrite(wp, "	</td>\n");
#endif
	nBytesSent += boaWrite(wp, "</tr>\n");
#endif	
	return nBytesSent;
}

int memUtility(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#ifdef MEM_UTILITY	
	unsigned char buffer[256+1]="";
	
	if (getSYS2Str(SYS_MEM_UTIL, buffer))
		sprintf(buffer, "");
	
#ifndef CONFIG_GENERAL_WEB	
	nBytesSent += boaWrite(wp, "<tr bgcolor=\"#DDDDDD\">\n");
	nBytesSent += boaWrite(wp, "	<td width=40%%><font size=2><b>%s</b></td>\n", multilang(LANG_MEM_UTILITY));
	nBytesSent += boaWrite(wp, "	<td width=60%%><font size=2>%s</td>\n", buffer);
#else
	nBytesSent += boaWrite(wp, "<tr>\n");
	nBytesSent += boaWrite(wp, "    <th width=40%%>%s</th>\n", multilang(LANG_MEM_UTILITY));
	nBytesSent += boaWrite(wp, "    <td width=60%%>\n");
	//progress bar
	nBytesSent += boaWrite(wp, "	<div class=\"progress\" style=\"width: 80%%; background-color: rgba(180,180,180,0.9); margin-bottom:0px ;height:15px;\">\n");
	nBytesSent += boaWrite(wp, "	<div class=\"progress-bar progress-bar-success progress-bar-striped progress-bar-animated active\" role=\"progressbar\" aria-valuenow=\"%d\" aria-valuemin=\"0\" aria-valuemax=\"100\" style=\"width:%s\"><font color=\"#FFFFFF\" size=2>%s</font></div>\n", get_mem_usage(), buffer, buffer);
	nBytesSent += boaWrite(wp, "	</div>\n");
	//progress bar end
	nBytesSent += boaWrite(wp, "	</td>\n");
#endif
	nBytesSent += boaWrite(wp, "</tr>\n");
#endif
	return nBytesSent;
}

#ifdef CONFIG_USER_PPPOMODEM
#undef FILE_LOCK
int wan3GTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#ifndef CONFIG_GENERAL_WEB
	
	nBytesSent += boaWrite(wp, "<br>\n");
	nBytesSent += boaWrite(wp, "<table width=600 border=0>\n");
	nBytesSent += boaWrite(wp, "  <tr>\n");
	nBytesSent += boaWrite(wp, "	<td width=100%% colspan=5 bgcolor=\"#008000\">\n"
								  " 	 <font color=\"#FFFFFF\" size=2><b>3G %s</b></font>\n"
								  "    </td>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </tr>\n");
	nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#808080\">\n"
								  "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
 	                              "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
 	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
 	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
 	                              "    <td width=\"20%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "  </tr>\n",
#else
	nBytesSent += boaWrite(wp, "<div class=\"column\">\n");
	nBytesSent += boaWrite(wp, "<div class=\"column_title\">\n");
	nBytesSent += boaWrite(wp, "   <div class=\"column_title_left\"></div>\n"
	                              "      <p>3G %s</p>\n"
	                              "    <div class=\"column_title_right\"></div>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </div>\n");

	nBytesSent += boaWrite(wp, "  <div class=\"data_common data_vertical\">\n"
								"<table>"
                              	      "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"20%%\" align=center>%s</th>\n"
	                              "  </tr>\n",
#endif	              
				multilang(LANG_INTERFACE), multilang(LANG_PROTOCOL), multilang(LANG_IP_ADDRESS),
				multilang(LANG_GATEWAY), multilang(LANG_STATUS));

	{
		MIB_WAN_3G_T entry,*p;
		p=&entry;
		if( mib_chain_get( MIB_WAN_3G_TBL, 0, (void*)p) && p->enable )
		{
			int mppp_idx;
			char mppp_ifname[IFNAMSIZ];
			char mppp_protocol[10];
			char mppp_ipaddr[20];
			char mppp_remoteip[20];
			char *mppp_status;
			char mppp_uptime[20]="";
			char mppp_totaluptime[20]="";
			struct in_addr inAddr;
			int flags;
			char *temp;
			int pppConnectStatus, pppDod;
			FILE *fp;
			#ifdef FILE_LOCK
			struct flock flpom;
			int fdpom;
			#endif

			mppp_idx=MODEM_PPPIDX_FROM;
			sprintf( mppp_ifname, "ppp%d", mppp_idx );
			strcpy( mppp_protocol, "PPP" );

			if (getInAddr( mppp_ifname, IP_ADDR, (void *)&inAddr) == 1)
			{
				sprintf( mppp_ipaddr, "%s",   inet_ntoa(inAddr) );
				if (strcmp(mppp_ipaddr, "64.64.64.64") == 0)
					strcpy(mppp_ipaddr, "");
			}else
				strcpy( mppp_ipaddr, "" );

			if (getInAddr( mppp_ifname, DST_IP_ADDR, (void *)&inAddr) == 1)
			{
				struct in_addr gw_in;
				char gw_tmp[20];
				gw_in.s_addr=htonl(0x0a404040+mppp_idx);
				sprintf( gw_tmp, "%s",    inet_ntoa(gw_in) );

				sprintf( mppp_remoteip, "%s",   inet_ntoa(inAddr) );
				if( strcmp(mppp_remoteip, gw_tmp)==0 )
					strcpy(mppp_remoteip, "");
				else if (strcmp(mppp_remoteip, "64.64.64.64") == 0)
					strcpy(mppp_remoteip, "");
			}else
				strcpy( mppp_remoteip, "" );


			if (getInFlags( mppp_ifname, &flags) == 1)
			{
				if (flags & IFF_UP) {
					if (getInAddr(mppp_ifname, IP_ADDR, (void *)&inAddr) == 1) {
						temp = inet_ntoa(inAddr);
						if (strcmp(temp, "64.64.64.64"))
							mppp_status = (char *)IF_UP;
						else
							mppp_status = (char *)IF_DOWN;
					}else
						mppp_status = (char *)IF_DOWN;
				}else
					mppp_status = (char *)IF_DOWN;
			}else
				mppp_status = (char *)IF_NA;

			if (strcmp(mppp_status, (char *)IF_UP) == 0)
				pppConnectStatus = 1;
			else{
				pppConnectStatus = 0;
				mppp_ipaddr[0] = '\0';
				mppp_remoteip[0] = '\0';
			}

			if(p->backup || p->ctype==CONNECT_ON_DEMAND && p->idletime!=0) //added by paula, 3g backup PPP
				pppDod=1;
			else
				pppDod=0;

			#ifdef FILE_LOCK
			//file locking
			fdpom = open(PPPOM_CONF, O_RDWR);
			if (fdpom != -1) {
				flpom.l_type = F_WRLCK;
				flpom.l_whence = SEEK_SET;
				flpom.l_start = 0;
				flpom.l_len = 0;
				flpom.l_pid = getpid();
				if (fcntl(fdpom, F_SETLKW, &flpom) == -1)
					printf("pppom write lock failed\n");
				//printf( "wan3GTable: pppom write lock successfully\n" );
			}
			#endif
			if (!(fp=fopen(PPPOM_CONF, "r")))
				printf("%s not exists.\n", PPPOM_CONF);
			else {
				char	buff[256], tmp1[20], tmp2[20], tmp3[20], tmp4[20];

				fgets(buff, sizeof(buff), fp);
				if( fgets(buff, sizeof(buff), fp) != NULL )
				{
					if (sscanf(buff, "%s%*s%s%s", tmp1, tmp2, tmp3) != 3)
					{
						printf("Unsuported pppoa configuration format\n");
					}else {
						if( !strcmp(mppp_ifname,tmp1) )
						{
							strcpy(mppp_uptime, tmp2);
							strcpy(mppp_totaluptime, tmp3);
						}
					}
				}
				fclose(fp);
			}
			#ifdef FILE_LOCK
			//file unlocking
			if (fdpom != -1) {
				flpom.l_type = F_UNLCK;
				if (fcntl(fdpom, F_SETLK, &flpom) == -1)
					printf("pppom write unlock failed\n");
				close(fdpom);
				//printf( "wan3GTable: pppom write unlock successfully\n" );
			}
			#endif
#ifndef CONFIG_GENERAL_WEB
			nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#EEEEEE\">\n"
			                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
			                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
			                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n"
			                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n",
			                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

			nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\"><font size=2>%s %s / %s ",
								mppp_status, mppp_uptime, mppp_totaluptime );
			if(!pppDod)
			{
				nBytesSent += boaWrite(wp, "<input type=\"submit\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s'); return on_submit(this)\">\n",
							(pppConnectStatus==1) ?
							multilang(LANG_DISCONNECT) : multilang(LANG_CONNECT), mppp_ifname);
			}
#else
			nBytesSent += boaWrite(wp, "  <tr>\n"
										  "    <td align=center width=\"15%%\">%s</td>\n"
										  "    <td align=center width=\"15%%\">%s</td>\n"
										  "    <td align=center width=\"25%%\">%s</td>\n"
										  "    <td align=center width=\"25%%\">%s</td>\n",					   
										  mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

			nBytesSent += boaWrite(wp, "	<td align=center width=\"20%%\">%s %s / %s ",
								mppp_status, mppp_uptime, mppp_totaluptime );
			if(!pppDod)
			{
				nBytesSent += boaWrite(wp, "<input class=\"inner_btn\" type=\"submit\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s'); return on_submit(this)\">\n",
							(pppConnectStatus==1) ?
							multilang(LANG_DISCONNECT) : multilang(LANG_CONNECT), mppp_ifname);
			}
#endif
			nBytesSent += boaWrite(wp, "	</td>\n");
			nBytesSent += boaWrite(wp, "  </tr>\n");
		}
	}

	nBytesSent += boaWrite(wp, "</table>");
#ifdef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "</div></div>");
#endif

	return nBytesSent;
}
#else
int wan3GTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	return nBytesSent;
}
#endif //CONFIG_USER_PPPOMODEM

#if defined(CONFIG_USER_PPTP_CLIENT_PPTP) || defined(CONFIG_USER_PPTP_CLIENT)
int wanPPTPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	MIB_PPTP_T Entry;
	unsigned int entryNum, i;

#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "<br>\n");
	nBytesSent += boaWrite(wp, "<table width=600 border=0>\n");
	nBytesSent += boaWrite(wp, "  <tr>\n");
	nBytesSent += boaWrite(wp, "    <td width=100%% colspan=5 bgcolor=\"#008000\">\n"
	                              "      <font color=\"#FFFFFF\" size=2><b>PPTP %s</b></font>\n"
	                              "    </td>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </tr>\n");

	nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#808080\">\n"
                              	      "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"20%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "  </tr>\n",
#else
	nBytesSent += boaWrite(wp, "<div class=\"column\">\n");
	nBytesSent += boaWrite(wp, "<div class=\"column_title\">\n");
	nBytesSent += boaWrite(wp, "   <div class=\"column_title_left\"></div>\n"
	                              "      <p>PPTP %s</p>\n"
	                              "    <div class=\"column_title_right\"></div>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </div>\n");
	nBytesSent += boaWrite(wp, "  <div class=\"data_common data_vertical\">\n"
								"<table>");
	nBytesSent += boaWrite(wp, "  <tr>\n"
                              	      "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"20%%\" align=center>%s</th>\n"
	                              "  </tr>\n",
#endif
				multilang(LANG_INTERFACE), multilang(LANG_PROTOCOL), multilang(LANG_IP_ADDRESS),
				multilang(LANG_GATEWAY), multilang(LANG_STATUS));

	entryNum = mib_chain_total(MIB_PPTP_TBL);
	for (i=0; i<entryNum; i++)
	{
		char mppp_ifname[IFNAMSIZ];
		char mppp_protocol[10];
		char mppp_ipaddr[20];
		char mppp_remoteip[20];
		char *mppp_status;
		struct in_addr inAddr;
		int flags;

		if (!mib_chain_get(MIB_PPTP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		ifGetName(Entry.ifIndex, mppp_ifname, sizeof(mppp_ifname));
		strcpy( mppp_protocol, "PPP" );

		if (getInAddr( mppp_ifname, IP_ADDR, (void *)&inAddr) == 1)
		{
			sprintf( mppp_ipaddr, "%s",   inet_ntoa(inAddr) );
		}else
			strcpy( mppp_ipaddr, "" );

		if (getInAddr( mppp_ifname, DST_IP_ADDR, (void *)&inAddr) == 1)
		{
			sprintf( mppp_remoteip, "%s",   inet_ntoa(inAddr) );
		}else
			strcpy( mppp_remoteip, "" );

		if (getInFlags( mppp_ifname, &flags) == 1)
		{
			if (flags & IFF_UP) {
				mppp_status = (char *)IF_UP;
			}else
				mppp_status = (char *)IF_DOWN;
		}else
			mppp_status = (char *)IF_NA;
#ifndef CONFIG_GENERAL_WEB
		nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#EEEEEE\">\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\"><font size=2>%s ",
							mppp_status );
#else
		nBytesSent += boaWrite(wp, "  <tr>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\">%s ",
							mppp_status );
#endif
		nBytesSent += boaWrite(wp, "	</td>\n");
		nBytesSent += boaWrite(wp, "  </tr>\n");

	}
	nBytesSent += boaWrite(wp, "</table>");
#ifdef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "</div></div>");
#endif
	return nBytesSent;
}
#else
int wanPPTPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	return nBytesSent;
}
#endif //CONFIG_USER_PPTP_CLIENT_PPTP

#if defined(CONFIG_USER_L2TPD_L2TPD) || defined(CONFIG_USER_XL2TPD)
int wanL2TPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	MIB_L2TP_T Entry;
	unsigned int entryNum, i;

#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "<br>\n");
	nBytesSent += boaWrite(wp, "<table width=600 border=0>\n");
	nBytesSent += boaWrite(wp, "  <tr>\n");
	nBytesSent += boaWrite(wp, "    <td width=100%% colspan=5 bgcolor=\"#008000\">\n"
	                              "      <font color=\"#FFFFFF\" size=2><b>L2TP %s</b></font>\n"
	                              "    </td>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </tr>\n");

	nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#808080\">\n"
                              	      "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s %s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s %s</b></font></td>\n"
	                              "    <td width=\"20%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "  </tr>\n",
#else
	nBytesSent += boaWrite(wp, "<div class=\"column\">\n");
	nBytesSent += boaWrite(wp, "<div class=\"column_title\">\n");
	nBytesSent += boaWrite(wp, "   <div class=\"column_title_left\"></div>\n"
	                              "      <p>L2TP %s</p>\n"
	                              "    <div class=\"column_title_right\"></div>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </div>\n");
	nBytesSent += boaWrite(wp, "  <div class=\"data_common data_vertical\">\n"
								"<table>");
								
	nBytesSent += boaWrite(wp, "  <tr>\n"
                              	      "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s %s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s %s</th>\n"
	                              "    <th width=\"20%%\" align=center>%s</th>\n"
	                              "  </tr>\n",
#endif
		multilang(LANG_INTERFACE), multilang(LANG_PROTOCOL), multilang(LANG_LOCAL),
		multilang(LANG_IP_ADDRESS), multilang(LANG_REMOTE), multilang(LANG_IP_ADDRESS),
		multilang(LANG_STATUS));

	entryNum = mib_chain_total(MIB_L2TP_TBL);
	for (i=0; i<entryNum; i++)
	{
		char mppp_ifname[IFNAMSIZ];
		char mppp_protocol[10];
		char mppp_ipaddr[20];
		char mppp_remoteip[20];
		char *mppp_status;
		struct in_addr inAddr;
		int flags;

		if (!mib_chain_get(MIB_L2TP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		ifGetName(Entry.ifIndex, mppp_ifname, sizeof(mppp_ifname));
		strcpy( mppp_protocol, "PPP" );

		if (getInAddr( mppp_ifname, IP_ADDR, (void *)&inAddr) == 1)
		{
			sprintf( mppp_ipaddr, "%s",   inet_ntoa(inAddr) );
		}else
			strcpy( mppp_ipaddr, "" );

		if (getInAddr( mppp_ifname, DST_IP_ADDR, (void *)&inAddr) == 1)
		{
			sprintf( mppp_remoteip, "%s",   inet_ntoa(inAddr) );
		}else
			strcpy( mppp_remoteip, "" );

		if (getInFlags( mppp_ifname, &flags) == 1)
		{
			if (flags & IFF_UP) {
				mppp_status = (char *)IF_UP;
			}else
				mppp_status = (char *)IF_DOWN;
		}else
			mppp_status = (char *)IF_NA;
#ifndef CONFIG_GENERAL_WEB
		nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#EEEEEE\">\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\"><font size=2>%s ",
							mppp_status );
#else
		nBytesSent += boaWrite(wp, "  <tr>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\">%s ",
							mppp_status );
#endif

		nBytesSent += boaWrite(wp, "	</td>\n");
		nBytesSent += boaWrite(wp, "  </tr>\n");

	}
	nBytesSent += boaWrite(wp, "</table>");
#ifdef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "</div></div>");
#endif
	return nBytesSent;
}
#else
int wanL2TPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	return nBytesSent;
}
#endif //CONFIG_USER_L2TPD_L2TPD

#ifdef CONFIG_NET_IPIP
int wanIPIPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	MIB_IPIP_T Entry;
	unsigned int entryNum, i;

#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "<br>\n");
	nBytesSent += boaWrite(wp, "<table width=600 border=0>\n");
	nBytesSent += boaWrite(wp, "  <tr>\n");
	nBytesSent += boaWrite(wp, "    <td width=100%% colspan=5 bgcolor=\"#008000\">\n"
	                              "      <font color=\"#FFFFFF\" size=2><b>IPIP %s</b></font>\n"
	                              "    </td>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </tr>\n");

	nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#808080\">\n"
                              	      "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"15%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"25%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "    <td width=\"20%%\" align=center><font size=2><b>%s</b></font></td>\n"
	                              "  </tr>\n",
#else
	nBytesSent += boaWrite(wp, "<div class=\"column\">\n");
	nBytesSent += boaWrite(wp, "<div class=\"column_title\">\n");
	nBytesSent += boaWrite(wp, "   <div class=\"column_title_left\"></div>\n"
	                              "      <p>IPIP %s</p>\n"
	                              "    <div class=\"column_title_right\"></div>\n", multilang(LANG_CONFIGURATION));
	nBytesSent += boaWrite(wp, "  </div>\n");
	nBytesSent += boaWrite(wp, "  <div class=\"data_common data_vertical\">\n"
								"<table>"
	nBytesSent += boaWrite(wp, "  <tr>\n"
                              	      "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"15%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"25%%\" align=center>%s</th>\n"
	                              "    <th width=\"20%%\" align=center>%s</th>\n"
	                              "  </tr>\n",
#endif	                          
				multilang(LANG_INTERFACE), multilang(LANG_PROTOCOL), multilang(LANG_IP_ADDRESS),
				multilang(LANG_GATEWAY), multilang(LANG_STATUS));

	entryNum = mib_chain_total(MIB_IPIP_TBL);
	for (i=0; i<entryNum; i++)
	{
		char mppp_ifname[IFNAMSIZ];
		char mppp_protocol[10];
		char mppp_ipaddr[20];
		char mppp_remoteip[20];
		char *mppp_status;
		struct in_addr inAddr;
		int flags;

		if (!mib_chain_get(MIB_IPIP_TBL, i, (void *)&Entry))
		{
			boaError(wp, 400, "Get chain record error!\n");
			return -1;
		}

		snprintf(mppp_ipaddr, 20, "%s", inet_ntoa(*((struct in_addr *)&Entry.saddr)));
		snprintf(mppp_remoteip, 20, "%s", inet_ntoa(*((struct in_addr *)&Entry.daddr)));
		ifGetName(Entry.ifIndex, mppp_ifname, sizeof(mppp_ifname));
		strcpy( mppp_protocol, "IPinIP" );

		if (getInFlags( mppp_ifname, &flags) == 1)
		{
			if (flags & IFF_UP) {
				mppp_status = (char *)IF_UP;
			}else
				mppp_status = (char *)IF_DOWN;
		}else
			mppp_status = (char *)IF_DOWN;

#ifndef CONFIG_GENERAL_WEB
		nBytesSent += boaWrite(wp, "  <tr bgcolor=\"#EEEEEE\">\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"15%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n"
		                              "    <td align=center width=\"25%%\"><font size=2>%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\"><font size=2>%s ",
							mppp_status );
#else
		nBytesSent += boaWrite(wp, "  <tr>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"15%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n"
		                              "    <td align=center width=\"25%%\">%s</td>\n",
		                              mppp_ifname, mppp_protocol, mppp_ipaddr, mppp_remoteip);

		nBytesSent += boaWrite(wp, "    <td align=center width=\"20%%\">%s ",
							mppp_status );
#endif
		nBytesSent += boaWrite(wp, "	</td>\n");
		nBytesSent += boaWrite(wp, "  </tr>\n");

	}
	nBytesSent += boaWrite(wp, "</table>");
#ifdef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "</div></div>");
#endif
	return nBytesSent;
}
#else
int wanIPIPTable(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	return nBytesSent;
}
#endif //CONFIG_NET_IPIP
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

static char *getPPPoEErrorString(int error)
{
	switch (error) {
		case ERROR_NONE:						return "ERROR_NONE";
		case ERROR_ISP_TIME_OUT:				return "ISP_TIME_OUT";
		case ERROR_COMMAND_ABORTED:			return "COMMAND_ABORTED";
		case ERROR_NOT_ENABLED_FOR_INTERNET: 	return "NOT_ENABLED_FOR_INTERNET";
		case ERROR_BAD_PHONE_NUMBER:			return "BAD_PHONE_NUMBER";
		case ERROR_USER_DISCONNECT:			return "USER_DISCONNECT";
		case ERROR_ISP_DISCONNECT:				return "ISP_DISCONNECT";
		case ERROR_IDLE_DISCONNECT:			return "IDLE_DISCONNECT";
		case ERROR_FORCED_DISCONNECT: 		return "FORCED_DISCONNECT";
		case ERROR_SERVER_OUT_OF_RESOURCES:	return "SERVER_OUT_OF_RESOURCES";
		case ERROR_RESTRICTED_LOGON_HOURS:	return "RESTRICTED_LOGON_HOURS";
		case ERROR_ACCOUNT_DISABLED:			return "ACCOUNT_DISABLED";
		case ERROR_ACCOUNT_EXPIRED:			return "ACCOUNT_EXPIRED";
		case ERROR_PASSWORD_EXPIRED: 			return "PASSWORD_EXPIRED";
		case ERROR_AUTHENTICATION_FAILURE:		return "AUTH_FAILURE";
		case ERROR_NO_DIALTONE:				return "NO_DIALTONE";
		case ERROR_NO_CARRIER:					return "NO_CARRIER";
		case ERROR_NO_ANSWER:					return "NO_ANSWER";
		case ERROR_LINE_BUSY: 					return "LINE_BUSY";
		case ERROR_UNSUPPORTED_BITSPERSECOND:	return "UNSUPPORTED_BITSPERSECOND";
		case ERROR_TOO_MANY_LINE_ERRORS:		return "TOO_MANY_LINE_ERRORS";
		case ERROR_IP_CONFIGURATION:			return "IP_CONFIGURATION";
		case ERROR_UNKNOWN: 					return "ERROR_UNKNOWN";
	}
	return "ERROR_UNKNOWN";
}

int getFailReasonbyIfindex(unsigned int ifindex, char* reasonStr)
{
	FILE *fp;
	char buff[64];
	int pppindex, pppif, failReason=-1;

	pppindex = PPP_INDEX(ifindex);
	if(pppindex > MAX_PPP_NUM)
		return -1;

	fp = fopen("/tmp/ppp_error_log", "r");
	if (fp) {
		while (fgets(buff, sizeof(buff), fp) != NULL) {
			sscanf(buff, "%d:%d", &pppif, &failReason);
			if (pppindex == pppif)
			{
				sprintf(reasonStr, getPPPoEErrorString(failReason));
				fclose(fp);
				return 0;
			}
		}
		fclose(fp);
	}

	sprintf(reasonStr, "ERROR_UNKNOWN");
	return 0;
}

// Jenny, current status
int wanConfList(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	int in_turn=0, ifcount=0;
	int i;
#ifdef CONFIG_00R0
	struct wstatus_info sEntry[MAX_VC_NUM+MAX_PPP_NUM]={0};
	char wanMac[30]={0};
#else
	struct wstatus_info sEntry[MAX_VC_NUM+MAX_PPP_NUM];
#endif
#ifdef CONFIG_TELMEX_DEV
	unsigned int pon_mode=0;
	unsigned int reason_written=0;
#endif

	ifcount = getWanStatus(sEntry, MAX_VC_NUM+MAX_PPP_NUM);
#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp, "<tr bgcolor=\"#808080\">"
	"<td width=\"8%%\" align=center><font size=2><b>%s</b></font></td>\n"
#if defined(CONFIG_LUNA)
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
#ifdef CONFIG_00R0
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
#endif
#if (defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE)) || !defined(CONFIG_RTK_DEV_AP)
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
#endif
#else
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
#endif
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td>\n"
	"<td width=\"22%%\" align=center><font size=2><b>%s</b></font></td>\n"
	"<td width=\"22%%\" align=center><font size=2><b>%s</b></font></td>\n"
	"<td width=\"12%%\" align=center><font size=2><b>%s</b></font></td></tr>\n",
#else
	nBytesSent += boaWrite(wp, "<tr>"
	"<th width=\"8%%\" align=center>%s</th>\n"
#if defined(CONFIG_LUNA)
	"<th width=\"12%%\" align=center>%s</th>\n"
#ifdef CONFIG_00R0
	"<th width=\"12%%\" align=center>%s</th>\n"
#endif
#if (defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE)) || !defined(CONFIG_RTK_DEV_AP)
	"<th width=\"12%%\" align=center>%s</th>\n"
#endif
#else
	"<th width=\"12%%\" align=center>%s</th>\n"
	"<th width=\"12%%\" align=center>%s</th>\n"
#endif
	"<th width=\"12%%\" align=center>%s</th>\n"
#ifdef CONFIG_00R0
	"<th width=\"22%%\" align=center>%s / %s</th>\n"
#else
	"<th width=\"22%%\" align=center>%s</th>\n"
#endif
	"<th width=\"22%%\" align=center>%s</th>\n"
	"<th width=\"12%%\" align=center>%s</th></tr>\n",
#endif
	multilang(LANG_INTERFACE), 
#if defined(CONFIG_LUNA)	
	multilang(LANG_VLAN_ID), 
#ifdef CONFIG_00R0
	multilang(LANG_MAC),
#endif
#if (defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE)) || !defined(CONFIG_RTK_DEV_AP)
	multilang(LANG_CONNECTION_TYPE),
#endif
#else	
	multilang(LANG_VPI_VCI), multilang(LANG_ENCAPSULATION),
#endif	
	multilang(LANG_PROTOCOL), multilang(LANG_IP_ADDRESS), 
#ifdef CONFIG_00R0
	multilang(LANG_SUBNET_MASK), 
#endif
	multilang(LANG_GATEWAY),
	multilang(LANG_STATUS));
	in_turn = 0;
	for (i=0; i<ifcount; i++) {
		if ( sEntry[i].ipver == IPVER_IPV6 ) 
			continue;
#ifndef CONFIG_GENERAL_WEB
		if (in_turn == 0)
			nBytesSent += boaWrite(wp, "<tr bgcolor=\"#EEEEEE\">\n");
		else
			nBytesSent += boaWrite(wp, "<tr bgcolor=\"#DDDDDD\">\n");
#else
		if (in_turn == 0)
			nBytesSent += boaWrite(wp, "<tr>\n");
#endif

#ifdef CONFIG_00R0
		//setup Mac
		char ifname[IFNAMSIZ] = {0};
		unsigned char hwaddr[MAC_ADDR_LEN];
#ifdef CONFIG_RTL_MULTI_ETH_WAN
		snprintf( ifname, IFNAMSIZ, "%s%d", ALIASNAME_MWNAS, ETH_INDEX(sEntry[i].ifIndex));
#else
		snprintf( ifname, IFNAMSIZ,  "%s%u", ALIASNAME_NAS, ETH_INDEX(sEntry[i].ifIndex) );
#endif
		getMacAddr(ifname, hwaddr);
		sprintf(wanMac,"%.02x:%.02x:%.02x:%.02x:%.02x:%.02x",hwaddr[0],hwaddr[1],hwaddr[2],hwaddr[3],hwaddr[4],hwaddr[5]);
#endif
		in_turn ^= 0x01;
		nBytesSent += boaWrite(wp,
#ifndef CONFIG_GENERAL_WEB
		"<td align=center width=\"5%%\"><font size=2>%s</td>\n"
#if defined(CONFIG_LUNA)
		"<td align=center width=\"1%%\"><font size=2>%d</td>\n"
#ifdef CONFIG_00R0
		"<td align=center width=\"9%%\"><font size=2>%s</td>\n"
#endif
#if defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE) || !defined(CONFIG_RTK_DEV_AP)
		"<td align=center width=\"9%%\"><font size=2>%s</td>\n"
#endif
#else
		"<td align=center width=\"5%%\"><font size=2>%s</td>\n"
		"<td align=center width=\"5%%\"><font size=2>%s</td>\n"
#endif		
		"<td align=center width=\"5%%\"><font size=2>%s</td>\n"
		"<td align=center width=\"10%%\"><font size=2>%s</td>\n"
		"<td align=center width=\"10%%\"><font size=2>%s</td>\n"
		"<td align=center width=\"23%%\"><font size=2>%s\n",
#else
		"<td align=center width=\"5%%\">%s</td>\n"
#if defined(CONFIG_LUNA)
		"<td align=center width=\"1%%\">%d</td>\n"
#ifdef CONFIG_00R0
		"<td align=center width=\"9%%\">%s</td>\n"
#endif
#if (defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE)) || !defined(CONFIG_RTK_DEV_AP)
		"<td align=center width=\"9%%\">%s</td>\n"
#endif
#else
		"<td align=center width=\"5%%\">%s</td>\n"
		"<td align=center width=\"5%%\">%s</td>\n"
#endif		
		"<td align=center width=\"5%%\">%s</td>\n"
#ifdef CONFIG_00R0
		"<td align=center width=\"10%%\">%s / %s</td>\n"
#else
		"<td align=center width=\"10%%\">%s</td>\n"
#endif
		"<td align=center width=\"10%%\">%s</td>\n"
		"<td align=center width=\"23%%\">%s\n",
#endif
		sEntry[i].ifDisplayName,
#if defined(CONFIG_LUNA)
		sEntry[i].vid, 
#ifdef CONFIG_00R0
		wanMac, 
#endif

#if (defined(CONFIG_RTK_DEV_AP) && defined(CONFIG_USER_RTK_WAN_CTYPE)) || !defined(CONFIG_RTK_DEV_AP)
		sEntry[i].serviceType,
#endif
#else
		sEntry[i].vpivci, sEntry[i].encaps,
#endif		
		sEntry[i].protocol, sEntry[i].ipAddr, 
#ifdef CONFIG_00R0
		sEntry[i].mask, 
#endif
		sEntry[i].remoteIp, sEntry[i].strStatus);
		if (sEntry[i].cmode == CHANNEL_MODE_PPPOE || sEntry[i].cmode == CHANNEL_MODE_PPPOA) { // PPP mode
			if(1==sEntry[i].itf_state)
			{
#ifdef CONFIG_USER_PPPD
				unsigned int uptime, h=0, m=0, d=0;
				rtk_get_pppd_uptime(sEntry[i].ifname, &uptime);
				sprintf(sEntry[i].uptime, "%u", uptime);
				d = uptime/86400;
				h = (uptime/3600)%24;
				m = (uptime/60)%60;
				uptime = uptime%60;
				if (d)
					nBytesSent += boaWrite(wp, " %d day(s)", d);
				nBytesSent += boaWrite(wp, " %02d:%02d:%02d ", h, m, uptime);
#else
				nBytesSent += boaWrite(wp, " %s / %s ", sEntry[i].uptime, sEntry[i].totaluptime);
#endif
			}
			else
			{
#ifdef CONFIG_TELMEX_DEV
				mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode));
				if(pon_mode==GPON_MODE)
				{
					int onu;
					onu = getGponONUState();
					if(5!=onu)
					{
						reason_written=1;
						nBytesSent += boaWrite(wp, " %s ", "PON_DISCONNECT");
					}
				}
				else if(pon_mode==EPON_MODE)
				{
					int entryNum=0;
					int eponIdx=0;
					
					entryNum = rtk_pon_getEponllidEntryNum();
					if(entryNum>0)
					{
						for (eponIdx=0; eponIdx<entryNum; eponIdx++)
						{
							int onu = 0;
							onu = getEponONUState(eponIdx);
							if(onu == 5)
							{
								break;
							}
						}
						if(eponIdx==entryNum)
						{
							reason_written=1;
							nBytesSent += boaWrite(wp, " %s ", "PON_DISCONNECT");
						}
					}
				}
				if(!reason_written)
#endif
				{
					char pppReason[64];
					getFailReasonbyIfindex(sEntry[i].ifIndex, pppReason);
					nBytesSent += boaWrite(wp, " %s ", pppReason);
				}

			}
			if (sEntry[i].link_state && !sEntry[i].pppDoD)
				if (sEntry[i].cmode == CHANNEL_MODE_PPPOE)
					nBytesSent += boaWrite(wp,
#ifndef CONFIG_GENERAL_WEB
					//"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s')\">",
					"<input type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s'); return on_submit(this)\">",
#else
					//"<input class=\"inner_btn\" type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s')\">",			
					"<input class=\"inner_btn\" type=\"submit\" id=\"%s\" value=\"%s\" name=\"submit%s\" onClick=\"disButton('%s'); return on_submit(this)\">", 		
#endif
					sEntry[i].ifname, (sEntry[i].itf_state==1) ? "Disconnect" : "Connect",
					sEntry[i].ifname,sEntry[i].ifname);
				else
					nBytesSent += boaWrite(wp,
#ifndef CONFIG_GENERAL_WEB
					//"<input type=\"submit\" value=\"%s\" name=\"submit%s\">"
					"<input type=\"submit\" value=\"%s\" name=\"submit%s\" onClick=\"return on_submit(this)\">"
#else
					//"<input class=\"inner_btn\" type=\"submit\" value=\"%s\" name=\"submit%s\">"
					"<input class=\"inner_btn\" type=\"submit\" value=\"%s\" name=\"submit%s\" onClick=\"return on_submit(this)\">"
#endif
					, (sEntry[i].itf_state==1) ? "Disconnect" : "Connect",
					sEntry[i].ifname);
		}
		nBytesSent += boaWrite(wp, "</td></tr>\n");
	}	
	return nBytesSent;
}

int DHCPSrvStatus(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
#ifndef CONFIG_SFU
	char vChar = 0;
#ifdef CONFIG_USER_DHCP_SERVER
	if ( !mib_get_s( MIB_DHCP_MODE, (void *)&vChar, sizeof(vChar)) )
		return -1;
#endif
#ifndef CONFIG_GENERAL_WEB
	nBytesSent += boaWrite(wp,"<tr bgcolor=\"#EEEEEE\">\n"
				"<td width=\"40%%\">\n"
				"<font size=2><b>DHCP %s</b></td>\n<td width=\"60%%\">\n"
    				"<font size=2>%s</td></tr>\n",
      				multilang(LANG_SERVER),DHCPV4_LAN_SERVER == vChar?multilang(LANG_ENABLED): multilang(LANG_DISABLED));
#else
	nBytesSent += boaWrite(wp,"<tr>\n"
				"<th width=\"40%%\">DHCP %s</th>\n"
				"<td width=\"60%%\">%s</td>"
				"</tr>\n",multilang(LANG_SERVER),DHCPV4_LAN_SERVER == vChar?multilang(LANG_ENABLED): multilang(LANG_DISABLED));
#endif
#endif

	return nBytesSent;
}

#ifdef CONFIG_DEV_xDSL
#define FM_DSL_VER \
"<tr bgcolor=\"#DDDDDD\">" \
"<td width=40%%><font size=2><b>%s</b></td>" \
"<td width=60%%><font size=2>%s</td>" \
"</tr>"

int DSLVer(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent = 0;
	char s_ver[64];

	if(!(WAN_MODE & MODE_ATM) && !(WAN_MODE & MODE_PTM))
		return 0;

	getAdslInfo(ADSL_GET_VERSION, s_ver, 64);
	nBytesSent += boaWrite(wp, (char *)FM_DSL_VER, multilang(LANG_DSP_VERSION) , s_ver);

#ifdef CONFIG_USER_XDSL_SLAVE
	getAdslSlvInfo(ADSL_GET_VERSION, s_ver, 64);
	nBytesSent += boaWrite(wp, (char *)FM_DSL_VER, multilang(LANG_DSP_SLAVE_VERSION), s_ver);
#endif /*CONFIG_USER_XDSL_SLAVE*/

  return nBytesSent;
}

int DSLStatus(int eid, request * wp, int argc, char **argv)
{
#ifndef CONFIG_GENERAL_WEB
	const char FM_DSL_STATUS[] =
		"<tr>\n"
		"<td width=100%% colspan=\"2\" bgcolor=\"#008000\"><font color=\"#FFFFFF\" size=2><b>%s</b></font></td>\n"
		"</tr>\n"
		"<tr bgcolor=\"#EEEEEE\">\n"
		"<td width=40%%><font size=2><b>Operational Status</b></td>\n"
		"<td width=60%%><font size=2>%s</td>\n"
		"</tr>\n"
		"<tr bgcolor=\"#DDDDDD\">\n"
		"<td width=40%%><font size=2><b>Upstream Speed</b></td>\n"
		"<td width=60%%><font size=2>%s&nbsp;kbps&nbsp;</td>\n"
		"</tr>\n"
		"<tr bgcolor=\"#EEEEEE\">\n"
		"<td width=40%%><font size=2><b>Downstream Speed</b></td>\n"
		"<td width=60%%><font size=2>%s&nbsp;kbps&nbsp;</td>\n"
		"</tr>\n";
#else
	const char FM_DSL_STATUS[] =
		"<div class=\"column\">\n"
		"	<div class=\"column_title\">\n"
		"		<div class=\"column_title_left\"></div>\n"
		"		<p>%s</p>\n"
		"		<div class=\"column_title_right\"></div>\n"
		"	</div>\n"
		"	<div class=\"data_common\">"
		"	<table>"
		"		<tr>\n"
		"			<th width=40%%>Operational Status</th>\n"
		"			<td width=60%%>%s</td>\n"
		"		</tr>\n"
		"		<tr>\n"
		"			<th width=40%%>Upstream Speed</td>\n"
		"			<td width=60%%>%s&nbsp;kbps&nbsp;</td>\n"
		"		</tr>\n"
		"		<tr>\n"
		"			<th width=40%%>Downstream Speed</td>\n"
		"			<td width=60%%>%s&nbsp;kbps&nbsp;</td>\n"
		"		</tr>\n"
		"	</table>\n"
		"	</div>\n"
		"</div>\n";
#endif

	int nBytesSent = 0;
	char o_status[64], u_speed[16], d_speed[16];

	if(!(WAN_MODE & MODE_ATM) && !(WAN_MODE & MODE_PTM))
		return 0;

	getSYS2Str(SYS_DSL_OPSTATE, o_status);
	getAdslInfo(ADSL_GET_RATE_US, u_speed, 16);
	getAdslInfo(ADSL_GET_RATE_DS, d_speed, 16);

	nBytesSent += boaWrite(wp, (char *)FM_DSL_STATUS, "DSL", o_status, u_speed, d_speed);

#ifdef LOOP_LENGTH_METER
		char distance[16];
		const char FM_DSL_STATUS_LLM[] = "<tr bgcolor=\"#DDDDDD\">\n"
		"<td width=40%%><font size=2><b>Distance Measurement</b></td>\n"
		"<td width=60%%><font size=2>%s&nbsp;(m)&nbsp;</td>\n"
		"</tr>\n";

	getAdslInfo(ADSL_GET_LOOP_LENGTH_METER, distance, 16);
	nBytesSent += boaWrite(wp, (char *)FM_DSL_STATUS_LLM, distance);
#endif

#ifdef CONFIG_USER_XDSL_SLAVE
	getSYS2Str(SYS_DSL_SLV_OPSTATE, o_status);
	getAdslSlvInfo(ADSL_GET_RATE_US, u_speed, 16);
	getAdslSlvInfo(ADSL_GET_RATE_DS, d_speed, 16);

	nBytesSent += boaWrite(wp, (char *)FM_DSL_STATUS, "DSL Slave", o_status, u_speed, d_speed);
#endif /*CONFIG_USER_XDSL_SLAVE*/

  return nBytesSent;
}
#endif

//#ifdef CONFIG_MCAST_VLAN
struct iptv_mcast_info {
	unsigned int ifIndex;	
	char servName[MAX_NAME_LEN];
	unsigned short vlanId;
	unsigned char enable;
};

#define _PTS			", new it(\"%s\", \"%s\")"
#define _PTI			", new it(\"%s\", %d)"
#define __PME(entry,name)               #name, entry.name


int listWanName(int eid, request * wp, int argc, char **argv)
{
	char ifname[IFNAMSIZ];
	int i, entryNum;
	MIB_CE_ATM_VC_T entry;
	struct iptv_mcast_info mEntry[MAX_VC_NUM + MAX_PPP_NUM] = { 0 };
	
	entryNum = mib_chain_total(MIB_ATM_VC_TBL);
	for (i = 0; i < entryNum; i++) {
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, &entry)) {
			printf("get MIB chain error\n");
			return -1;
		}
		ifGetName(entry.ifIndex, ifname, sizeof(ifname));
		strcpy(mEntry[i].servName,ifname);
		mEntry[i].vlanId = entry.mVid;
		boaWrite(wp,
			 "links.push(new it_nr(\"%d\"" _PTS _PTI "));\n", i,
			 __PME(mEntry[i], servName), __PME(mEntry[i], vlanId));		
	}
	return 0;

}
//#endif

#ifdef CONFIG_00R0
int BootLoaderVersion(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent=0;
	char boot_sw[128], sw_crc1[64], sw_crc2[64], boot_crc[64]={0};
	getSYS2Str(SYS_BOOTLOADER_FWVERSION, boot_sw);
	getSYS2Str(SYS_BOOTLOADER_CRC, boot_crc);
	
	if(boot_crc[0]==0){
		strcpy(boot_crc ,"89c17bda");//Backward compatiable for old bootloader, 89c17bda is calcuated by loader_R3576_9602_nand_demo_dual_boot.img
	}

	getSYS2Str(SYS_FWVERSION_SUM_1, sw_crc1);
	getSYS2Str(SYS_FWVERSION_SUM_2, sw_crc2);
	
	nBytesSent += boaWrite(wp,"<tr bgcolor=\"#DDDDDD\">"
			"<td width=\"40%%\"><b>%s</b></td>\n"
			"<td width=\"60%%\">%s</td>\n</tr>\n"	
			"<tr bgcolor=\"#EEEEEE\">\n"
			"<td width=\"40%%\"><b>%s</b></td>\n"
			"<td width=\"60%%\">%s</td>\n</tr>\n"	
			"<tr bgcolor=\"#DDDDDD\">\n"			
			"<td width=\"40%%\"><b>%s</b></td>\n"
			"<td width=\"60%%\">%s</td>\n</tr>\n"
			"<tr bgcolor=\"#EEEEEE\">\n"
			"<td width=\"40%%\"><b>%s</b></td>\n"
			"<td width=\"60%%\">%s</td>\n</tr> \n",
			multilang(LANG_BOOTLOADER_VERSION), boot_sw,
			multilang(LANG_BOOTLOADER_VERSION_SUM), boot_crc,
			multilang(LANG_FIRMWARE_VERSION_SUM_1), sw_crc1,
			multilang(LANG_FIRMWARE_VERSION_SUM_2), sw_crc2);

	return nBytesSent;
}

int GPONSerialNumber(int eid, request * wp, int argc, char **argv)
{
	int nBytesSent = 0;
	// Use hex number to display first 4 bytes of serial number.
	char sn[64] = {0}, tmpBuf[128] = {0};
	mib_get_s(MIB_GPON_SN, (void *)sn, sizeof(sn));
	sprintf(tmpBuf, "%02X%02X%02X%02X%s", sn[0], sn[1], sn[2], sn[3], &sn[4]);
	
	nBytesSent += boaWrite(wp,"<tr bgcolor=\"#EEEEEE\">"
			"<td width=\"40%%\"><font size=2><b>%s</b></td>\n"
			"<td width=\"60%%\"><font size=2>%s</td>\n</tr>\n",
			multilang(LANG_SERIAL_NUMBER), tmpBuf);

	return nBytesSent;
}

#endif

#ifdef CONFIG_USER_LANNETINFO
#define _DHCPD_PID_FILE			"/var/run/udhcpd.pid"
#define _DHCPD_LEASES_FILE		"/var/udhcpd/udhcpd.leases"

void formDeviceStatus(request * wp, char *path, char *query)
{
#ifdef CONFIG_TELMEX_DEV
	struct in_addr ipaddr;
	char *strValue;
#endif
	char *submitUrl;

#ifdef CONFIG_TELMEX_DEV
	strValue = boaGetVar(wp, "selectip", "");
	if (strValue[0])
	{
		char cmdStr[128];

		printf("%s delete %s\n", __func__, strValue);
		snprintf(cmdStr, sizeof(cmdStr), "arp -d %s", strValue);
		system(cmdStr);

		if (inet_aton(strValue, &ipaddr))
			set_lanhost_force_recycle(ipaddr.s_addr);
	}
#endif
	submitUrl = boaGetVar(wp, "submit-url", "");
	if (submitUrl[0])
		boaRedirect(wp, submitUrl);
	else
		boaDone(wp, 200);
  	return;
}

unsigned char *devTypeString[5] = {
	"OTHER",
	"Phone",
	"PC",
	"Pad",
	"STB",
};

unsigned char *connectionTypeString[2] = {
	"Ethernet",
	"Wifi"
};

int initPageLanNetInfo(int eid, request * wp, int argc, char ** argv)
{
	lanHostInfo_t *pLanNetInfo=NULL;
	unsigned char macString[32]={0};
	struct in_addr lanIP;
	unsigned int count=0;
	int ret=-1, idx;

	ret = get_lan_net_info(&pLanNetInfo, &count);
	if(ret<0)
		goto end;

	for(idx=0; idx<count; idx++)
	{
		memset(macString, 0, 32);
		changeMacToString(pLanNetInfo[idx].mac, macString);
		fillcharZeroToMacString(macString);
		lanIP.s_addr = pLanNetInfo[idx].ip;

		boaWrite (wp, "push(new it_nr(\"%d\""_PTS _PTS _PTI _PTS _PTS _PTS _PTI _PTS"));\n", idx,
			"devName", pLanNetInfo[idx].devName, "devType", devTypeString[pLanNetInfo[idx].devType],
			"port", pLanNetInfo[idx].port, "mac", macString, "ip", inet_ntoa(lanIP), "connectionType", connectionTypeString[pLanNetInfo[idx].connectionType],
			"onlineTime", pLanNetInfo[idx].onLineTime, "latestActiveTime", pLanNetInfo[idx].latestActiveTime);
	}
end:
	if(pLanNetInfo)
		free(pLanNetInfo);

	return ret;
}

int lanNetInfoList(int eid, request * wp, int argc, char **argv)
{
	lanHostInfo_t *pLanNetInfo=NULL;
	unsigned char macString[32]={0};
	struct in_addr lanIP;
	unsigned int count=0;
	int ret=-1, idx;
	int dhcpClientExistFlag=0;
	unsigned long fsize, leaseDbSize;
	char ipAddr[40], macAddr[40], liveTime[80], strExpireTime[80], *buf=NULL, *ptr=NULL;
	uint32_t active_time = 0;
	char strPort[10];
	char *leaseType, *pStatus;
	unsigned int expireTime;
	struct sysinfo info;
	int nBytesSent=0;
#ifdef CONFIG_TELMEX_DEV
	unsigned int days, hours, mins, seconds, remainder;
	char strUpTime[80];
	unsigned int uLTime;

	mib_get_s(MIB_ADSL_LAN_DHCP_LEASE, (void *)&uLTime, sizeof(uLTime));
#endif
	// siganl DHCP server to update lease file
	
	if(getDhcpClientLeasesDB(&buf, &leaseDbSize) > 0)
	{
		dhcpClientExistFlag = 1;
	}
	
	ret = get_lan_net_info(&pLanNetInfo, &count);
	if(ret<0)
		goto end;

	sysinfo(&info);

	for(idx=0; idx<count; idx++)
	{
		memset(macString, 0, 32);
		sprintf(macString, "%02x:%02x:%02x:%02x:%02x:%02x", 
				pLanNetInfo[idx].mac[0],pLanNetInfo[idx].mac[1],pLanNetInfo[idx].mac[2],
				pLanNetInfo[idx].mac[3],pLanNetInfo[idx].mac[4],pLanNetInfo[idx].mac[5]);
		fillcharZeroToMacString(macString);
		lanIP.s_addr = pLanNetInfo[idx].ip;
		strExpireTime[0] = '\0';

		leaseType = "static";
		if (dhcpClientExistFlag)
		{
			ptr = buf;
			fsize = leaseDbSize;
			while (1) {
				ret = getOneDhcpClient(&ptr, &fsize, ipAddr, macAddr, liveTime, &active_time);
				if (ret < 0)
					break;
				if (!memcmp(macString, macAddr, 17))
				{
					#ifndef CONFIG_TELMEX_DEV
					sscanf(liveTime, "%lu", &expireTime);
					expireTime = expireTime - info.uptime;
					snprintf(strExpireTime, sizeof(strExpireTime), "%lu", expireTime);
					#else
					//expireTime = (uLTime>pLanNetInfo[idx].onLineTime)?(uLTime - pLanNetInfo[idx].onLineTime):0;
					sscanf(liveTime, "%lu", &expireTime);
					days = expireTime/(24*60*60);
					remainder = expireTime%(24*60*60);
					hours = remainder/(60*60);
					remainder = remainder%(60*60);
					mins = remainder/60;
					seconds = remainder%60;
					snprintf(strExpireTime, sizeof(strExpireTime), "%dday %02dh %02dmin %02ds", days, hours, mins, seconds);
					#endif
					
					leaseType = "dynamic";
					
					break;
				}
			}
		}

		if (1 == pLanNetInfo[idx].connectionType)//wireless
		{
			if (pLanNetInfo[idx].port < 5)
				strcpy(strPort, "2.4G");//2.4G
			else
				strcpy(strPort, "5G");//5G
		}
		else
		{
			snprintf(strPort, sizeof(strPort), "LAN%d", pLanNetInfo[idx].port);
		}

		pStatus = "Active";

#ifdef CONFIG_TELMEX_DEV
		days = pLanNetInfo[idx].onLineTime/(24*60*60);
		remainder = pLanNetInfo[idx].onLineTime%(24*60*60);
		hours = remainder/(60*60);
		remainder = remainder%(60*60);
		mins = remainder/60;
		seconds = remainder%60;
		if(0 != lanIP.s_addr)
		{
			snprintf(strUpTime, sizeof(strUpTime), "%dday %02dh %02dmin %02ds", days, hours, mins, seconds);
			nBytesSent += boaWrite(wp, "<tr>\n"
					"<td style=\"word-wrap:break-word;word-break:break-all;\"><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2></td>\n"
					"</tr>\n", 
					(strlen(pLanNetInfo[idx].devName)==0)?(char *)macString:(pLanNetInfo[idx].devName), strPort, macString, inet_ntoa(lanIP), connectionTypeString[pLanNetInfo[idx].connectionType],
					pStatus, strUpTime, leaseType, strExpireTime);
		}
#else
		if(0 != lanIP.s_addr)
		{
			nBytesSent += boaWrite(wp, "<tr>\n"
					"<td style=\"word-wrap:break-word;word-break:break-all;\"><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%d</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2></td>\n"
					"</tr>\n", 
					pLanNetInfo[idx].devName, strPort, macString, inet_ntoa(lanIP), connectionTypeString[pLanNetInfo[idx].connectionType],
					pStatus, pLanNetInfo[idx].onLineTime, leaseType, strExpireTime);
		}
#endif
	}

	if(pLanNetInfo)
		free(pLanNetInfo);
	pLanNetInfo = NULL;
	
#ifdef CONFIG_USER_LANNETINFO_COLLECT_OFFLINE_DEVINFO
	ret = get_offline_lan_net_info(&pLanNetInfo, &count, OFFLINELANNETINFOFILE, 0);
	if(ret<0)
		goto end;

	for(idx=0; idx<count; idx++)
	{
		memset(macString, 0, 32);
		sprintf(macString, "%02x:%02x:%02x:%02x:%02x:%02x", 
				pLanNetInfo[idx].mac[0],pLanNetInfo[idx].mac[1],pLanNetInfo[idx].mac[2],
				pLanNetInfo[idx].mac[3],pLanNetInfo[idx].mac[4],pLanNetInfo[idx].mac[5]);
		fillcharZeroToMacString(macString);
		lanIP.s_addr = pLanNetInfo[idx].ip;
		strExpireTime[0] = '\0';
		if(pLanNetInfo[idx].dhcpClientState!=DHCP_CLIENT_NONE)
			leaseType = "dynamic";
		else
			leaseType = "static";
		if (dhcpClientExistFlag)
		{
			ptr = buf;
			fsize = leaseDbSize;
			while (1) {
				ret = getOneDhcpClient(&ptr, &fsize, ipAddr, macAddr, liveTime, &active_time);
				if (ret < 0)
					break;
				if (!memcmp(macString, macAddr, 17))
				{
					sscanf(liveTime, "%lu", &expireTime);
					#ifndef CONFIG_TELMEX_DEV
					expireTime = (expireTime>info.uptime)?(expireTime - info.uptime):0;
					snprintf(strExpireTime, sizeof(strExpireTime), "%lu", expireTime);
					#else
					days = expireTime/(24*60*60);
					remainder = expireTime%(24*60*60);
					hours = remainder/(60*60);
					remainder = remainder%(60*60);
					mins = remainder/60;
					seconds = remainder%60;
					snprintf(strExpireTime, sizeof(strExpireTime), "%dday %02dh %02dmin %02ds", days, hours, mins, seconds);
					#endif
					
					leaseType = "dynamic";
					
					break;
				}
			}
		}
		if (1 == pLanNetInfo[idx].connectionType)//wireless
		{
			if (pLanNetInfo[idx].port < 5)
				strcpy(strPort, "2.4G");//2.4G
			else
				strcpy(strPort, "5G");//5G
		}
		else
		{
			snprintf(strPort, sizeof(strPort), "LAN%d", pLanNetInfo[idx].port);
		}
		snprintf(ipAddr, sizeof(ipAddr), "%s", inet_ntoa(lanIP));

		pStatus = "Inactive";

#ifdef CONFIG_TELMEX_DEV
		days = pLanNetInfo[idx].onLineTime/(24*60*60);
		remainder = pLanNetInfo[idx].onLineTime%(24*60*60);
		hours = remainder/(60*60);
		remainder = remainder%(60*60);
		mins = remainder/60;
		seconds = remainder%60;
		snprintf(strUpTime, sizeof(strUpTime), "%dday %02dh %02dmin %02ds", days, hours, mins, seconds);
		if(0 != lanIP.s_addr)
		{
			nBytesSent += boaWrite(wp, "<tr>\n"
					"<td style=\"word-wrap:break-word;word-break:break-all;\"><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2><a href='#?delete' onClick='removeClick(\"%s\");'><image border=0 src='graphics/del.gif' alt=Delete /></a></td>\n"
					"</tr>\n", 
					(strlen(pLanNetInfo[idx].devName)==0)?(char *)macString:(pLanNetInfo[idx].devName), strPort, macString, inet_ntoa(lanIP), connectionTypeString[pLanNetInfo[idx].connectionType],
					pStatus, strUpTime, leaseType, strExpireTime, ipAddr);
		}
#else
		if(0 != lanIP.s_addr)
		{
			nBytesSent += boaWrite(wp, "<tr>\n"
					"<td style=\"word-wrap:break-word;word-break:break-all;\"><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%d</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2>%s</td>\n"
					"<td><font size=2><a href='#?delete' onClick='removeClick(\"%s\");'><image border=0 src='graphics/del.gif' alt=Delete /></a></td>\n"
					"</tr>\n", 
					pLanNetInfo[idx].devName, strPort, macString, inet_ntoa(lanIP), connectionTypeString[pLanNetInfo[idx].connectionType],
					pStatus, pLanNetInfo[idx].onLineTime, leaseType, strExpireTime, ipAddr);
		}
#endif
	}
#endif

end:
	if (buf)
		free(buf);
	if(pLanNetInfo)
		free(pLanNetInfo);

	return ret;
}

int DMZStatusList(int eid, request * wp, int argc, char **argv)
{
	lanHostInfo_t *pLanNetInfo=NULL;
	int ret=-1, idx;
	unsigned int count=0;
	unsigned char macString[32]={0};
	char DMZEnable;
	struct in_addr DMZIpAddr, lanIP;
	int nBytesSent=0;

	mib_get_s(MIB_DMZ_ENABLE, (void *)&DMZEnable, sizeof(DMZEnable));
	mib_get_s(MIB_DMZ_IP, (void *)&DMZIpAddr, sizeof(DMZIpAddr));
	
	ret = get_lan_net_info(&pLanNetInfo, &count);
	if(ret<0)
		goto end;

	for(idx=0; idx<count; idx++)
	{
		lanIP.s_addr = pLanNetInfo[idx].ip;
		if(DMZEnable == 1 && DMZIpAddr.s_addr == lanIP.s_addr)
		{
			changeMacToString(pLanNetInfo[idx].mac, macString);
			fillcharZeroToMacString(macString);
			nBytesSent += boaWrite(wp, "<tr align=\"center\">\n"
				"<td><font size=2>%s</td>\n"
				"<td><font size=2>%s</td>\n"
				"<td><font size=2>%s</td>\n"
				"<td><font size=2>%s %s</td>\n"
				"</tr>\n", 
				(strlen(pLanNetInfo[idx].devName)==0)?(char *)macString:(pLanNetInfo[idx].devName), 
				macString, inet_ntoa(lanIP), multilang(LANG_DMZ), multilang(LANG_ENABLED));
		}
	}
end:

	if(pLanNetInfo)
		free(pLanNetInfo);

	return ret;
}
#endif
int initLedStatus(int eid, request * wp, int argc, char **argv)
{
	unsigned int pon_mode;
	int internet_on = 0;
	MIB_CE_ATM_VC_T vc_entry;
	int i, total, if_flags=0;
	char ifname[IFNAMSIZ+1] = {0};
	int ledstatus = 0;

	if (mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode)) != 0)
	{
		if (pon_mode == GPON_MODE)
		{
			unsigned int pon_mode;
			int onu;
			onu = getGponONUState();

			if (5 == onu)
			{
				ledstatus |= (1<<2);
			}
		}
		else if (pon_mode == EPON_MODE)
		{
			int entryNum=4;
			int onu = 0;
			
			entryNum = rtk_pon_getEponllidEntryNum();
			for (i=0; i<entryNum; i++) {
				onu = getEponONUState(i);

				if (onu == 5)
					break;
			}

			if (i < entryNum)
			{
				int ret;
				
				ret = epon_getAuthState(i);
				if (1 == ret)
					ledstatus |= (1<<2);
			}
		}
	}

	total = mib_chain_total(MIB_ATM_VC_TBL);
	for(i=0;i<total;i++)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vc_entry) == 0)
			continue;
		if(vc_entry.applicationtype & X_CT_SRV_INTERNET)
		{
			ifGetName(vc_entry.ifIndex, ifname, sizeof(ifname));
			if(getInFlags(ifname, &if_flags) == 1 && (if_flags & IFF_UP) && (if_flags & IFF_RUNNING))
			{
				switch(vc_entry.cmode)
				{
					case CHANNEL_MODE_BRIDGE:
						internet_on = 1;
						break;
					default:
#if defined(CONFIG_IPV6)
						if(vc_entry.IpProtocol & IPVER_IPV4)
#endif
						{
							struct in_addr inAddr;
							if(getInAddr(ifname, IP_ADDR, (void *)&inAddr) > 0)
								internet_on = 1;
						}
#if defined(CONFIG_IPV6)
						if(internet_on == 0 && (vc_entry.IpProtocol & IPVER_IPV6))
						{
							struct ipv6_ifaddr ipv6_addr;
							if(getifip6(ifname, IPV6_ADDR_UNICAST, &ipv6_addr, 1) > 0)
								internet_on = 1;
						}
#endif
						break;
				}
			}
		}
		if(internet_on) break;
	}

	if (internet_on)
		ledstatus |= 1;

	boaWrite(wp, "ledstatus=%d;\n", ledstatus);
}



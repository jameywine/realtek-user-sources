/*
 * This program is for NFLOG netlink event now.
 * If you want to receive ULOG event, you can
 * add in this file.
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <errno.h>
#include <netinet/in.h>
#include <linux/netdevice.h>
#include <linux/ip.h>
//#include "ipt_ULOG.h" /* ULOG need this header file. */
#include <libnetfilter_log/libnetfilter_log.h>
#include <netinet/tcp.h>
#define __NETPACKET_PACKET_H /* To avoid redefinition of 'struct sockaddr_ll'*/
#include <rtk/utility.h>
#include <rtk/mib.h>
#include <rtk/sockmark_define.h>

#ifdef CONFIG_LIB_LIBRTK_TIMERLIST
#include <librtk_timerlist/timerEventList.h>
#endif

#ifdef CONFIG_COMMON_RT_API
#include <rtk/rt/rt_epon.h>
#include <rtk/rt/rt_gpon.h>
#endif

#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
#include <rtk/fc_api.h>
#endif

#ifndef SOL_NETLINK /* kernel <uapi/linux/socket.h>*/
#define SOL_NETLINK 270
#endif

#define NFLOG_MSG_SIZE 2048

enum
{
	/* XXX_NFLOG_GROUP - you can use it from 0 - 31. */
	AVALANCH_DETECT_NFLOG_GROUP = 6,
	MAX_NFLOG_GROUP
} NF_LOG_GROUP_T;

#ifdef CONFIG_LIB_LIBRTK_TIMERLIST
enum
{
	/* TEVENT_XXX_RTK_TIMER_ID */
#ifdef CONFIG_USER_AVALANCH_DETECT
	TEVENT_AVALANCH_DETECT_RTK_TIMER_ID = 100
#endif
} RTK_TIMERLIST_ID_T;

#define TEVENT_AVALANCH_DETECT_DURATION_SEC (2*60) // 2 minutes
//#define TEVENT_AVALANCH_DETECT_DURATION_SEC (10) // 10 seconds

static int avalanch_set_fw_flag = 0;
#endif


#ifdef CONFIG_LIB_LIBRTK_TIMERLIST
void tevent_avalanch_callback(void *data)
{
	char tmp_cmd[256] = {0};
	char avalanch_detect_enable = 0;
	char tcp_small_ack_protect_enable = 0;
#if defined(CONFIG_LUNA_G3_SERIES)
	unsigned int pon_mode = 0;
#endif

#ifdef CONFIG_USER_AVALANCH_DETECT
	mib_get_s(PROVINCE_AVALANCH_DETECT_ENABLE, (void *)&avalanch_detect_enable, sizeof(avalanch_detect_enable));
	if (!avalanch_detect_enable)
		return;
	if (avalanch_set_fw_flag == 1)
	{
		avalanch_set_fw_flag = 0;
		/* Restore FC forward by PS */
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
		rtk_set_fc_skbmark_fwdByPs(1);
#ifdef CONFIG_RTK_CONTROL_PACKET_PROTECTION
		rtk_fc_qos_ingress_control_packet_protection_set();
		rtk_fc_qos_egress_control_packet_protection_set();
#endif
		mib_get_s(MIB_QOS_TCP_SMALL_ACK_PROTECT, (void*)&tcp_small_ack_protect_enable, sizeof(tcp_small_ack_protect_enable));
		if (tcp_small_ack_protect_enable)
			rtk_fc_tcp_smallack_protect_set(1);
#endif
		/* Continue some processes */
		rtk_switch_avalanche_process(0);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 > /proc/ctc_dpi/dpi_func");
		//printf("[%s:%d]tmp_cmd = %s\n", __func__, __LINE__, tmp_cmd);
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 60 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_close_wait");
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 120 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_fin_wait");
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 60 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_time_wait");
		system(tmp_cmd);
#if defined(CONFIG_LUNA_G3_SERIES)
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 0 >  /proc/fc/ctrl/bridge_5tuple_flow_accelerate_by_2tuple");
		system(tmp_cmd);
		rtk_avalanche_ebtables(0);

		if (mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode)) != 0)
		{
			if (pon_mode == EPON_MODE)
			{
				snprintf(tmp_cmd, sizeof(tmp_cmd), "devmem 0xf55080c8 32 0x00001004");
				system(tmp_cmd);
			}
		}
#endif
#ifdef CONFIG_RTL9607C_SERIES
		diag_avalanche_l2_del();
		diag_avalanche_vlan_del();
		//clear acl and classfy rule;
		rtk_avalanch_07c_del();
		rt_cls_avalanche_del();
#endif

		//clear_avalanch_detect_fw(); /* clear nflog firewall trigger */
		setup_avalanch_detect_fw();
	}
#endif

	return;
}
#endif

//for debug
static int print_pkt(struct nflog_data *ldata)
{
	struct nfulnl_msg_packet_hdr *ph = nflog_get_msg_packet_hdr(ldata);
	u_int32_t mark = nflog_get_nfmark(ldata);
	u_int32_t indev = nflog_get_indev(ldata);
	u_int32_t outdev = nflog_get_outdev(ldata);
	char *prefix = nflog_get_prefix(ldata);
	char *payload;
	int payload_len = nflog_get_payload(ldata, &payload);

	if (ph) {
		printf("hw_protocol=0x%04x hook=%u ",
				ntohs(ph->hw_protocol), ph->hook);
	}

	printf("mark=%u ", mark);

	if (indev > 0)
		printf("indev=%u ", indev);

	if (outdev > 0)
		printf("outdev=%u ", outdev);


	if (prefix) {
		printf("prefix=\"%s\" ", prefix);
	}
	if (payload_len >= 0)
		printf("payload_len=%d ", payload_len);

	fputc('\n', stdout);
	return 0;
}

/*
 * nf_callback() --
 * gh 		A netfilter log group handle (see nflog_bind_group())
 * nfmsg 	Pointer to a netfilter netlink message
 * nfd 		Data structure containing the netfilter netlink attributes received from kernel. 
 *      	This pointer is passed to many of the informational functions, such as nflog_get_nfmark(), 
 *      	nflog_get_payload(), etc. Should not be manipulated directly
 * data 	The value passed as data parameter of nflog_callback_register()
 */
static int nf_callback(struct nflog_g_handle *gh, struct nfgenmsg *nfmsg, struct nflog_data *nfa, void *data)
{
	char tmp_cmd[256] = {0};
	char avalanch_detect_enable = 0;
	unsigned int avalanche_time_duration = 0;
	char tcp_small_ack_protect_enable = 0;
#if defined(CONFIG_LUNA_G3_SERIES)
	unsigned int pon_mode = 0;
#endif

	printf("do nflog function!\n");
	//print_pkt(nfa); /* for debug */
#ifdef CONFIG_USER_AVALANCH_DETECT
	mib_get_s(PROVINCE_AVALANCH_DETECT_ENABLE, (void *)&avalanch_detect_enable, sizeof(avalanch_detect_enable));
	if (!avalanch_detect_enable)
		return -1;

	if (avalanch_set_fw_flag == 0) //avoid re-trigger it again.
	{
		avalanch_set_fw_flag = 1;
		/* Clean iptables trigger */
		clear_avalanch_detect_fw();

		/* Close FC forward by PS */
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
		rtk_set_fc_skbmark_fwdByPs(0);
#ifdef CONFIG_RTK_CONTROL_PACKET_PROTECTION
		rtk_fc_qos_ingress_control_packet_protection_flush();
		rtk_fc_qos_egress_control_packet_protection_flush();
#endif
		mib_get_s(MIB_QOS_TCP_SMALL_ACK_PROTECT, (void*)&tcp_small_ack_protect_enable, sizeof(tcp_small_ack_protect_enable));
		if (tcp_small_ack_protect_enable)
			rtk_fc_tcp_smallack_protect_set(2);
#endif
		//setup_avalanch_detect_fw();
		rtk_switch_avalanche_process(1);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 0 > /proc/ctc_dpi/dpi_func");
		//printf("[%s:%d]tmp_cmd = %s\n", __func__, __LINE__, tmp_cmd);
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 > /proc/fc/ctrl/ct_invalid_delete_flow_immediatly");
		//printf("[%s:%d]tmp_cmd = %s\n", __func__, __LINE__, tmp_cmd);
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_close_wait");
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_fin_wait");
		system(tmp_cmd);
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 >  /proc/sys/net/netfilter/nf_conntrack_tcp_timeout_time_wait");
		system(tmp_cmd);
#if defined(CONFIG_LUNA_G3_SERIES)
		snprintf(tmp_cmd, sizeof(tmp_cmd), "echo 1 >  /proc/fc/ctrl/bridge_5tuple_flow_accelerate_by_2tuple");
		system(tmp_cmd);

		rtk_avalanche_ebtables(1);

		if (mib_get_s(MIB_PON_MODE, (void *)&pon_mode, sizeof(pon_mode)) != 0)
		{
			if (pon_mode == EPON_MODE)
			{
				snprintf(tmp_cmd, sizeof(tmp_cmd), "devmem 0xf55080c8 32 0x10001004");
				system(tmp_cmd);
				snprintf(tmp_cmd, sizeof(tmp_cmd), "devmem 0xf55080cc 32 0x09c47fff");
				system(tmp_cmd);
			}
		}
#endif

#ifdef CONFIG_RTL9607C_SERIES
		diag_avalanche_vlan_set();
		rt_cls_avalanche_set();
		rtk_avalanch_07c_set();
		diag_avalanche_l2_set();
#endif

#ifdef CONFIG_LIB_LIBRTK_TIMERLIST
		if (!mib_get_s(PROVINCE_AVALANCH_DETECT_TIME_DURATION, (void *)&avalanche_time_duration, sizeof(avalanche_time_duration)))
			;
			//printf("%s: get AVALANCH_DETECT_TIME_DURATION failed !\n", __FUNCTION__);
		if (avalanche_time_duration == 0)
			avalanche_time_duration = TEVENT_AVALANCH_DETECT_DURATION_SEC;

		add_timer_event(TEVENT_AVALANCH_DETECT_RTK_TIMER_ID, avalanche_time_duration, 0, 1, tevent_avalanch_callback, NULL, 0);
#endif
	}
#endif

	return 1;
}

int recv_nflog(int nflog_sock, struct nflog_handle *handle)
{
	char nf_buf[NFLOG_MSG_SIZE] = {0};
	int recv_len = 0;

	recv_len = recv(nflog_sock, nf_buf, sizeof(nf_buf), 0);

	printf("%s: recv_len = %d\n", __FUNCTION__, recv_len);

	if (recv_len > 0)
		nflog_handle_packet(handle, nf_buf, recv_len); /* perform nflog callback. */

	return 1;
}

int main (void)
{
	fd_set rfds;
	int retval = 0;
	struct nflog_handle *nflog_h = NULL;
	struct nflog_g_handle *nflog_gh = NULL;
	int nflog_sock_fd = 0;
	int group = MAX_NFLOG_GROUP;

#ifdef CONFIG_USER_AVALANCH_DETECT
	group = AVALANCH_DETECT_NFLOG_GROUP;
#endif

	/* This opens the relevent netlink socket of the relevent type */
	if ((nflog_h = nflog_open()) == NULL)
	{
		printf("[%s:%d]Open nflog netlink socket fail!\n", __func__, __LINE__);
		return -1;
	}
	/* Tell the kernel that we want ipv4 tables not ipv6 */
	if (nflog_bind_pf(nflog_h, AF_INET) < 0)
	{
		printf("[%s:%d]bind netlink handle fail!\n", __func__, __LINE__);
		return -1;
	}
	/* Setup groups, this binds to the group specified */
	if ((nflog_gh = nflog_bind_group(nflog_h, group)) == NULL)
	{
		printf("[%s:%d]could not bind to group %d!\n", __func__, __LINE__, group);
		return -1;

	}
	if (nflog_set_mode(nflog_gh, NFULNL_COPY_PACKET, 0xffff) < 0)
	{
		printf("[%s:%d]could not set group mode!\n", __func__, __LINE__);
		return -1;

	}
#if 0 /* maybe we will use these in the future */
	/*
	 * nflog_set_nlbufsiz: The use of this function is strongly discouraged. The default buffer size (which is one memory page)
	 * provides the optimum results in terms of performance. Do not use this function in your applications.
	 */
	if (nflog_set_nlbufsiz(nflog_gh, NFLOG_MSG_SIZE) < 0) {
		return -1;
	}
	/* nflog_set_timeout - set the maximum time to push log buffer for this group */
	if (nflog_set_timeout(nflog_gh, 1500) < 0) {
		return -1;
	}
#endif

	/* Get the actual FD for the netlogger entry */
	nflog_sock_fd = nflog_fd(nflog_h);
	printf("[%s:%d] nflog_sock_fd = %d\n", __func__, __LINE__, nflog_sock_fd);

	/* Register the callback */
	nflog_callback_register(nflog_gh, &nf_callback, NULL);

#ifdef CONFIG_LIB_LIBRTK_TIMERLIST
	init_timer_event();
#endif

	while (1)
	{
		FD_ZERO(&rfds);
		FD_CLR(nflog_sock_fd, &rfds);
		FD_SET(nflog_sock_fd, &rfds);

		retval = select(nflog_sock_fd + 1, &rfds, NULL, NULL, NULL);
		if (retval == -1) {
			if (errno != EINTR)
				fprintf(stderr, "[%s %d] system_nflogd Error select(): %s\n", __func__, __LINE__, strerror(errno));
		}
		else if (retval) {
			if (FD_ISSET(nflog_sock_fd, &rfds))
			{
				recv_nflog(nflog_sock_fd, nflog_h);
			}
		}
	}

#if 0
	/* norally, applications SHOULD NOT issue this command,
	 *      * since it detaches other programs/sockets from AF_INET, too ! */
	printf("unbinding from AF_INET\n");
	nflog_unbind_pf(h, AF_INET);
#endif

	return 1;
}

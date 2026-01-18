#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include<pthread.h>
#include<signal.h>
#include<sys/prctl.h>
#include<unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <arpa/inet.h>


#if !defined(CONFIG_OPENWRT_SDK)
#include<rtk/mib.h>
#include<rtk/utility.h>
#include<rtk/options.h>
#if defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
#include <rtk/sockmark_define.h>
#endif
#else

#define ALIASNAME_NAS0 "gpon0"
/* QoS queue ID: mark[2:0] */
#define SOCK_MARK_QOS_SWQID_START             					0
#define SOCK_MARK_QOS_SWQID_END             					2
#define SOCK_MARK_QOS_SWQID_BIT_NUM								(SOCK_MARK_QOS_SWQID_END-SOCK_MARK_QOS_SWQID_START+1)
#define SOCK_MARK_QOS_SWQID_BIT_MASK							(((1<<SOCK_MARK_QOS_SWQID_BIT_NUM)-1) << SOCK_MARK_QOS_SWQID_START)
#define SOCK_MARK_MARK_TO_QOS_SWQID_ENABLE(MARK)     			((MARK & SOCK_MARK_QOS_SWQID_BIT_MASK) >> SOCK_MARK_QOS_SWQID_START)
#define SOCK_MARK_QOS_SWQID_TO_MARK(QOS_SWQID)  				(QOS_SWQID << SOCK_MARK_QOS_SWQID_START)

/* Stream ID bit [9:3] */
#define SOCK_MARK2_STREAMID_START 3
#define SOCK_MARK2_STREAMID_END 9
#define SOCK_MARK2_STREAMID_NUM (SOCK_MARK2_STREAMID_END-SOCK_MARK2_STREAMID_START+1)
#define SOCK_MARK2_STREAMID_MASK (((1<<SOCK_MARK2_STREAMID_NUM)-1) << SOCK_MARK2_STREAMID_START)
#define SOCK_MARK2_STREAMID_GET(MARK) ((MARK & SOCK_MARK2_STREAMID_MASK) >> SOCK_MARK2_STREAMID_START)
#define SOCK_MARK2_STREAMID_SET(MARK, V) ((MARK & ~SOCK_MARK2_STREAMID_MASK) | (V << SOCK_MARK2_STREAMID_START))

/* Stream ID enable bit [16:16] */
#define SOCK_MARK2_STREAMID_ENABLE_START 16
#define SOCK_MARK2_STREAMID_ENABLE_END 16
#define SOCK_MARK2_STREAMID_ENABLE_NUM (SOCK_MARK2_STREAMID_ENABLE_END-SOCK_MARK2_STREAMID_ENABLE_START+1)
#define SOCK_MARK2_STREAMID_ENABLE_MASK (((1<<SOCK_MARK2_STREAMID_ENABLE_NUM)-1) << SOCK_MARK2_STREAMID_ENABLE_START)
#define SOCK_MARK2_STREAMID_ENABLE_GET(MARK) ((MARK & SOCK_MARK2_STREAMID_ENABLE_MASK) >> SOCK_MARK2_STREAMID_ENABLE_START)
#define SOCK_MARK2_STREAMID_ENABLE_SET(MARK, V) ((MARK & ~SOCK_MARK2_STREAMID_ENABLE_MASK) | (V << SOCK_MARK2_STREAMID_ENABLE_START))

int va_cmd(const char *cmd, int num, int dowait, ...); 
#ifndef ELANVIF_NUM
#define ELANVIF_NUM 4
#endif

#if defined(CONFIG_RTL_SMUX_DEV)
// for OPENWRT define at here
enum 
{
	SMUX_RULE_PRIO_PPTP_LAN_UNI=1000,
	SMUX_RULE_PRIO_VEIP=900,
	SMUX_RULE_PRIO_PPTP=800,
	SMUX_RULE_PRIO_VLAN_GRP=700,
	SMUX_RULE_PRIO_PPTP_LAN_UNI_DEF=100,
};
#endif
#endif

#if defined(CONFIG_RTL_SMUX_DEV)
#if !defined(CONFIG_OPENWRT_SDK)
#define SMUXCTL "/bin/smuxctl"
#else
#define SMUXCTL "/usr/sbin/smuxctl"
#endif

#ifndef SMUX_MAX_TAGS
#define SMUX_MAX_TAGS 4
#endif
#endif

#include <rtk/rtk_tr142.h>

#include<feature_export_api.h>
#include<omci_dm_sd.h>
#ifdef CONFIG_USER_IGMPTR247
#include<omci_dm_mcast.h>
#endif
#if defined(CONFIG_COMMON_RT_API)
#include <rtk/rt/rt_port.h>
#include <rtk/rt/rt_l2.h>
#endif

#include <sys/sysinfo.h>
#include <time.h>

#ifdef CONFIG_RTK_IGMP_MLD_SNOOPING_MODULE
#include <rt_igmpHook_ext.h>
#endif
#ifdef CONFIG_USER_RTK_VOIP
#include <voip_flash.h>
#endif

static int log_enable = 0;
static int call_by_omci = 0;
#ifdef DBG_LOG
#undef DBG_LOG
#endif
#define DBG_LOG(FMT, args...) do { if (log_enable) fprintf(stderr, "%s[libtr142] " FMT, (call_by_omci)?"[OMCI]":"", ##args); } while (0)
#ifdef DBG_ERROR
#undef DBG_ERROR
#endif
#define DBG_ERROR(FMT, args...) do { fprintf(stderr, "[libtr142]%s " FMT, (call_by_omci)?"[OMCI]":"", ##args); } while (0)

#if !defined(CONFIG_LUNA_G3_SERIES)
static int force_ds_flow_id_filter = 1;
#else 
static int force_ds_flow_id_filter = 0;
#endif

#ifdef CONFIG_USER_IGMPTR247
rtk_tr142_ipv4_active_group_tp pIpv4_active_group = NULL;
int flowCnt = 0;
#endif

int rtk_tr142_set_l2rule_compare_dmac_vid_by_lut_set(void)
{
	unsigned int tr142_customer_flag = 0;

#if defined(CONFIG_RTL_SMUX_DEV)
	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));
	if (tr142_customer_flag & TR142_CUSTOMER_FLAG_L2RULE_COMPARE_DMAC_VID_BY_LUT)
		va_cmd("/bin/sh", 2, 1, "-c", "echo \"mapping_outermost_vlan_by_mac_from_lut 1\" > /proc/rtk_smuxdev/configure");
	else
		va_cmd("/bin/sh", 2, 1, "-c", "echo \"mapping_outermost_vlan_by_mac_from_lut 0\" > /proc/rtk_smuxdev/configure");
#endif

	return 0;
}

int rtk_tr142_init_lib(va_list argp)
{
	va_end(argp);
	rtk_tr142_set_l2rule_compare_dmac_vid_by_lut_set();

	return 0;
}

int rtk_tr142_debug_log_set(void)
{
	unsigned char uChar = 0;
#if !defined(CONFIG_OPENWRT_SDK)
	mib_get_s(MIB_TR142_LOG_CFG, (void *)&uChar, sizeof(uChar));
#endif
	log_enable = (uChar == 0) ? 0:1;

	printf("[%s] log_enable = %d\n",__FUNCTION__, log_enable);
	return log_enable;
}
int rtk_tr142_debug_log_init(va_list argp)
{
	va_end(argp);
	return rtk_tr142_debug_log_set();
}

int rtk_tr142_ioctl_api(unsigned int cmd, void *value)
{
	int fd = 0, ret = 0;

	fd = open("/dev/rtk_tr142", O_WRONLY);
	if (fd < 0)
	{
		DBG_LOG("ERROR: failed to open /dev/rtk_tr142\n");
		return -1;
	}

	if ((ret = ioctl(fd, cmd, value)) != 0)
	{
		DBG_LOG("ERROR: rtk_tr142_ioctl_api fail\n");
	}
	close(fd);

	return ret;
}

int rtk_tr142_set_smux_cmd(char *smux_cmd);
#if !defined(CONFIG_OPENWRT_SDK)
int init_wan_entry(MIB_CE_ATM_VC_Tp pEntry, int cmode);
#endif

#define QOS_TYPE_NUM 5

#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
unsigned int rtk_tr142_port_type_cfg_set(int port, omci_port_type_t portType, int bridgeIdmask);
unsigned int rtk_tr142_port_mac_learning_limit_cfg_set(int port, int learning_limit);

enum {
        TR142_RULE_DIRECTION_DS = 0,
        TR142_RULE_DIRECTION_US
};

int rtk_tr142_filter_rule_translate(omci_dm_filter_rule_t filter_rule, int *filter_tag_num, char *smux_cmd)
{
	char cmd[64] = {0};
	int tag_index = 0;
	unsigned char ignore_pri = 0;

	//if MIB_TR142_WAN_SMUX_IGNORE_VLANPRI = 1,  ignore filter vlan pri, some OLT will not set vlan pri on down stream pkts.
	mib_get_s(MIB_TR142_WAN_SMUX_IGNORE_VLANPRI, (void *)&ignore_pri, sizeof(ignore_pri));

	/* filter double-tagged WAN */
	if (((filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT) && (filter_rule.outerTagIf == 1)) &&
		((filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && (filter_rule.innerTagIf == 1)))
	{
		*filter_tag_num = 2;
		sprintf(cmd, " --tags %d", *filter_tag_num);
		DBG_LOG("filter double-tagged WAN: [%s]\n", cmd);
		strcat(smux_cmd, cmd);
	}
	/* filter single-tagged WAN */
	else if ((filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && (filter_rule.innerTagIf == 1))
	{
		*filter_tag_num = 1;
		sprintf(cmd, " --tags %d", *filter_tag_num);
		DBG_LOG("filter single-tagged WAN: [%s]\n", cmd);
		strcat(smux_cmd, cmd);
	}
	/* filter untagged WAN */
	else if (((filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT) && (filter_rule.outerTagIf == 0)) &&
		((filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && (filter_rule.innerTagIf == 0)))
	{
		*filter_tag_num = 0;
		sprintf(cmd, " --tags %d", *filter_tag_num);
		DBG_LOG("filter untagged WAN: [%s]\n", cmd);
		strcat(smux_cmd, cmd);
	}
	/* VLAN tagging filter data */
	else if (!(filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && !(filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT))
	{
		*filter_tag_num = 0;
		sprintf(cmd, " --tags *");
		DBG_LOG("filter outermost tagged WAN: [%s]\n", cmd);
		strcat(smux_cmd, cmd);

		/* don't care tags number, filter the outermost tag */
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT && filter_rule.innerTagVid != 0)
		{
			sprintf(cmd, " --filter-vid %u *", filter_rule.innerTagVid);
			DBG_LOG("outermost FILTER_INNER_VID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}

		if(0 == ignore_pri){
			if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
			{
				sprintf(cmd, " --filter-priority %u *", filter_rule.innerTagPri);
				DBG_LOG("outermost FILTER_INNER_PRI: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
		}
		
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
		{
			sprintf(cmd, " --filter-tpid 0x%04x *", filter_rule.innerTagTpid);
			DBG_LOG("outermost FILTER_INNER_TPID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT)
		{
			sprintf(cmd, " --filter-cfi %u *", filter_rule.innerTagDei);
			DBG_LOG("outermost FILTER_INNER_DEI: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
	}

	if (*filter_tag_num > 0)
	{
		tag_index++;
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
		{
			sprintf(cmd, " --filter-tpid 0x%04x %d", filter_rule.innerTagTpid, tag_index);
			DBG_LOG("FILTER_INNER_TPID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
		{
			sprintf(cmd, " --filter-vid %u %d", filter_rule.innerTagVid, tag_index);
			DBG_LOG("FILTER_INNER_VID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}

		if(0 == ignore_pri){
			if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
			{
				sprintf(cmd, " --filter-priority %u %d", filter_rule.innerTagPri, tag_index);
				DBG_LOG("FILTER_INNER_PRI: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
		}
		
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT)
		{
			sprintf(cmd, " --filter-cfi %u %d", filter_rule.innerTagDei, tag_index);
			DBG_LOG("FILTER_INNER_DEI: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
	}

	if (*filter_tag_num > 1)
	{
		tag_index++;
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TPID_BIT)
		{
			sprintf(cmd, " --filter-tpid 0x%04x %d", filter_rule.outerTagTpid, tag_index);
			DBG_LOG("FILTER_OUTER_TPID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_VID_BIT)
		{
			sprintf(cmd, " --filter-vid %u %d", filter_rule.outerTagVid, tag_index);
			DBG_LOG("FILTER_OUTER_VID: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}

		if(0 == ignore_pri){
			if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_PRI_BIT)
			{
				sprintf(cmd, " --filter-priority %u %d", filter_rule.outerTagPri, tag_index);
				DBG_LOG("FILTER_OUTER_PRI: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
		}
		
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_DEI_BIT)
		{
			sprintf(cmd, " --filter-cfi %u %d", filter_rule.outerTagDei, tag_index);
			DBG_LOG("FILTER_OUTER_DEI: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
		}
	}

	if (filter_rule.filterMask & OMCI_DM_FILTER_FLOWID_BIT)
	{
		unsigned long long stream_id_mark = 0, stream_id_mask = 0;
		stream_id_mask = SOCK_MARK2_STREAMID_MASK | SOCK_MARK2_STREAMID_ENABLE_MASK;
		stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, filter_rule.flowId);
		sprintf(cmd, " --filter-skb-mark2 0x%llx 0x%llx", stream_id_mask, stream_id_mark);
		DBG_LOG("FILTER_FLOWID: [%s]\n", cmd);
		strcat(smux_cmd, cmd);
	}

	if (filter_rule.filterMask & OMCI_DM_FILTER_ETHERTYPE)
	{
		sprintf(cmd, " --filter-ethertype 0x%04x", filter_rule.etherType);
		DBG_LOG("FILTER_ETHERTYPE: [%s]\n",cmd);
		strcat(smux_cmd, cmd);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_DSCP_BIT)
	{
		sprintf(cmd, " --filter-dscp-range %02x%02x%02x%02x%02x%02x%02x%02x",
			filter_rule.dscp[0],
			filter_rule.dscp[1],
			filter_rule.dscp[2],
			filter_rule.dscp[3],
			filter_rule.dscp[4],
			filter_rule.dscp[5],
			filter_rule.dscp[6],
			filter_rule.dscp[7]);
		DBG_LOG("FILTER_DSCP: %s\n", cmd);
		strcat(smux_cmd, cmd);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_EGRESS_PORT_BIT)
	{
		cmd[0] = '\0';
		DBG_LOG("FILTER_EGRESS_PORT: [%s]\n", cmd);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_EGRESS_IF_ID_BIT)
	{
		cmd[0] = '\0';
		DBG_LOG("FILTER_EGRESS_IF_ID: [%s]\n", cmd);
	}

	DBG_LOG("filter_tag_num = %d\n", *filter_tag_num);

	return 0;
}

int rtk_tr142_tpid_action_translate(omci_pon_wan_vlan_tpid_action_t tpid_action, int assignedTpid, int filter_tag_num, int tag_index, char *smux_cmd)
{
	char cmd[64] = {0};
	if (tag_index < 1)
	{
		DBG_LOG("Invalid tag_index = %d\n", tag_index);
		return (-1);
	}

	switch (tpid_action)
	{
		case OMCI_PON_WAN_VLAN_TPID_ASSIGN:
			sprintf(cmd, " --set-tpid 0x%04x %d", assignedTpid, tag_index);
			DBG_LOG("TPID_ASSIGN: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			break;
		case OMCI_PON_WAN_VLAN_TPID_COPY_FROM_1ST_TAG:
			if (filter_tag_num >= 1)
			{
				sprintf(cmd, " --copy-tpid %d %d", filter_tag_num, tag_index);
				DBG_LOG("TPID_COPY_FROM_1ST_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action TPID_COPY_FROM_1ST_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_TPID_COPY_FROM_2ND_TAG:
			if (filter_tag_num >= 2)
			{
				sprintf(cmd, " --copy-tpid %d %d", (filter_tag_num - 1), tag_index);
				DBG_LOG("TPID_COPY_FROM_2ND_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action TPID_COPY_FROM_2ND_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		default:
			break;
	}
	return 0;
}

int rtk_tr142_vid_action_translate(omci_pon_wan_vlan_vid_action_t vid_action, int assignedVid, int filter_tag_num, int tag_index, char *smux_cmd)
{
	char cmd[64] = {0};
	if (tag_index < 1)
	{
		DBG_LOG("Invalid tag_index = %d\n", tag_index);
		return (-1);
	}

	switch (vid_action)
	{
		case OMCI_PON_WAN_VLAN_VID_ASSIGN:
			sprintf(cmd, " --set-vid %d %d", assignedVid, tag_index);
			DBG_LOG("VID_ASSIGN: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			break;
		case OMCI_PON_WAN_VLAN_VID_COPY_FROM_1ST_TAG:
			if (filter_tag_num >= 1)
			{
				sprintf(cmd, " --copy-vid %d %d", filter_tag_num, tag_index);
				DBG_LOG("VID_COPY_FROM_1ST_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action VID_COPY_FROM_1ST_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_VID_COPY_FROM_2ND_TAG:
			if (filter_tag_num >= 2)
			{
				sprintf(cmd, " --copy-vid %d %d", (filter_tag_num - 1), tag_index);
				DBG_LOG("VID_COPY_FROM_2ND_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action VID_COPY_FROM_2ND_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_VID_TRANSPARENT:
			break;
		default:
			break;
	}
	return 0;
}

int rtk_tr142_pri_action_translate(omci_pon_wan_vlan_pri_action_t pri_action, int assignedPri, int filter_tag_num, int tag_index, char *smux_cmd)
{
	char cmd[64] = {0};
	if (tag_index < 1)
	{
		DBG_LOG("Invalid tag_index = %d\n", tag_index);
		return (-1);
	}

	switch (pri_action)
	{
		case OMCI_PON_WAN_VLAN_PRI_ASSIGN:
			sprintf(cmd, " --set-priority %d %d", assignedPri, tag_index);
			DBG_LOG("PRI_ASSIGN: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			break;
		case OMCI_PON_WAN_VLAN_PRI_COPY_FROM_1ST_TAG:
			if (filter_tag_num >= 1)
			{
				sprintf(cmd, " --copy-priority %d %d", filter_tag_num, tag_index);
				DBG_LOG("PRI_COPY_FROM_1ST_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action PRI_COPY_FROM_1ST_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_PRI_COPY_FROM_2ND_TAG:
			if (filter_tag_num >= 2)
			{
				sprintf(cmd, " --copy-priority %d %d", (filter_tag_num - 1), tag_index);
				DBG_LOG("PRI_COPY_FROM_2ND_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action PRI_COPY_FROM_2ND_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_PRI_COPY_FROM_DSCP_REMAP:
			sprintf(cmd, " --map-dscp-to-pbit %d", tag_index);
			DBG_LOG("PRI_COPY_FROM_DSCP_REMAP: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			break;
		case OMCI_PON_WAN_VLAN_PRI_TRANSPARENT:
			break;
		default:
			break;
	}
	return 0;
}

int rtk_tr142_dei_action_translate(omci_pon_wan_vlan_dei_action_t dei_action, int assignedDei, int filter_tag_num, int tag_index, char *smux_cmd)
{
	char cmd[64] = {0};
	if (tag_index < 1)
	{
		DBG_LOG("Invalid tag_index = %d\n", tag_index);
		return (-1);
	}

	switch (dei_action)
	{
		case OMCI_PON_WAN_VLAN_DEI_ASSIGN:
			sprintf(cmd, " --set-cfi %d %d", assignedDei, tag_index);
			DBG_LOG("DEI_ASSIGN: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			break;
		case OMCI_PON_WAN_VLAN_DEI_COPY_FROM_1ST_TAG:
			if (filter_tag_num >= 1)
			{
				sprintf(cmd, " --copy-cfi %d %d", filter_tag_num, tag_index);
				DBG_LOG("DEI_COPY_FROM_1ST_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action DEI_COPY_FROM_1ST_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		case OMCI_PON_WAN_VLAN_DEI_COPY_FROM_2ND_TAG:
			if (filter_tag_num >= 2)
			{
				sprintf(cmd, " --copy-cfi %d %d", (filter_tag_num - 1), tag_index);
				DBG_LOG("DEI_COPY_FROM_2ND_TAG: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action DEI_COPY_FROM_2ND_TAG, filter_tag_num = %d\n", filter_tag_num);
			}
			break;
		default:
			break;
	}
	return 0;
}

int rtk_tr142_vlan_action_translate(omci_pon_wan_vlan_action_t inner_vlan_action, omci_pon_wan_vlan_action_t outer_vlan_action, int filter_tag_num, char *smux_cmd)
{
	char cmd[64] = {0};
	int action_tag_num = filter_tag_num, tag_index = 0;

	if (((inner_vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT) && (outer_vlan_action.tagAction != OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT)) ||
		((inner_vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_REMOVE) && (outer_vlan_action.tagAction != OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT && outer_vlan_action.tagAction != OMCI_PON_WAN_VLAN_TAGIF_REMOVE)))
	{
			DBG_LOG("Invalid vlan action\n");
			return (-1);
	}

	switch (inner_vlan_action.tagAction)
	{
		case OMCI_PON_WAN_VLAN_TAGIF_TAGGING:
			action_tag_num++;
			tag_index = action_tag_num;
			sprintf(cmd, " --push-tag");
			DBG_LOG("inner TAGGING: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			rtk_tr142_tpid_action_translate(inner_vlan_action.tagTpidAction, inner_vlan_action.assignedTpid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_vid_action_translate(inner_vlan_action.tagVidAction, inner_vlan_action.assignedVid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_pri_action_translate(inner_vlan_action.tagPriAction, inner_vlan_action.assignedPri, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_dei_action_translate(inner_vlan_action.tagDeiAction, inner_vlan_action.assignedDei, filter_tag_num, tag_index, smux_cmd);
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_MODIFY:
			if ((outer_vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_MODIFY) || (outer_vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_REMOVE))
			{
				tag_index = (action_tag_num - 1);
			}
			else
			{
				tag_index = action_tag_num;
			}
			DBG_LOG("inner MODIFY: tag_index = %d\n", tag_index);

			rtk_tr142_tpid_action_translate(inner_vlan_action.tagTpidAction, inner_vlan_action.assignedTpid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_vid_action_translate(inner_vlan_action.tagVidAction, inner_vlan_action.assignedVid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_pri_action_translate(inner_vlan_action.tagPriAction, inner_vlan_action.assignedPri, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_dei_action_translate(inner_vlan_action.tagDeiAction, inner_vlan_action.assignedDei, filter_tag_num, tag_index, smux_cmd);
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_REMOVE:
			action_tag_num--;
			if (action_tag_num >= 0)
			{
				sprintf(cmd, " --pop-tag");
				DBG_LOG("inner REMOVE: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action_tag_num after pop tag\n");
			}
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT:
		default:
			DBG_LOG("inner TRANSPARENT\n");
			break;
	}

	switch (outer_vlan_action.tagAction)
	{
		case OMCI_PON_WAN_VLAN_TAGIF_TAGGING:
			action_tag_num++;
			tag_index = action_tag_num;
			sprintf(cmd, " --push-tag");
			DBG_LOG("outer TAGGING: [%s]\n", cmd);
			strcat(smux_cmd, cmd);
			rtk_tr142_tpid_action_translate(outer_vlan_action.tagTpidAction, outer_vlan_action.assignedTpid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_vid_action_translate(outer_vlan_action.tagVidAction, outer_vlan_action.assignedVid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_pri_action_translate(outer_vlan_action.tagPriAction, outer_vlan_action.assignedPri, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_dei_action_translate(outer_vlan_action.tagDeiAction, outer_vlan_action.assignedDei, filter_tag_num, tag_index, smux_cmd);
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_MODIFY:
			tag_index = action_tag_num;
			DBG_LOG("outer MODIFY: tag_index = %d\n", tag_index);

			rtk_tr142_tpid_action_translate(outer_vlan_action.tagTpidAction, outer_vlan_action.assignedTpid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_vid_action_translate(outer_vlan_action.tagVidAction, outer_vlan_action.assignedVid, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_pri_action_translate(outer_vlan_action.tagPriAction, outer_vlan_action.assignedPri, filter_tag_num, tag_index, smux_cmd);
			rtk_tr142_dei_action_translate(outer_vlan_action.tagDeiAction, outer_vlan_action.assignedDei, filter_tag_num, tag_index, smux_cmd);
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_REMOVE:
			action_tag_num--;
			if (action_tag_num >= 0)
			{
				sprintf(cmd, " --pop-tag");
				DBG_LOG("outer REMOVE: [%s]\n", cmd);
				strcat(smux_cmd, cmd);
			}
			else
			{
				DBG_LOG("Invalid action_tag_num after pop tag\n");
			}
			break;
		case OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT:
		default:
			DBG_LOG("outer TRANSPARENT\n");
			break;
	}

	DBG_LOG("action_tag_num = %d\n", action_tag_num);

	return 0;
}

int rtk_tr142_vlan_rule_translate(int direction, rtk_tr142_vlan_rule_t vlan_rule, char *smux_cmd)
{
	DBG_LOG("(%s) direction = %s\n", __FUNCTION__, (direction == TR142_RULE_DIRECTION_DS) ? "rx" : "tx");
	int filter_tag_num = 0;

	if (direction == TR142_RULE_DIRECTION_DS)
	{
		rtk_tr142_filter_rule_translate(vlan_rule.dsFilterRule, &filter_tag_num, smux_cmd);
		rtk_tr142_vlan_action_translate(vlan_rule.dsInnerTagAct, vlan_rule.dsOuterTagAct, filter_tag_num, smux_cmd);
	}
	else if (direction == TR142_RULE_DIRECTION_US)
	{
		rtk_tr142_filter_rule_translate(vlan_rule.usFilterRule, &filter_tag_num, smux_cmd);
		rtk_tr142_vlan_action_translate(vlan_rule.usInnerTagAct, vlan_rule.usOuterTagAct, filter_tag_num, smux_cmd);
	}

	return 0;
}

char *rtk_tr142_get_ifname_by_ifIndex(unsigned int ifIndex, char *ifname, unsigned int len)
{
#if !defined(CONFIG_OPENWRT_SDK)
	ifGetName(PHY_INTF(ifIndex), ifname, len);
#else
	#include <net/if.h>
	if_indextoname(ifIndex, ifname);
#endif
	return ifname;
}

#if !defined(CONFIG_OPENWRT_SDK)
#include <rtk/subr_net.h>
int rtk_tr142_get_l2_wanEntry_by_groupnum(int groupNum, MIB_CE_ATM_VC_Tp pEntry)
{
	int i, total;
	total = mib_chain_total(MIB_ATM_VC_TBL);

	for(i = 0 ; i < total ; i++)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, pEntry)== 0)
			continue;

		if(pEntry->omci_configured == 0)
			continue;
		
		if(!(pEntry->applicationtype & X_CT_SRV_PON_PPTP))
			continue;

		if(pEntry->itfGroupNum == groupNum)
		{
			return i;
		}
	}
	return -1;
}

int rtk_tr142_add_l2_PPTP_WAN(int groupNum, MIB_CE_ATM_VC_Tp pWanEntry, int omci_configured_mtu)
{
	MIB_CE_ATM_VC_Tp pEntry = pWanEntry;
	int ret = -1;
	unsigned long long rule_mark = 0, rule_mask = 0;
	unsigned long long rule_match_mark = 0, rule_match_mask = 0;
	char smux_cmd[2048] = {0}, ifname[IFNAMSIZ];
	
	if(init_wan_entry(pEntry,CHANNEL_MODE_BRIDGE) < 0)
		return -1;
	pEntry->applicationtype = X_CT_SRV_PON_PPTP;
	pEntry->enable = 1;
	pEntry->cmode = CHANNEL_MODE_BRIDGE;
	pEntry->brmode = BRIDGE_DISABLE;
	pEntry->itfGroupNum = groupNum;
	if(omci_configured_mtu > 0)
		pEntry->mtu = omci_configured_mtu;
	pEntry->omci_if_id = pEntry->ifIndex;

#ifdef _CWMP_MIB_
	resetWanInstNum(pEntry);
	updateWanInstNum(pEntry);
#endif

	if((ret = mib_chain_add(MIB_ATM_VC_TBL, pEntry)) > 0){
		DBG_LOG("Add new PPTP WAN \n");
#if 1 
// move to function rtk_tr142_set_l2_rule_to_smux, 
// because port type change is by omci_app
		 restartWAN(CONFIGONE, pEntry);
#endif
		rtk_tr142_get_ifname_by_ifIndex(pEntry->ifIndex, ifname, sizeof(ifname));
		
		rule_mask = SOCK_MARK2_STREAMID_ENABLE_MASK;
		rule_mark = SOCK_MARK2_STREAMID_ENABLE_SET(rule_mark, 1);
		sprintf(smux_cmd, SMUXCTL " --if %s --tx --filter-txif %s --tags * --set-skb-mark2 0x%llx 0x%llx --target ACCEPT --rule-priority %d --rule-alias tr142_pptp_def --rule-append", 
									ALIASNAME_NAS0, ifname, rule_mask, rule_mark, SMUX_RULE_PRIO_PPTP_LAN_UNI_DEF);
		rtk_tr142_set_smux_cmd(smux_cmd);

		rule_match_mask = SOCK_MARK2_BCMC_RULE_MATCH_MASK;
		rule_match_mark = SOCK_MARK2_BCMC_RULE_MATCH_SET(rule_match_mark, 1);
		sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc --filter-skb-mark2 0x%llx 0x%llx --set-rxif %s --rule-alias tr142-bcmc_pptp_%s --target ACCEPT --rule-priority %d --rule-append",
									ALIASNAME_NAS0, rule_match_mask, rule_match_mark, ifname, ifname, SMUX_RULE_PRIO_BCMC_PPTP);							
		rtk_tr142_set_smux_cmd(smux_cmd);
		
		return ret-1;
	}
	
	DBG_LOG("Fail to add PPTP WAN \n");
	return -1;
}

int rtk_tr142_del_l2_PPTP_WAN(int groupNum)
{
	int i;
	MIB_CE_ATM_VC_T wanEntry;
	char smux_cmd[2048] = {0}, ifname[IFNAMSIZ];

	if((i=rtk_tr142_get_l2_wanEntry_by_groupnum(groupNum, &wanEntry)) >= 0)
	{
		deleteConnection(CONFIGONE, &wanEntry);
		mib_chain_delete(MIB_ATM_VC_TBL, i);
		
		rtk_tr142_get_ifname_by_ifIndex(wanEntry.ifIndex, ifname, sizeof(ifname));

		sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc  --rule-remove-alias tr142-bcmc_pptp_%s+ ",
									ALIASNAME_NAS0, ifname);
									
		rtk_tr142_set_smux_cmd(smux_cmd);
	}
	
	return 0;
}

int rtk_tr142_add_l2_PPTP_bridge(MIB_L2BRIDGE_GROUP_Tp pBridgeEntry, int omci_bridgeId)
{
	int i, total, groupNum = 1, ret;
	MIB_L2BRIDGE_GROUP_Tp pEntry = pBridgeEntry;
	MIB_L2BRIDGE_GROUP_T entry = {0};
	int isolation_enable = 0;
	
	// Because rtk_tr142_add_l2_PPTP_bridge_isolation will save isolation_enable, we need to avoid this value to overwrite from memset.
	if (pEntry->isolation_enable)
		isolation_enable = pEntry->isolation_enable;

	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++)
	{
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)&entry))
			continue;

		if(groupNum <= entry.groupnum)
			groupNum = entry.groupnum+1;
	}
	
	memset(pEntry, 0 ,sizeof(MIB_L2BRIDGE_GROUP_T));
	pEntry->enable = 1;
	pEntry->groupnum = groupNum;
	pEntry->omci_bridgeId = omci_bridgeId;
	sprintf((char*)pEntry->name, "br_pptp_%d", pEntry->groupnum);
	pEntry->omci_configured = 1;
	pEntry->isolation_enable = isolation_enable;
	
	if((ret = mib_chain_add(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, pEntry)) > 0)
	{
		DBG_LOG("Add new L2 bridge for PPTP\n");
		setup_interface_grouping(pEntry, 1);
		return ret-1;
	}
	
	DBG_LOG("Fail to add L2 bridge \n");
	return -1;
}

int rtk_tr142_del_l2_PPTP_bridge(int groupNum)
{
	int i, total;
	MIB_L2BRIDGE_GROUP_T entry = {0};
	MIB_L2BRIDGE_GROUP_Tp pEntry = &entry;

	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++)
	{
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)pEntry))
			continue;

		if(groupNum == pEntry->groupnum)
		{
			setup_interface_grouping(pEntry, 0);
			reset_port_grouping_by_groupnum(groupNum);
			mib_chain_delete(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i);
			break;
		}
	}
	return 0;
}

int rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(int omci_bridgeId, MIB_L2BRIDGE_GROUP_Tp pBridgeEntry)
{
	int i, total;
	MIB_L2BRIDGE_GROUP_Tp pEntry = pBridgeEntry;
	
	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++)
	{
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)pEntry))
			continue;

		if(omci_bridgeId == pEntry->omci_bridgeId)
		{
			return i;
		}
	}
	return -1;
}

int rtk_tr142_get_l2_PPTP_bridge_by_groupNum(int groupNum, MIB_L2BRIDGE_GROUP_Tp pBridgeEntry)
{
	int i, total;
	MIB_L2BRIDGE_GROUP_Tp pEntry = pBridgeEntry;
	
	total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
	for (i = 0; i < total; i++)
	{
		if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)pEntry))
			continue;

		if(groupNum == pEntry->groupnum)
		{
			return i;
		}
	}
	return -1;
}

int rtk_tr142_get_l2_PPTP_bridge_port_cout(int bridgeId)
{
	int i, count=0;
	MIB_CE_SW_PORT_T portEntry;
	
	for(i=0;i<ELANVIF_NUM;i++)
	{
		if (!mib_chain_get(MIB_SW_PORT_TBL, i, &portEntry))
			continue;
		
		if(portEntry.omci_uni_bridgeIdmask&bridgeId)
			count++;
	}	
	return count;
}

#if 0
unsigned int rtk_tr142_get_l2_lanphymask_by_groupid(int groupNum)
{
	unsigned int phyMask = 0;
	int i, lanPhyId, bridgeKey;
	MIB_CE_SW_PORT_T portEntry;
	MIB_L2BRIDGE_GROUP_T bridgeEntry;
	
	bridgeKey = rtk_tr142_get_l2_PPTP_bridge_by_groupNum(groupNum, &bridgeEntry);
	if(bridgeKey < 0)
		return 0;
	
	for(i=0;i<ELANVIF_NUM;i++)
	{
		if (!mib_chain_get(MIB_SW_PORT_TBL, i, &portEntry))
			continue;
		
		if((bridgeEntry.omci_configured && portEntry.omci_configured) &&
			(bridgeEntry.omci_groupId == portEntry.omci_uni_groupId) &&
			(lanPhyId = rtk_port_get_lan_phyID(i) >= 0))
		{
			phyMask |= 1 << lanPhyId;
		}
		else if((!bridgeEntry.omci_configured && !portEntry.omci_configured) &&
				(bridgeEntry.groupnum == portEntry.itfGroup) &&
				(lanPhyId = rtk_port_get_lan_phyID(i) >= 0))
		{
			phyMask |= 1 << lanPhyId;
		}
	}
	return phyMask;
}
#endif

char *rtk_tr142_get_l2_wanIfname_by_lanport(unsigned int lanport, char *ifname, unsigned int len, int bridgeId)
{	
	int logPortId = -1, bridgeEntryIdx;;
	MIB_CE_ATM_VC_T wanEntry;
	MIB_CE_SW_PORT_T portEntry;
	MIB_L2BRIDGE_GROUP_T bridgeEntry = {0};

	logPortId = rtk_if_name_get_by_lan_phyID(lanport, NULL);
	if(logPortId >= 0)
	{
		if (!mib_chain_get(MIB_SW_PORT_TBL, logPortId, &portEntry))
			return NULL;
#if 0
		if(portEntry.portType != OMCI_PORT_TYPE_PPTP)
			return NULL;
#endif

		bridgeEntryIdx = rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(bridgeId, &bridgeEntry);
		if(bridgeEntryIdx >= 0 && rtk_tr142_get_l2_wanEntry_by_groupnum(bridgeEntry.groupnum, &wanEntry) >= 0)
 		{
			ifGetName(PHY_INTF(wanEntry.ifIndex), ifname, len);
			return ifname;
		}
	}
	return NULL;
}

int rtk_tr142_set_LAN_l2_rule(unsigned int lanport, int org_bridge_id_mask)
{
	char smux_cmd[2048] = {0}, smux_rule_alias[128] = {0}, pptp_lan[32] = {0};
	char brname[32] = {0};
	int logPortId = -1, groupNum, bridgeEntryIdx, i = 0;
	MIB_CE_SW_PORT_T portEntry = {0};
	MIB_CE_ATM_VC_T wanEntry = {0};
	MIB_L2BRIDGE_GROUP_T bridgeEntry = {0};
	
	logPortId = rtk_if_name_get_by_lan_phyID(lanport, NULL);
	if(logPortId >= 0)
	{
		if(mib_chain_get(MIB_SW_PORT_TBL, logPortId, &portEntry) && *(ELANRIF[logPortId]) != '\0')
		{
			if(portEntry.omci_uni_bridgeIdmask == -1){
				DBG_LOG("PPTP LAN port(%d) omci_uni_bridgeIdmask = %d, not create bridge and WAN\n", lanport, portEntry.omci_uni_bridgeIdmask);
				return 0;
			}
			else
			{
				for(i = 1; i<OMCI_DM_MAX_BRIDGE_NUM ; i++)
				{
					if((portEntry.omci_uni_bridgeIdmask)&(1<<i))
					{
						bridgeEntryIdx = rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(i, &bridgeEntry);
						if(bridgeEntryIdx < 0)
						{
							if((bridgeEntryIdx = rtk_tr142_add_l2_PPTP_bridge(&bridgeEntry, i)) < 0)
							{
								DBG_LOG("Cannot create L2 bridge for PPTP LAN port(%d)\n", lanport);
								return 0;
							}

							rtk_tr142_add_l2_PPTP_WAN(bridgeEntry.groupnum, &wanEntry, portEntry.omci_uni_mtu);
						}

						groupNum = bridgeEntry.groupnum;
						get_grouping_ifname_by_groupnum(groupNum, brname, sizeof(brname));

						sprintf(pptp_lan, "%s_pptp_%d", ELANRIF[logPortId], i);
						sprintf(smux_cmd, SMUXCTL " --if-create-name %s %s --set-if-rsmux", ELANRIF[logPortId], pptp_lan);
						rtk_tr142_set_smux_cmd(smux_cmd);

						sprintf(smux_rule_alias, "tr142-l2_pptp_def_rules");

						// for LAN to LAN packet to revert VLAN
						sprintf(smux_cmd, SMUXCTL " --if %s --tx --filter-txif %s --tags * --filter-skb-mark2 0x%llx 0x%llx --revert-vlan --target ACCEPT --rule-priority %d --rule-alias %s --rule-append", 
													ELANRIF[logPortId], pptp_lan, (unsigned long long)SOCK_MARK2_STREAMID_ENABLE_MASK, (unsigned long long)0, SMUX_RULE_PRIO_PPTP_LAN_UNI_DEF+1, smux_rule_alias);
						rtk_tr142_set_smux_cmd(smux_cmd);

						// for PPTP LAN default rule 
						sprintf(smux_cmd, SMUXCTL " --if %s --tx --filter-txif %s --tags * --target DROP --rule-priority %d --rule-alias %s --rule-append", 
													ELANRIF[logPortId], pptp_lan, SMUX_RULE_PRIO_PPTP_LAN_UNI_DEF, smux_rule_alias);
						rtk_tr142_set_smux_cmd(smux_cmd);

						config_port_to_grouping(pptp_lan, (const char *)brname);
					}
				}

				portEntry.omci_configured = 1;
				mib_chain_update(MIB_SW_PORT_TBL, &portEntry, logPortId);
				
				config_port_pptp_def_rule(logPortId);
			}
			
			//config_vlan_group(CONFIGALL, NULL, 0, lanport);
		}
		else
		{
			DBG_LOG("%s %d: Error ifname for ingress port(%u)\n", __FUNCTION__,__LINE__, lanport);
			return -1;
		}
		
		//config_vlan_group(CONFIGALL, NULL, 1, lanport);
	}
	else
	{
		DBG_LOG("%s %d: Cannot get L2 LAN logical port ID by ingress port(%u) fail\n", __FUNCTION__,__LINE__, lanport);
		return -1;
	}
	return 0;
}
int rtk_tr142_reset_LAN_l2_rule(unsigned int lanport, int org_bridge_id_mask)
{
	char smux_cmd[2048] = {0}, smux_rule_alias[128] = {0}, pptp_lan[32] = {0};
	int logPortId = -1, bridgeEntryIdx = 0, omci_bridgeId_mask, i = 0;;
	MIB_CE_SW_PORT_T portEntry = {0};
	MIB_L2BRIDGE_GROUP_T bridgeEntry = {0};
	
	logPortId = rtk_if_name_get_by_lan_phyID(lanport, NULL);
	if(logPortId >= 0)
	{
		if(mib_chain_get(MIB_SW_PORT_TBL, logPortId, &portEntry) && *(ELANRIF[logPortId]) != '\0' && portEntry.omci_configured)
		{
			omci_bridgeId_mask = portEntry.omci_uni_bridgeIdmask;
			if(omci_bridgeId_mask != org_bridge_id_mask)
				omci_bridgeId_mask = org_bridge_id_mask;
			sprintf(smux_rule_alias, "tr142-l2_+");
			sprintf(smux_cmd, SMUXCTL " --if %s --rx --tags * --rule-remove-alias %s", ELANRIF[logPortId], smux_rule_alias);
			rtk_tr142_set_smux_cmd(smux_cmd);

			portEntry.omci_configured = 0;
			portEntry.omci_uni_bridgeIdmask = 0;
			mib_chain_update(MIB_SW_PORT_TBL, &portEntry, logPortId);
			for(i = 1; i<OMCI_DM_MAX_BRIDGE_NUM ; i++)
			{
				if((portEntry.omci_uni_bridgeIdmask)&(1<<i))
				{
					sprintf(pptp_lan, "%s_pptp_%d", ELANRIF[logPortId], i);
					config_port_to_grouping(pptp_lan, NULL);
					sprintf(smux_cmd, "ifconfig %s down", pptp_lan);
					rtk_tr142_set_smux_cmd(smux_cmd);
					sprintf(smux_cmd, SMUXCTL " --if-delete %s", pptp_lan);
		 			rtk_tr142_set_smux_cmd(smux_cmd);

					bridgeEntryIdx = rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(i, &bridgeEntry);
					if(bridgeEntryIdx >= 0)
					{
						if(rtk_tr142_get_l2_PPTP_bridge_port_cout(i) <= 0)
						{
							rtk_tr142_del_l2_PPTP_WAN(bridgeEntry.groupnum);
							rtk_tr142_del_l2_PPTP_bridge(bridgeEntry.groupnum);
						}
					}
				}
			}

			reset_port_pptp_def_rule(logPortId);
		}
		else
		{
			DBG_LOG("%s %d: Error ifname for ingress port(%u)\n", __FUNCTION__,__LINE__, lanport);
			return -1;
		}
	}
	else
	{
		DBG_LOG("%s %d: Cannot get L2 LAN logical port ID by ingress port(%u) fail\n", __FUNCTION__,__LINE__, lanport);
		return -1;
	}
	return 0;
}
#else
char *rtk_tr142_get_l2_wan_by_lanport(unsigned int lanport, char *ifname, unsigned int len)
{
	return NULL;
}
int rtk_tr142_set_LAN_l2_rule(unsigned int lanport, int org_bridge_id_mask)
{
	return 0;
}
int rtk_tr142_reset_LAN_l2_rule(unsigned int lanport, int org_bridge_id_mask)
{
	return 0;
}

#endif

int rtk_tr142_port_link_down(unsigned int lanport)
{
	rt_port_linkStatus_t linkStatus;
	unsigned int data;
	
	if(rt_port_link_get(lanport, &linkStatus))
		return -1;
	
	if(linkStatus == RT_PORT_LINKUP)
	{
		if(rt_port_phyReg_get(lanport, 0, 0, &data) == 0)
		{
			data |= (1<<11); // power down
			//diag rt_port set phy-reg port 2 page 0 register 0 data 0x1940
			//printf("%s %d: port=%d DOWN\n", __func__, __LINE__, lanport);
			rt_port_phyReg_set(lanport, 0, 0, data);
		}
		else
			return -1;
	}
	
	return 0;
}

int rtk_tr142_port_link_up(unsigned int lanport)
{
	rt_port_linkStatus_t linkStatus;
	unsigned int data;
	
	if(rt_port_link_get(lanport, &linkStatus))
		return -1;
	
	if(linkStatus == RT_PORT_LINKDOWN)
	{
		if(rt_port_phyReg_get(lanport, 0, 0, &data) == 0)
		{
			data &= ~(1<<11); // normal operarion
			//diag rt_port set phy-reg port 2 page 0 register 0 data 0x1140
			//printf("%s %d: port=%d UP\n", __func__, __LINE__, lanport);
			rt_port_phyReg_set(lanport, 0, 0, data);
		}
		else
			return -1;
	}
	
	return 0;
}

int rtk_tr142_set_smux_cmd(char *smux_cmd)
{
	int i = 0, j = 0, tag_level = 2;
	char smux_cmd_tmp[2048] = {0};

	if (strstr(smux_cmd, "--tags *"))
	{
		// for filter rule not with TAGIF bit, need to set all tags level rule
		if(strstr(smux_cmd, "--filter-vid") || strstr(smux_cmd, "--filter-tpid") || strstr(smux_cmd, "--filter-priority"))
			i = 1; 
		else i = 0;
		// apply to all tagged rule
		for (; i <= tag_level ; i++)
		{
			memset(smux_cmd_tmp, 0, sizeof(smux_cmd_tmp));
			strcpy(smux_cmd_tmp, smux_cmd);
			for (j = 0; j < strlen(smux_cmd_tmp); j++)
			{
				if (smux_cmd_tmp[j] == '*')
				{
					smux_cmd_tmp[j] = ('0' + i);
				}
			}
			DBG_LOG("===> [%s]\n", smux_cmd_tmp);
			va_cmd("/bin/sh", 2, 1, "-c", smux_cmd_tmp);
		}
	}
	else
	{
		DBG_LOG("===> [%s]\n", smux_cmd);
		va_cmd("/bin/sh", 2, 1, "-c", smux_cmd);
	}

	return 0;
}

int rtk_tr142_set_flow_id_rule_to_smux(va_list argp)
{
	rtk_tr142_nlmsg_flow_id_ctrl_t *p_flow_id_rule = va_arg(argp, rtk_tr142_nlmsg_flow_id_ctrl_t *);
	va_end(argp);
	DBG_LOG("(%s) ifIndex = %u, action = %u, valid_flow_num = %u\n", __FUNCTION__, p_flow_id_rule->ifIndex, p_flow_id_rule->action, p_flow_id_rule->valid_flow_num);
	DBG_LOG("(%s) ifIndex = %u, pri = %d, vid = %d, mvid = %d, type = %d\n", __FUNCTION__, 
				p_flow_id_rule->ifInfo.ifIndex, p_flow_id_rule->ifInfo.pri, p_flow_id_rule->ifInfo.vid,
				p_flow_id_rule->ifInfo.mvid, p_flow_id_rule->ifInfo.type);

	int i = 0, is_default_flowID = 0, rule_priority = 0;
	unsigned int smux_filter_skb_mark = 0, smux_filter_skb_mask = 0;
	unsigned long long smux_filter_skb_mark2 = 0, smux_filter_skb_mask2 = 0;
	unsigned int queue_id_mark = 0;
	unsigned long long stream_id_mark = 0, stream_id_mask = 0;
	char smux_cmd[2048] = {0}, ifname[16] = {0}, smux_vlan_cmd_us[512] = {0}, smux_vlan_cmd_ds[512] = {0};
	char smux_rule_type[64] = {0}, smux_tx_rule_alias[64] = {0};

	rtk_tr142_get_ifname_by_ifIndex(p_flow_id_rule->ifIndex, ifname, sizeof(ifname));

	stream_id_mask = SOCK_MARK2_STREAMID_MASK | SOCK_MARK2_STREAMID_ENABLE_MASK;

#if !defined(CONFIG_OPENWRT_SDK)
	sprintf(smux_vlan_cmd_us, " --tx --filter-txif %s", ifname);
#else
	sprintf(smux_vlan_cmd_us, " --tx");
#endif

	if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
	{
		rtk_tr142_vlan_rule_translate(TR142_RULE_DIRECTION_US, p_flow_id_rule->vlan_rule, smux_vlan_cmd_us);
	}
	if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_DS || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
	{
		sprintf(smux_vlan_cmd_ds, " --rx --set-rxif %s", ifname);
		rtk_tr142_vlan_rule_translate(TR142_RULE_DIRECTION_DS, p_flow_id_rule->vlan_rule, smux_vlan_cmd_ds);
	}

	/* Upstream Rules */
	for (i = 0; i < p_flow_id_rule->valid_flow_num; i++)
	{
		//DBG_LOG("flowId[%d] = %d\n", i, p_flow_id_rule->flowId[i]);
		//DBG_LOG("queueId[%d] = %d\n", i, p_flow_id_rule->queueId[i]);

		is_default_flowID = 0;
		stream_id_mark = 0;
		queue_id_mark = 0;
		if (p_flow_id_rule->action == 1)
		{
			stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_flow_id_rule->flowId[i]);
			if (p_flow_id_rule->queueId[i] >= 0)
			{
				/* WEB queue ID: 0(High) ~ N(Low) ==> QoS queue ID Mark: N(High) ~ 0(Low) */
				queue_id_mark = SOCK_MARK_QOS_SWQID_TO_MARK((p_flow_id_rule->valid_flow_num - p_flow_id_rule->queueId[i] - 1));
			}
		}
		else
		{
			stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 0);
		}

		if (i == 0)
		{
			is_default_flowID = 1;
		}

		sprintf(smux_tx_rule_alias, " tr142_%u_flow_%d_%s", p_flow_id_rule->connectionId, p_flow_id_rule->flowId[i], ifname);

		rule_priority = SMUX_RULE_PRIO_VEIP;
		if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
			rule_priority += p_flow_id_rule->vlan_rule.usFilterRulePriority;


		if (is_default_flowID == 1)
		{
			DBG_LOG("ifIndex %u: default flow ID %d\n", p_flow_id_rule->ifIndex, p_flow_id_rule->flowId[i]);
			smux_filter_skb_mask = 0;
			smux_filter_skb_mark = 0;
			smux_filter_skb_mask2 = SOCK_MARK2_STREAMID_ENABLE_MASK;
			smux_filter_skb_mark2 = 0;
			sprintf(smux_rule_type, " --rule-priority %d --rule-append", rule_priority);
		}
		else
		{
			smux_filter_skb_mask = SOCK_MARK_QOS_SWQID_BIT_MASK;
			smux_filter_skb_mark = queue_id_mark;
			smux_filter_skb_mask2 = SOCK_MARK2_STREAMID_ENABLE_MASK;
			smux_filter_skb_mark2 = 0;
			sprintf(smux_rule_type, " --rule-priority %d --rule-insert", rule_priority);
		}
			
#if defined(CONFIG_RTL_SMUX_DEV)
		if (p_flow_id_rule->action)
		{
			if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
			{
				sprintf(smux_cmd, SMUXCTL " --if %s %s --filter-skb-mark 0x%x 0x%x --filter-skb-mark2 0x%llx 0x%llx --set-skb-mark2 0x%llx 0x%llx --rule-alias %s %s", ALIASNAME_NAS0, smux_vlan_cmd_us, smux_filter_skb_mask, smux_filter_skb_mark, smux_filter_skb_mask2, smux_filter_skb_mark2, stream_id_mask, stream_id_mark, smux_tx_rule_alias, smux_rule_type);
				rtk_tr142_set_smux_cmd(smux_cmd);
			}
		}
		else
		{
			if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
			{
				sprintf(smux_cmd, SMUXCTL " --if %s %s --rule-remove-alias %s", ALIASNAME_NAS0, smux_vlan_cmd_us, smux_tx_rule_alias);
				rtk_tr142_set_smux_cmd(smux_cmd);
			}
		}
#else
		if (is_default_flowID == 1)
		{
			sprintf(smux_cmd, "/bin/ethctl setsmux %s %s mark 0x%x/0x%x", ALIASNAME_NAS0, ifname, stream_id_mark, stream_id_mask);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
#endif
	}

	/* Downstream Rules */
	if (p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_DS || p_flow_id_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
	{
#if defined(CONFIG_RTL_SMUX_DEV)
		if (p_flow_id_rule->action)
		{
			if (p_flow_id_rule->ifInfo.type != OMCI_MODE_BRIDGE)
			{
				sprintf(smux_vlan_cmd_ds+strlen(smux_vlan_cmd_ds), " --filter-unicast-mac 1");
				rule_priority = SMUX_RULE_PRIO_VEIP + p_flow_id_rule->vlan_rule.dsFilterRulePriority;
			}
			else
			{
				rule_priority = SMUX_RULE_PRIO_BCMC;
				if (p_flow_id_rule->ifInfo.vid == -2) rule_priority--;
			}
			sprintf(smux_rule_type, " --rule-priority %d --rule-append", rule_priority);

			if (force_ds_flow_id_filter == 1 && (!strstr(smux_vlan_cmd_ds, "--filter-skb-mark2")))
			{
				stream_id_mark = 0;
				stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_flow_id_rule->flowId[0]);
				sprintf(smux_cmd, SMUXCTL " --if %s %s --filter-skb-mark2 0x%llx 0x%llx --target ACCEPT --rule-alias tr142_%u_%s %s", ALIASNAME_NAS0, smux_vlan_cmd_ds, stream_id_mask, stream_id_mark, p_flow_id_rule->connectionId, ifname, smux_rule_type);
			}
			else
			{
				sprintf(smux_cmd, SMUXCTL " --if %s %s --target ACCEPT --rule-alias tr142_%u_%s %s", ALIASNAME_NAS0, smux_vlan_cmd_ds, p_flow_id_rule->connectionId, ifname, smux_rule_type);
			}
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
		else
		{
			sprintf(smux_cmd, SMUXCTL " --if %s %s --rule-remove-alias tr142_%u_%s", ALIASNAME_NAS0, smux_vlan_cmd_ds, p_flow_id_rule->connectionId, ifname);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
#endif
	}
	
	// if match special rule, remove us/ds packet vlan (untag case)
	if(p_flow_id_rule->ifInfo.specific_rule)
	{
		int j;
		char *s;
		for(i = 0; i <= SMUX_MAX_TAGS; i++)
		{
			sprintf(smux_tx_rule_alias, "tr142_specific_%u",  p_flow_id_rule->connectionId);
			if (p_flow_id_rule->action)
			{
				s = smux_cmd;
				s+= sprintf(s, SMUXCTL " --if %s --rx --tags %d", ifname, i);
				if (force_ds_flow_id_filter == 1)
				{
					stream_id_mark = 0;
					if (p_flow_id_rule->vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_FLOWID_BIT)
						stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_flow_id_rule->vlan_rule.dsFilterRule.flowId);
					else
						stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_flow_id_rule->flowId[0]);
					s+= sprintf(s, " --filter-skb-mark2 0x%llx 0x%llx", stream_id_mask, stream_id_mark);
				}
				for(j=0;j<i;j++)
					s+= sprintf(s, " --pop-tag");
				s+= sprintf(s, " --rule-priority 10 --rule-alias %s_ds --target ACCEPT --rule-append", smux_tx_rule_alias);
				rtk_tr142_set_smux_cmd(smux_cmd);
				
				s = smux_cmd;
				s+= sprintf(s, SMUXCTL " --if %s --tx --tags %d", ifname, i);
				for(j=0;j<i;j++)
					s+= sprintf(s, " --pop-tag");
				s+= sprintf(s, " --rule-priority 10 --rule-alias %s_us --target ACCEPT --rule-append", smux_tx_rule_alias);
				rtk_tr142_set_smux_cmd(smux_cmd);
			}
			else
			{
				sprintf(smux_cmd, SMUXCTL " --if %s --rx --tags %d --rule-remove-alias %s_ds", ifname, i, smux_tx_rule_alias);
				rtk_tr142_set_smux_cmd(smux_cmd);
				sprintf(smux_cmd, SMUXCTL " --if %s --tx --tags %d --rule-remove-alias %s_us", ifname, i, smux_tx_rule_alias);
				rtk_tr142_set_smux_cmd(smux_cmd);
			}
			
		}
	}

	return 0;
}

static int mcast_rule_init = 0;
int rtk_tr142_init_mcast_rule_to_smux(int action)
{
	char smux_cmd[2048] = {0};
	unsigned long long rule_match_mark = 0, rule_match_mask = 0;
	
	if(action){
		#if 0 //use RXMC default policy instead of the rule to drop if the SKB not match any rules
		sprintf(smux_cmd, SMUXCTL " --if %s --rxmc --tags * --rule-alias tr142-bcmc_def_filter_drop --rule-priority %d --target DROP --rule-append",
									ALIASNAME_NAS0, SMUX_RULE_PRIO_BCMC_FILTER_DROP);
		rtk_tr142_set_smux_cmd(smux_cmd);
		#endif
		rule_match_mask = SOCK_MARK2_BCMC_RULE_MATCH_MASK;
		rule_match_mark = SOCK_MARK2_BCMC_RULE_MATCH_SET(rule_match_mark, 0);
		sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc --set-skb-mark2 0x%llx 0x%llx --rule-alias tr142-bcmc_def_filter_reset --rule-priority %d --rule-append",
									ALIASNAME_NAS0, rule_match_mask, rule_match_mark, SMUX_RULE_PRIO_BCMC_PPTP-1);
		rtk_tr142_set_smux_cmd(smux_cmd);
	}
	else {
		#if 0 //use RXMC default policy instead of the rule to drop if the SKB not match any rules
		sprintf(smux_cmd, SMUXCTL " --if %s --rxmc --tags * --rule-remove-alias tr142-bcmc_def_filter_drop+ ", ALIASNAME_NAS0);
		rtk_tr142_set_smux_cmd(smux_cmd);
		#endif
		sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc --rule-remove-alias tr142-bcmc_def_filter_reset+ ", ALIASNAME_NAS0);
		rtk_tr142_set_smux_cmd(smux_cmd);
	}
	
	return 0;
}

int rtk_tr142_set_mcast_rule_to_smux(va_list argp)
{
	rtk_tr142_nlmsg_mcast_ctrl_t *p_mcast_rule = va_arg(argp, rtk_tr142_nlmsg_mcast_ctrl_t *);
	va_end(argp);
	
	char smux_cmd[2048] = {0}, smux_vlan_cmd_ds_filter[512] = {0}, smux_vlan_cmd_ds_action[512] = {0}, *pstr_action = NULL, *pstr_filter = NULL;
	char smux_vlan_cmd_ds_veipif_action[512] = {0}, smux_vlan_cmd_ds_veipif_filter_match_gem[128] = {0};
	char alias_name[128] = {0}, ifname[IFNAMSIZ];
	int filter_tag_num = 0, i = 0;
	//int vcTotal = 0, i, match = 0;
	unsigned long long stream_id_mark = 0, stream_id_mask = 0;
	unsigned int queue_id_mark = 0, queue_id_mask = 0;
	unsigned long long rule_match_mark = 0, rule_match_mask = 0;
	unsigned long long rule_match_veipif_mark = 0, rule_match_veipif_mask = 0;
	unsigned int egressMask = 0;
	//unsigned int wanEgressMask = 0;
	unsigned int ponPhyMask = 0;
	int logPortId = -1, phyPortId = -1;
	unsigned int tr142_customer_flag = 0;
	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));

	//first init default mcast filter rule
	if(mcast_rule_init == 0){ 
		mcast_rule_init = 1;
		rtk_tr142_init_mcast_rule_to_smux(0);
		rtk_tr142_init_mcast_rule_to_smux(1);
	}

	DBG_LOG("(%s) connectionID = %u, flowID = %u, ifIndex = 0x%x, action = %u\n", __FUNCTION__, p_mcast_rule->connectionId, p_mcast_rule->flowId, p_mcast_rule->ifIndex, p_mcast_rule->action);

	rule_match_mask = SOCK_MARK2_BCMC_RULE_MATCH_MASK;
	rule_match_mark = SOCK_MARK2_BCMC_RULE_MATCH_SET(rule_match_mark, 1);

	if(p_mcast_rule->ifIndex != 0)
	{
		rtk_tr142_get_ifname_by_ifIndex(p_mcast_rule->ifIndex, ifname, sizeof(ifname));
		sprintf(alias_name, "tr142-bcmc_veip_%s", ifname);
		sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc  --rule-remove-alias %s+ ",
									ALIASNAME_NAS0, alias_name);
		rtk_tr142_set_smux_cmd(smux_cmd);
		
		if(p_mcast_rule->action)
		{
			sprintf(smux_vlan_cmd_ds_action, " --set-rxif %s --rule-alias %s --rule-priority %d --target ACCEPT --rule-append", ifname, alias_name, 
												SMUX_RULE_PRIO_BCMC_VEIP);
		}
		else
		{
			sprintf(smux_vlan_cmd_ds_action, " --set-rxif %s --rule-alias %s --rule-remove-alias %s+", ifname, alias_name, alias_name);
		}
		
		if (p_mcast_rule->ifInfo.vid == -2 || (tr142_customer_flag & TR142_CUSTOMER_FLAG_IGNORE_BCMC_RX_WAN_VID_FILTER))
		{
			sprintf(smux_cmd, SMUXCTL " --if %s --tags * --rxmc --filter-skb-mark2 0x%llx 0x%llx %s",
						ALIASNAME_NAS0, rule_match_mask, rule_match_mark, smux_vlan_cmd_ds_action);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
		else if (p_mcast_rule->ifInfo.vid < 0)
		{
			sprintf(smux_cmd, SMUXCTL " --if %s --tags 0 --rxmc --filter-skb-mark2 0x%llx 0x%llx %s",
						ALIASNAME_NAS0, rule_match_mask, rule_match_mark, smux_vlan_cmd_ds_action);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
		else
		{
			rule_match_veipif_mark = SOCK_MARK2_BCMC_RULE_VEIPIF_MATCH_SET(0, 1);
			rule_match_veipif_mask = SOCK_MARK2_BCMC_RULE_VEIPIF_MATCH_MASK;
			
			sprintf(smux_vlan_cmd_ds_veipif_filter_match_gem, " --filter-skb-mark2 0x%llx 0x%llx ", rule_match_mask, rule_match_mark);
			
			sprintf(smux_vlan_cmd_ds_veipif_action, " --set-skb-mark2 0x%llx 0x%llx --rule-alias %s --rule-priority %d --rule-append", 
								rule_match_veipif_mask, rule_match_veipif_mark, alias_name, SMUX_RULE_PRIO_BCMC_VEIP);

			for(i = 1; i <= SMUX_MAX_TAGS; i++)
			{
				if(p_mcast_rule->ifInfo.mvid > 0)
				{
					//for mvlan don't care OLT vlan filter rule 
					sprintf(smux_cmd, SMUXCTL " --if %s --tags %d --rxmc --filter-org-vid %d 0 %s",
										ALIASNAME_NAS0, i, p_mcast_rule->ifInfo.mvid, smux_vlan_cmd_ds_veipif_action);
					rtk_tr142_set_smux_cmd(smux_cmd);
					
					sprintf(smux_cmd, SMUXCTL " --if %s --tags %d --rxmc --filter-vid %d 0 %s %s",
									ALIASNAME_NAS0, i, p_mcast_rule->ifInfo.vid, smux_vlan_cmd_ds_veipif_filter_match_gem, smux_vlan_cmd_ds_veipif_action);
					rtk_tr142_set_smux_cmd(smux_cmd);
					
					sprintf(smux_cmd, SMUXCTL " --if %s --tags %d --rxmc --filter-skb-mark2 0x%llx 0x%llx --set-skb-mark2 0x%llx 0x%llx %s",
										ALIASNAME_NAS0, i, rule_match_veipif_mask, rule_match_veipif_mark, 
										rule_match_veipif_mask, (unsigned long long)0, smux_vlan_cmd_ds_action);
					rtk_tr142_set_smux_cmd(smux_cmd);
				}
				else
				{
					sprintf(smux_cmd, SMUXCTL " --if %s --tags %d --rxmc --filter-vid %d 0 --filter-skb-mark2 0x%llx 0x%llx %s",
										ALIASNAME_NAS0, i, p_mcast_rule->ifInfo.vid, rule_match_mask, rule_match_mark, smux_vlan_cmd_ds_action);
					rtk_tr142_set_smux_cmd(smux_cmd);
				}
			}
		}
	}
	else 
	{
		stream_id_mask = SOCK_MARK2_STREAMID_MASK | SOCK_MARK2_STREAMID_ENABLE_MASK;
		stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_mcast_rule->flowId);
		sprintf(alias_name, "tr142-bcmc_%u_flow_%d_ds", p_mcast_rule->connectionId, p_mcast_rule->flowId);

		rtk_tr142_filter_rule_translate(p_mcast_rule->vlan_rule.dsFilterRule, &filter_tag_num, smux_vlan_cmd_ds_filter);
		rtk_tr142_vlan_action_translate(p_mcast_rule->vlan_rule.dsInnerTagAct, p_mcast_rule->vlan_rule.dsOuterTagAct, filter_tag_num, smux_vlan_cmd_ds_action);
		if(p_mcast_rule->dsPriorityAct)
		{
			queue_id_mask = SOCK_MARK_QOS_SWQID_BIT_MASK;
			queue_id_mark = SOCK_MARK_QOS_SWQID_TO_MARK(p_mcast_rule->dsPriority);
			pstr_action = smux_vlan_cmd_ds_action+strlen(smux_vlan_cmd_ds_action);
			sprintf(pstr_action, " --set-skb-mark 0x%x 0x%x", queue_id_mask, queue_id_mark);
		}
		if (p_mcast_rule->vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_EGRESS_PORT_BIT)
		{
			egressMask = p_mcast_rule->vlan_rule.dsFilterRule.egressPortMask;
		}
		if(p_mcast_rule->isMcRule)
		{
			pstr_filter = smux_vlan_cmd_ds_filter+strlen(smux_vlan_cmd_ds_filter);
			sprintf(pstr_filter, " --filter-multicast");
		}
		
		if (p_mcast_rule->action)
		{
			//filter rule , if hit then set target to CONTINUE. 
			//if not hit at all, it will change target to DROP at last
			
			ponPhyMask = rtk_port_get_wan_phyMask() | rtk_port_get_cpu_phyMask();
			//if egressMask for CPU port or PON port it is VEIP case, and the rule action need trainlate on ingress WAN
			if(egressMask & ponPhyMask)
			{
				sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s %s --set-skb-mark2 0x%llx 0x%llx --rule-alias %s_veip_action --rule-priority %d --rule-append",
										ALIASNAME_NAS0, smux_vlan_cmd_ds_filter, smux_vlan_cmd_ds_action, rule_match_mask, rule_match_mark, alias_name, SMUX_RULE_PRIO_BCMC_VEIP_FILTER);
				rtk_tr142_set_smux_cmd(smux_cmd);
			}

			//if egressMask bind lanport it is PPTP case, and the rule action trainlate on egress LAN 
			if(egressMask & rtk_port_get_all_lan_phyMask())
			{
				sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s --set-skb-mark2 0x%llx 0x%llx --rule-alias %s --rule-priority %d --rule-append",
										ALIASNAME_NAS0, smux_vlan_cmd_ds_filter, rule_match_mask, rule_match_mark, alias_name, SMUX_RULE_PRIO_BCMC_PPTP_FILTER);
				rtk_tr142_set_smux_cmd(smux_cmd);
				for (logPortId = 0; logPortId < ELANVIF_NUM; logPortId++)
				{
					phyPortId = rtk_port_get_lan_phyID(logPortId);
					if (phyPortId >= 0 && *(ELANRIF[logPortId]) != '\0' && (egressMask& (1<<phyPortId)))
					{
						sprintf(smux_cmd, SMUXCTL " --if %s --tx %s %s --rule-alias %s --rule-priority %d --target ACCEPT --rule-append",
													ELANRIF[logPortId],
													smux_vlan_cmd_ds_filter, smux_vlan_cmd_ds_action,
													alias_name, SMUX_RULE_PRIO_BCMC_RULE);
						rtk_tr142_set_smux_cmd(smux_cmd);
					}
				}
			}

			sprintf(smux_cmd, "echo add mark2 0x%llx 0x%llx > /proc/rtk_smuxdev/gem_port_skbmark",stream_id_mark, stream_id_mask);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
		else
		{
			smux_cmd[0] = '\0';
			sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s --rule-remove-alias %s+", 
										ALIASNAME_NAS0, smux_vlan_cmd_ds_filter, alias_name);
			rtk_tr142_set_smux_cmd(smux_cmd);
			
			for (logPortId = 0; logPortId < ELANVIF_NUM; logPortId++)
			{
				if (*(ELANRIF[logPortId]) != '\0')
				{
					sprintf(smux_cmd, SMUXCTL " --if %s --tx %s %s --rule-remove-alias %s+", 
														ELANRIF[logPortId], 
														smux_vlan_cmd_ds_filter, smux_vlan_cmd_ds_action, 
														alias_name);
					rtk_tr142_set_smux_cmd(smux_cmd);
				}
			}

			smux_cmd[0] = '\0';
			sprintf(smux_cmd, "echo del mark2 0x%llx 0x%llx > /proc/rtk_smuxdev/gem_port_skbmark",stream_id_mark, stream_id_mask);
			rtk_tr142_set_smux_cmd(smux_cmd);
		}
	}

#if 0
	ponPhyMask = rtk_port_get_wan_phyMask();

	if (p_mcast_rule->action)
	{
		vcTotal = mib_chain_total(MIB_ATM_VC_TBL);
		for (i = 0; i < vcTotal; i++)
		{
			if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&vcEntry) || vcEntry.enable == 0)
				continue;
			if (p_mcast_rule->ifIndex != 0 && p_mcast_rule->ifIndex != vcEntry.ifIndex)
			{
				continue;
			}
			wanEgressMask = rtk_tr142_get_l2_lanphymask_by_groupid(vcEntry.itfGroupNum);
			if (egressMask & wanEgressMask)
			{
				smux_cmd[0] = '\0';
				rtk_tr142_get_ifname_by_ifIndex(vcEntry.ifIndex, ifname, sizeof(ifname));
				DBG_LOG("(%s) ifName = %s, egressMask = 0x%x, wanEgressMask = 0x%x\n", __FUNCTION__, ifname, egressMask, wanEgressMask);
				sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s --set-rxif %s --rule-alias %s_%s --target CONTINUE --rule-append",
											ALIASNAME_NAS0, smux_vlan_cmd_ds, ifname, alias_name, ifname);
				rtk_tr142_set_smux_cmd(smux_cmd);
				match = 1;
			}	
			if (p_mcast_rule->ifIndex != 0 && p_mcast_rule->ifIndex == vcEntry.ifIndex)
				break;
		}

		if (match)
		{
			smux_cmd[0] = '\0';
			sprintf(smux_cmd, "echo add mark1 0x%x 0x%x > /proc/rtk_smuxdev/gem_port_skbmark",stream_id_mark, stream_id_mask);
			system(smux_cmd);
		}
	}
	else
	{
		if (p_mcast_rule->ifIndex != 0)
		{
			smux_cmd[0] = '\0';
			rtk_tr142_get_ifname_by_ifIndex(p_mcast_rule->ifIndex, ifname, sizeof(ifname));
			sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s --rule-remove-alias %s_%s", ALIASNAME_NAS0, smux_vlan_cmd_ds, alias_name, ifname);
			rtk_tr142_set_smux_cmd(smux_cmd);
			// don't clean streamId of gem_port_skbmark when clear specific interface
		}
		else
		{
			smux_cmd[0] = '\0';
			sprintf(smux_cmd, SMUXCTL " --if %s --rxmc %s --rule-remove-alias %s+", ALIASNAME_NAS0, smux_vlan_cmd_ds, alias_name);
			rtk_tr142_set_smux_cmd(smux_cmd);

			smux_cmd[0] = '\0';
			sprintf(smux_cmd, "echo del mark1 0x%x 0x%x > /proc/rtk_smuxdev/gem_port_skbmark",stream_id_mark, stream_id_mask);
			system(smux_cmd);
		}
	}
#endif
	return 0;
}

int rtk_tr142_set_l2_rule_to_smux(va_list argp)
{
	rtk_tr142_nlmsg_l2_ctrl_t *p_l2_rule = va_arg(argp, rtk_tr142_nlmsg_l2_ctrl_t *);
	va_end(argp);
	DBG_LOG("(%s) connectionID = %u, action = %u, ingress port mask = 0x%x\n", __FUNCTION__, p_l2_rule->connectionId, p_l2_rule->action, p_l2_rule->ingressPortMask);

	unsigned long long smux_filter_skb_mark2 = 0, smux_filter_skb_mask2 = 0;
	unsigned long long stream_id_mark = 0, stream_id_mask = 0;
	unsigned int queue_id_mark = 0, queue_id_mask = 0;
	char smux_cmd[2048] = {0}, ifname[64] = {0}, smux_vlan_cmd_us[512] = {0};
	char smux_vlan_cmd_ds_filter[512] = {0}, smux_vlan_cmd_ds_action[512] = {0}, *pstr = NULL, *pstr_action = NULL;
	char smux_us_rule_type[128] = {0}, smux_ds_rule_type[128] = {0}, smux_rule_alias[64] = {0}, pptp_lan[32] = {0}, bifname[512] = {0};
	int logPortId = -1, phyPortId = -1, filter_tag_num = 0;
	unsigned int tr142_customer_flag = 0;
	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));

#if defined(CONFIG_00R0)
	/* Ignore special rules for ZTE OLT */
	if ((p_l2_rule->ingressPortMask & rtk_port_get_wan_phyMask()) || (p_l2_rule->ingressPortMask & rtk_port_get_cpu_phyMask()))
	{
		for (logPortId = 0; logPortId < ELANVIF_NUM; logPortId++)
		{
			if (*(ELANRIF[logPortId]) != '\0')
			{
				phyPortId = rtk_port_get_lan_phyID(logPortId);
				if (phyPortId >= 0 && (p_l2_rule->ingressPortMask & (1 << phyPortId)))
				{
					MIB_CE_SW_PORT_T portEntry;
					if (!mib_chain_get(MIB_SW_PORT_TBL, logPortId, &portEntry))
						continue;

					if (portEntry.omci_uni_portType != OMCI_PORT_TYPE_VEIP)
					{
						rtk_tr142_port_type_cfg_set(phyPortId, OMCI_PORT_TYPE_VEIP, 0);
						rtk_tr142_port_mac_learning_limit_cfg_set(phyPortId, -1);
					}
				}
			}
		}
		return 0;
	}
#endif

/*
	if ((logPortId = rtk_if_name_get_by_lan_phyID(p_l2_rule->ingressport, NULL)) < 0)
	{
		DBG_LOG("%s %d: Cannot get L2 LAN logical port ID by ingress port(%u) fail\n", __FUNCTION__,__LINE__, p_l2_rule->ingressport);
		return -1;
	}

	if (rtk_tr142_get_l2_wanIfname_by_lanport(p_l2_rule->ingressPortMask, ifname, sizeof(ifname)) == NULL)
	{
		DBG_LOG("%s %d: Cannot get L2 WAN by ingress port(%u) fail\n", __FUNCTION__,__LINE__, p_l2_rule->ingressport);
		return -1;
	}
*/
	if(p_l2_rule->dsPriorityAct)
	{
		queue_id_mask = SOCK_MARK_QOS_SWQID_BIT_MASK;
		queue_id_mark = SOCK_MARK_QOS_SWQID_TO_MARK(p_l2_rule->dsPriority);
	}

	sprintf(smux_rule_alias, "tr142-l2_%u_flow_%u", p_l2_rule->connectionId, p_l2_rule->flowId);

	if (p_l2_rule->action)
	{
		if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
			sprintf(smux_us_rule_type, "--rule-priority %u --rule-append", SMUX_RULE_PRIO_PPTP + p_l2_rule->vlan_rule.usFilterRulePriority);
		if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_DS || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
			sprintf(smux_ds_rule_type, "--rule-priority %u --rule-append", SMUX_RULE_PRIO_PPTP + p_l2_rule->vlan_rule.dsFilterRulePriority);
	}
	else
	{
		sprintf(smux_us_rule_type, "--rule-remove-alias %s+", smux_rule_alias);
		sprintf(smux_ds_rule_type, "--rule-remove-alias %s+", smux_rule_alias);
	}
	
	if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
	{
		//for enable SN bit assign to 1 when the WAN tx;
		stream_id_mask = SOCK_MARK2_STREAMID_MASK | SOCK_MARK2_STREAMID_ENABLE_MASK;
		stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 0) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_l2_rule->flowId);		
		smux_filter_skb_mask2 = SOCK_MARK2_STREAMID_ENABLE_MASK;
		smux_filter_skb_mark2 = 0;
		sprintf(smux_vlan_cmd_us, " --filter-skb-mark2 0x%llx 0x%llx --set-skb-mark2 0x%llx 0x%llx ", 
									smux_filter_skb_mask2, smux_filter_skb_mark2, stream_id_mask, stream_id_mark);
		rtk_tr142_vlan_rule_translate(TR142_RULE_DIRECTION_US, p_l2_rule->vlan_rule, smux_vlan_cmd_us);
	}
	if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_DS || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
	{
		stream_id_mask = SOCK_MARK2_STREAMID_MASK | SOCK_MARK2_STREAMID_ENABLE_MASK;
		stream_id_mark = SOCK_MARK2_STREAMID_ENABLE_SET(stream_id_mark, 1) | SOCK_MARK2_STREAMID_SET(stream_id_mark, p_l2_rule->flowId);
		
		rtk_tr142_filter_rule_translate(p_l2_rule->vlan_rule.dsFilterRule, &filter_tag_num, smux_vlan_cmd_ds_filter);
		rtk_tr142_vlan_action_translate(p_l2_rule->vlan_rule.dsInnerTagAct, p_l2_rule->vlan_rule.dsOuterTagAct, filter_tag_num, smux_vlan_cmd_ds_action);
		//rtk_tr142_vlan_rule_translate(TR142_RULE_DIRECTION_DS, p_l2_rule->vlan_rule, smux_vlan_cmd_ds);

		if (force_ds_flow_id_filter == 1  && (!strstr(smux_vlan_cmd_ds_filter, "--filter-skb-mark2")))
		{
			smux_filter_skb_mask2 = stream_id_mask;
			smux_filter_skb_mark2 = stream_id_mark;
			pstr = smux_vlan_cmd_ds_filter+strlen(smux_vlan_cmd_ds_filter);
			sprintf(pstr, " --filter-skb-mark2 0x%llx 0x%llx ", smux_filter_skb_mask2, smux_filter_skb_mark2);
		}
		if(p_l2_rule->dsPriorityAct)
		{
			pstr_action = smux_vlan_cmd_ds_action+strlen(smux_vlan_cmd_ds_action);
			sprintf(pstr_action, " --set-skb-mark 0x%x 0x%x", queue_id_mask, queue_id_mark);
		}
	}
	
	for (logPortId = 0; logPortId < ELANVIF_NUM; logPortId++)
	{
		if (*(ELANRIF[logPortId]) != '\0')
		{
			phyPortId = rtk_port_get_lan_phyID(logPortId);
			if(phyPortId >= 0 && (p_l2_rule->ingressPortMask & (1<<phyPortId)))
			{
				sprintf(pptp_lan, "%s_pptp_%d", ELANRIF[logPortId], p_l2_rule->briIdx);
				if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_US || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
				{
					
					sprintf(smux_cmd, SMUXCTL " --if %s --rx --set-rxif %s %s --target ACCEPT --rule-alias %s %s",   
												ELANRIF[logPortId], pptp_lan, smux_vlan_cmd_us,  
												smux_rule_alias, smux_us_rule_type);
					rtk_tr142_set_smux_cmd(smux_cmd);
				}
				if (p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_ONLY_DS || p_l2_rule->vlan_rule.direction == OMCI_RULE_DIR_BOTH)
				{
					sprintf(smux_cmd, SMUXCTL " --if %s --tx --filter-txif %s %s %s %s --target ACCEPT --rule-alias %s %s",
												ELANRIF[logPortId], pptp_lan,
												((tr142_customer_flag & TR142_CUSTOMER_FLAG_L2RULE_COMPARE_DMAC_VID_BY_LUT) ? "--filter-uni-dmac-outermost-vlan 1" : ""),
												smux_vlan_cmd_ds_filter, smux_vlan_cmd_ds_action,
												smux_rule_alias, smux_ds_rule_type);
					rtk_tr142_set_smux_cmd(smux_cmd);

					if (rtk_tr142_get_l2_wanIfname_by_lanport(phyPortId, ifname, sizeof(ifname), p_l2_rule->briIdx) != NULL
						&& strcat(ifname, " ") && strstr(bifname, ifname) == NULL)
					{
						sprintf(smux_cmd, SMUXCTL " --if %s --rx --set-rxif %s %s --target ACCEPT --rule-alias %s %s", 
														ALIASNAME_NAS0, ifname, 
														smux_vlan_cmd_ds_filter, 
														smux_rule_alias, smux_ds_rule_type);
						rtk_tr142_set_smux_cmd(smux_cmd);

						strcat(bifname, ifname);
					}
				}
			}
		}
	}

	return 0;
}

int rtk_tr142_set_interface_carrier(va_list argp)
{
	rtk_tr142_nlmsg_interface_carrier_ctrl_t *p_interface_carrier = va_arg(argp, rtk_tr142_nlmsg_interface_carrier_ctrl_t *);
	va_end(argp);
	DBG_LOG("(%s) ifIndex = %u, action = %u\n", __FUNCTION__, p_interface_carrier->ifIndex, p_interface_carrier->action);
	char smux_cmd[2048] = {0}, ifname[16] = {0};

	rtk_tr142_get_ifname_by_ifIndex(p_interface_carrier->ifIndex, ifname, sizeof(ifname));

	if (p_interface_carrier->action)
	{
		sprintf(smux_cmd, "echo \"carrier %s on\" > /proc/rtk_smuxdev/interface", ifname);
		DBG_LOG("===> [%s]\n", smux_cmd);
		system(smux_cmd);
		sprintf(smux_cmd, SMUXCTL " --if %s --carrier AUTO", ifname);
		rtk_tr142_set_smux_cmd(smux_cmd);
	}
	else
	{
		sprintf(smux_cmd, "echo \"carrier %s off\" > /proc/rtk_smuxdev/interface", ifname);
		DBG_LOG("===> [%s]\n", smux_cmd);
		system(smux_cmd);
		sprintf(smux_cmd, SMUXCTL " --if %s --carrier MANUAL", ifname);
		rtk_tr142_set_smux_cmd(smux_cmd);
	}

	return 0;
}
int rtk_tr142_set_dscp2pbit_to_smux(va_list argp)
{
	rtk_tr142_nlmsg_dscp2pbit_ctrl_t *p_dscp2pbit_rule = va_arg(argp, rtk_tr142_nlmsg_dscp2pbit_ctrl_t *);
	va_end(argp);
	char cmd_buff[1024] = {0};
	int i = 0;
	for(i = 0 ; i <OMCI_DM_MAX_DSCP_NUM ; i++)
	{
		sprintf(cmd_buff, "echo dscp_mapping_change_default %d %d > proc/rtk_smuxdev/dscp_mapping", i,p_dscp2pbit_rule->dscp[i]);
		va_cmd("/bin/sh", 2, 1, "-c", cmd_buff);
	}
	return 1;
}
#endif

/* Utilities */
#if !defined(CONFIG_OPENWRT_SDK)
static void get_wan_by_if_id(unsigned int if_id, MIB_CE_ATM_VC_Tp pEntry, int *idx)
{
	int total, i;

	if(pEntry == NULL)
		return;

	*idx = -1;
	total = mib_chain_total(MIB_ATM_VC_TBL);

	for(i = 0 ; i < total ; i++)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, pEntry)== 0)
			continue;

		if(pEntry->omci_configured == 0)
			continue;

		if(pEntry->omci_if_id == if_id)
		{
			*idx = i;
			return;
		}
	}
}

static void clear_other_tr069_wan(unsigned int if_id)
{
	int total = mib_chain_total(MIB_ATM_VC_TBL);
	MIB_CE_ATM_VC_T entry;
	int i = 0;

	for(i = (total - 1) ; i >= 0 ; i--)
	{
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry))
			continue;

		if(entry.omci_configured && entry.omci_if_id == if_id)
			continue;

		if(entry.applicationtype & X_CT_SRV_TR069)
		{
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC) || defined(CONFIG_00R0)
#if defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_)
			rtk_layer2bridging_update_wan_interface_mib_table(0, entry.ifIndex, 0);
#endif
			deleteConnection(CONFIGONE, &entry);
			mib_chain_delete(MIB_ATM_VC_TBL, i);
#else
			entry.applicationtype &= ~X_CT_SRV_TR069;
			if(entry.applicationtype==0)
				entry.applicationtype = X_CT_SRV_OTHER;
				
			mib_chain_update(MIB_ATM_VC_TBL, &entry, i);
#endif
		}
	}

}

static int get_new_ifIndex(int cmode)
{
	int ifMap = 0;
	int total = mib_chain_total(MIB_ATM_VC_TBL);
	MIB_CE_ATM_VC_T entry;
	int i = 0;

	for (i=0; i<total; i++)
	{
		if (!mib_chain_get(MIB_ATM_VC_TBL, i, (void *)&entry))
			continue;

		if(MEDIA_ETH == MEDIA_INDEX(entry.ifIndex))
			ifMap |= 1 << PTM_INDEX(entry.ifIndex);	// vc map
	}

	return if_find_index(cmode, ifMap);
}

int init_wan_entry(MIB_CE_ATM_VC_Tp pEntry, int cmode)
{
#if !defined(CONFIG_OPENWRT_SDK) && defined(GEN_WAN_MAC)
	char macaddr[MAC_ADDR_LEN] = {0};
#endif

	memset(pEntry, 0, sizeof(MIB_CE_ATM_VC_T));

	pEntry->brmode = BRIDGE_DISABLE;
	pEntry->cmode = cmode;

	pEntry->ifIndex = get_new_ifIndex(pEntry->cmode);

	if(pEntry->ifIndex == NA_VC)
	{
		DBG_ERROR("Error: No ifIndex available!\n");
		return -1;
	}
	pEntry->ifIndex = TO_IFINDEX(MEDIA_ETH, PPP_INDEX(pEntry->ifIndex), PTM_INDEX(pEntry->ifIndex));
	pEntry->mtu = 1500;

#if !defined(CONFIG_OPENWRT_SDK) && defined(GEN_WAN_MAC)
	mib_get(MIB_ELAN_MAC_ADDR, (void *)macaddr);
	setup_mac_addr((unsigned char *)macaddr,WAN_HW_ETHER_START_BASE + ETH_INDEX(pEntry->ifIndex));
	memcpy(pEntry->MacAddr, macaddr, MAC_ADDR_LEN);
#endif

	pEntry->omci_configured = 1;

	return 0;
}

#ifdef CONFIG_USER_IGMPTR247
static void get_mcast_profile_by_id(uint16 profile_id, MIB_OMCI_DM_MCAST_PROFILE_ENTRY_Tp pEntry, int *idx)
{
	int total = 0, i = 0;
	

	*idx = -1;
	total = mib_chain_total(MIB_OMCI_DM_MCAST_PROFILE_TBL);

	for(i = 0 ; i < total ; i++)
	{
		if(mib_chain_get(MIB_OMCI_DM_MCAST_PROFILE_TBL, i, pEntry)== 0)
			continue;

		if(pEntry->profileId == profile_id)
		{
			*idx = i;
			return;
		}
	}
}

static void get_mcast_port_Info_by_id(uint16 port_id, MIB_OMCI_DM_MCAST_PORT_ENTRY_Tp pEntry, int *idx)
{
	int total = 0, i = 0;

	*idx = -1;
	total = mib_chain_total(MIB_OMCI_DM_MCAST_PORT_TBL);

	for(i = 0 ; i < total ; i++)
	{
		if(mib_chain_get(MIB_OMCI_DM_MCAST_PORT_TBL, i, pEntry)== 0)
			continue;
		
		if(pEntry->portId == port_id)
		{
			*idx = i;
			return;
		}
	}
}
#endif

#endif

/* OMCI Operations */
static int omci_op_reset_all_if()
{
	int cnt = 0, i;
	int total;

	DBG_LOG("%s is called.\n", __FUNCTION__);

#if !defined(CONFIG_OPENWRT_SDK)
	MIB_CE_ATM_VC_T entry;

	total = mib_chain_total(MIB_ATM_VC_TBL);

	for(i = total - 1 ; i >= 0 ; i--)
	{
		if(mib_chain_get(MIB_ATM_VC_TBL, i, &entry)== 0)
			continue;

		if(entry.omci_configured == 0)
			continue;
		/* We shouldn't delete PPTP WAN, Because OLT doesn't know PPTP WAN.
		 * Only delete the WAN which is created by OLT, but not include the WAN with PPTP service.
		 * The WAN with PPTP service was control by TR142 L2 rules manager.
		 */
		if (entry.applicationtype == X_CT_SRV_PON_PPTP)
			continue;

#ifdef CONFIG_00R0 /* RT want for TR-069 ip interface which was created by OMCI was moved to the other BridgeGroup */
#if defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_)
		if (entry.applicationtype & X_CT_SRV_TR069)
		{
			int i = 0, total = 0;
			unsigned int l2br_chainid = 0;
			MIB_L2BRIDGE_GROUP_T l2br_group_entry = {0};
			MIB_L2BRIDGE_FILTER_T l2br_filter_entry = {0};
			MIB_L2BRIDGE_MARKING_T l2br_marking_entry = {0};

			if (rtk_layer2bridging_get_group_by_groupnum(&l2br_group_entry, entry.itfGroupNum, &l2br_chainid) == 1 && l2br_group_entry.omci_configured == 1)
			{
				total = mib_chain_total(MIB_L2BRIDGING_FILTER_TBL);
				for (i = (total - 1); i >= 0; i--)
				{
					if (!mib_chain_get(MIB_L2BRIDGING_FILTER_TBL, i, (void *)&l2br_filter_entry))
						continue;

					if (l2br_filter_entry.groupnum == entry.itfGroupNum)
					{
						mib_chain_delete(MIB_L2BRIDGING_FILTER_TBL, i);
					}
				}

				total = mib_chain_total(MIB_L2BRIDGING_MARKING_TBL);
				for (i = (total - 1); i >= 0; i--)
				{
					if (!mib_chain_get(MIB_L2BRIDGING_MARKING_TBL, i, (void *)&l2br_marking_entry))
						continue;

					if (l2br_marking_entry.groupnum == entry.itfGroupNum)
					{
						mib_chain_delete(MIB_L2BRIDGING_MARKING_TBL, i);
					}
				}

				setup_interface_grouping((void *)&l2br_group_entry, 0);
				mib_chain_delete(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, l2br_chainid);
			}
		}
#endif
#endif

		deleteConnection(CONFIGONE, &entry);
		mib_chain_delete(MIB_ATM_VC_TBL, i);
		cnt++;
	}
#endif

	return cnt;
}

static int omci_op_reset_if(if_info_t *info)
{
	int idx;

	DBG_LOG("%s is called to delete if_id %d.\n", __FUNCTION__, info->if_id);

#if !defined(CONFIG_OPENWRT_SDK)
	MIB_CE_ATM_VC_T entry = {0};

	get_wan_by_if_id(info->if_id, &entry, &idx);

	if(idx < 0)
		return 0;

#ifdef CONFIG_00R0 /* RT want for TR-069 ip interface which was created by OMCI was moved to the other BridgeGroup */
#if defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_)
	if (entry.applicationtype & X_CT_SRV_TR069)
	{
		int i = 0, total = 0;
		unsigned int l2br_chainid = 0;
		MIB_L2BRIDGE_GROUP_T l2br_group_entry = {0};
		MIB_L2BRIDGE_FILTER_T l2br_filter_entry = {0};
		MIB_L2BRIDGE_MARKING_T l2br_marking_entry = {0};

		if (rtk_layer2bridging_get_group_by_groupnum(&l2br_group_entry, entry.itfGroupNum, &l2br_chainid) == 1 && l2br_group_entry.omci_configured == 1)
		{
			total = mib_chain_total(MIB_L2BRIDGING_FILTER_TBL);
			for (i = (total - 1); i >= 0; i--)
			{
				if (!mib_chain_get(MIB_L2BRIDGING_FILTER_TBL, i, (void *)&l2br_filter_entry))
					continue;

				if (l2br_filter_entry.groupnum == entry.itfGroupNum)
				{
					mib_chain_delete(MIB_L2BRIDGING_FILTER_TBL, i);
				}
			}

			total = mib_chain_total(MIB_L2BRIDGING_MARKING_TBL);
			for (i = (total - 1); i >= 0; i--)
			{
				if (!mib_chain_get(MIB_L2BRIDGING_MARKING_TBL, i, (void *)&l2br_marking_entry))
					continue;

				if (l2br_marking_entry.groupnum == entry.itfGroupNum)
				{
					mib_chain_delete(MIB_L2BRIDGING_MARKING_TBL, i);
				}
			}

			setup_interface_grouping((void *)&l2br_group_entry, 0);
			mib_chain_delete(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, l2br_chainid);
		}
	}
#endif
#endif

	if(entry.enable)
		deleteConnection(CONFIGONE, &entry);
	mib_chain_delete(MIB_ATM_VC_TBL, idx);

	DBG_LOG("deleted WAN id: %d\n", info->if_id);
#endif

	return 0;
}

static int is_same_wan_existed(MIB_CE_ATM_VC_T *pEntry, if_info_t *info)
{
	if((info->if_service_type==IF_SERVICE_TR69 && pEntry->applicationtype!=X_CT_SRV_TR069) ||
		(info->if_service_type==IF_SERVICE_SIP && pEntry->applicationtype!=X_CT_SRV_VOICE))
	{
		DBG_LOG("applicationtype check fail\n");
		return 0;
	}

	if(info->if_tci == 0xffff)
	{
		if(pEntry->vlan!=0)
		{
			DBG_LOG("%s %d, tci check fail, vlan should be 0.\n", __FUNCTION__, __LINE__);
			return 0;
		}
	}
	else
	{
		if(!pEntry->vlan ||
			(pEntry->vid!=(info->if_tci & 0xfff)) ||
			pEntry->vprio!=((info->if_tci >> 13)+1))
		{
			DBG_LOG("%s %d, tci check fail. vlan=%hhu, vid=%hu, vprio=%hu, if_tci=%hu\n", __FUNCTION__, __LINE__, pEntry->vlan, pEntry->vid, pEntry->vprio, info->if_tci);
			return 0;
		}
	}
	if(!info->if_is_ipv6_B)
	{
		//ipv4
		if(pEntry->IpProtocol&IPVER_IPV6)
		{
			DBG_LOG("%s %d, IpProtocol check fail\n", __FUNCTION__, __LINE__);
			return 0;
		}
		if(info->if_is_DHCP_B)
		{
			//DHCP
			if(pEntry->ipDhcp != DHCP_CLIENT)
			{
				DBG_LOG("%s %d, not DHCP\n", __FUNCTION__, __LINE__);
				return 0;
			}
		}
		else
		{
			//static
			if(pEntry->ipDhcp != DHCP_DISABLED ||
				memcmp(pEntry->ipAddr, &info->ip_addr, sizeof(pEntry->ipAddr)) ||
				memcmp(pEntry->netMask, &info->mask_addr, sizeof(pEntry->netMask)) ||
				memcmp(pEntry->remoteIpAddr, &info->gateway_addr, sizeof(pEntry->remoteIpAddr)) ||
				memcmp(pEntry->v4dns1, &info->primary_dns_addr, sizeof(pEntry->v4dns1)) ||
				memcmp(pEntry->v4dns2, &info->second_dns_addr, sizeof(pEntry->v4dns2))
				)
			{
				DBG_LOG("%s %d, static info check fail\n", __FUNCTION__, __LINE__);
				return 0;
			}
		}
	}
	else
	{
		//to do
	}
	return 1;
}

static int omci_op_set_if(if_info_t *info, pppoe_info_t *pppoe)
{
	int tr142_customer_flag=0;
	int idx;

	DBG_LOG("%s is called to set if_id %d, tci=%d, service=%d.\n", __FUNCTION__, info->if_id, info->if_tci, info->if_service_type);

#if !defined(CONFIG_OPENWRT_SDK)
	MIB_CE_ATM_VC_T entry = {0};

	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));

#ifdef CONFIG_E8B
	//only support VOIP & TR-069
	if(info->if_service_type == IF_SERVICE_DATA || info->if_service_type == 0)
	{
		DBG_LOG("Skip add if_id %d, because service type is %d\n", info->if_id, info->if_service_type);
		return 0;
	}
#endif

	get_wan_by_if_id(info->if_id, &entry, &idx);
	DBG_LOG("idx = %d\n", idx);

	if(idx < 0)
	{
		if(init_wan_entry(&entry,info->wan_type) < 0)
			return -1;
	}
#ifdef CONFIG_RTK_L34_ENABLE
	else if(entry.enable && entry.rg_wan_idx > 0)
	{
		if(is_same_wan_existed(&entry, info))
		{
			DBG_LOG("Skip add if_id %d, because same WAN already EXIST!\n", info->if_id);
			return 0;
		}
		deleteConnection(CONFIGONE, &entry);
		entry.rg_wan_idx = -1;
		mib_chain_update(MIB_ATM_VC_TBL, &entry, idx);
	}
#else
	else if(entry.enable)
	{
		if(is_same_wan_existed(&entry, info))
		{
			DBG_LOG("Skip add if_id %d, because same WAN already EXIST!\n", info->if_id);
			return 0;
		}
		deleteConnection(CONFIGONE, &entry);
	}
#endif

	//TODO: If IPv6/IPv4 stack is disabled
	DBG_LOG("if_is_ip_stack_B = %d\n", info->if_is_ip_stack_B);
	//entry.enable = (info->if_is_ip_stack_B == 0) ? 0 : 1;
	entry.enable = 1;

	entry.omci_if_id = info->if_id;
	DBG_LOG("if_tci = %d\n", info->if_tci);
	if(info->if_tci == 0xffff)
	{
		entry.vlan = 0;
	}
	else
	{
		entry.vlan = 1;
		entry.vid = info->if_tci & 0xfff;
		entry.vprio = (info->if_tci >> 13)+1;

		DBG_LOG("vid=%d, vprio=%d\n", entry.vid, entry.vprio);
	}

	entry.applicationtype = 0;

	/* Ignore data */
#if !defined(CONFIG_CMCC) && !defined(CONFIG_CU_BASEON_CMCC) && !defined(CONFIG_00R0)
	if(info->if_service_type & IF_SERVICE_DATA || info->if_service_type == 0)
		entry.applicationtype |= X_CT_SRV_INTERNET;
#endif

	if(info->if_service_type & IF_SERVICE_TR69) {
		entry.applicationtype |= X_CT_SRV_TR069;
		if(tr142_customer_flag&TR142_CUSTOMER_FLAG_ADD_INTERNET_IN_TR069_WAN)
			entry.applicationtype |= X_CT_SRV_INTERNET;
	}

	if(info->if_service_type & IF_SERVICE_SIP) {
		entry.applicationtype |= X_CT_SRV_VOICE;
		if(tr142_customer_flag&TR142_CUSTOMER_FLAG_ADD_INTERNET_IN_VOIP_WAN)
			entry.applicationtype |= X_CT_SRV_INTERNET;
	}

	if(!info->if_is_ipv6_B)
	{
		entry.IpProtocol |= IPVER_IPV4;

		DBG_LOG("wan_type = %d, if_is_DHCP_B = %d\n", info->wan_type, info->if_is_DHCP_B);
		if(info->wan_type == IF_CHANNEL_MODE_PPPOE)
		{
			entry.napt = pppoe->nat_enabled;
			entry.pppAuth= pppoe->auth_method;
			entry.pppCtype= pppoe->conn_type;
			entry.pppIdleTime= pppoe->release_time;
			entry.dgw = 1;
			memcpy(entry.pppUsername, pppoe->username, sizeof(entry.pppUsername));
			memcpy(entry.pppPassword, pppoe->password, sizeof(entry.pppPassword));
		}
		else if(info->if_is_DHCP_B)
		{
			//DHCP
			entry.ipDhcp = DHCP_CLIENT;
			entry.dnsMode = 1;	//get dns automatically
		}
		else
		{
			unsigned int addr = 0;

			//Static
			entry.ipDhcp = DHCP_DISABLED;
			entry.dnsMode = 0;

			addr = htonl(info->ip_addr.ipv4_addr);
			memcpy(entry.ipAddr, &addr, sizeof(entry.ipAddr));
			addr = htonl(info->mask_addr.ipv4_mask_addr);
			memcpy(entry.netMask, &addr, sizeof(entry.netMask));
			addr = htonl(info->gateway_addr.ipv4_gateway_addr);
			memcpy(entry.remoteIpAddr, &addr, sizeof(entry.remoteIpAddr));

			addr = htonl(info->primary_dns_addr.ipv4_primary_dns_addr);
			memcpy(entry.v4dns1, &addr, sizeof(entry.v4dns1));
			addr = htonl(info->second_dns_addr.ipv4_second_dns_addr);
			memcpy(entry.v4dns2, &addr, sizeof(entry.v4dns2));
		}
	}
	//TODO: IPv6

	if(entry.applicationtype & X_CT_SRV_TR069)
		clear_other_tr069_wan(entry.omci_if_id);

	if(entry.applicationtype & X_CT_SRV_INTERNET)
		entry.napt = 1;

	if(idx >= 0)
	{
#ifdef _CWMP_MIB_
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
		/* VoIP WAN created by OMCI should not be shown in TR-069 */
		if((entry.applicationtype & X_CT_SRV_VOICE))
			resetWanInstNum(&entry);
		else
			updateWanInstNum(&entry);
#endif
#endif
		DBG_LOG("updating %d, omci_configured = %d\n", idx, entry.omci_configured);
		mib_chain_update(MIB_ATM_VC_TBL, &entry, idx);
	}
	else
	{
#ifdef _CWMP_MIB_
		resetWanInstNum(&entry);
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
		/* VoIP WAN created by OMCI should not be shown in TR-069 */
		if(!(entry.applicationtype & X_CT_SRV_VOICE))
			updateWanInstNum(&entry);
#else
		updateWanInstNum(&entry);
#endif
#endif
		DBG_LOG("Add new WAN if_id=%d\n", info->if_id);
		mib_chain_add(MIB_ATM_VC_TBL, &entry);

#ifdef CONFIG_00R0 /* RT want for TR-069 ip interface which was created by OMCI was moved to the other BridgeGroup */
#if defined(_SUPPORT_INTFGRPING_PROFILE_) || defined(_SUPPORT_L2BRIDGING_PROFILE_)
		if (entry.applicationtype & X_CT_SRV_TR069)
		{
			int total = 0;
			MIB_L2BRIDGE_GROUP_T l2br_group_entry = {0};
			memset(&l2br_group_entry, 0, sizeof(MIB_L2BRIDGE_GROUP_T));

			total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
			/* Add new group for this WAN */
			if (total < IFGROUP_NUM)
			{
				l2br_group_entry.instnum = rtk_layer2bridging_get_new_group_instnum();
				l2br_group_entry.groupnum = rtk_layer2bridging_get_unused_groupnum();

				l2br_group_entry.enable = 1;
				sprintf((char *)l2br_group_entry.name, "Group_%d", l2br_group_entry.groupnum);
				l2br_group_entry.vlanid = (entry.vlan == 0) ? 0:entry.vid;
#if (defined(CONFIG_GPON_FEATURE) || defined(CONFIG_EPON_FEATURE))
				l2br_group_entry.omci_configured = 1;
				l2br_group_entry.omci_groupId = -1;
#endif
				mib_chain_add(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, (void *)&l2br_group_entry);

				/* Update Layer2Bridging tree */
				rtk_layer2bridging_set_interface_groupnum(INTFGRPING_DOMAIN_WANROUTERCONN, entry.ifIndex, l2br_group_entry.groupnum, 1);

				setup_interface_grouping((void *)&l2br_group_entry, 1);
			}
		}
#endif
#endif
	}

#ifdef CONFIG_USER_RTK_VOIP	
	if((entry.applicationtype & X_CT_SRV_VOICE))
	{
		voip_flash_server_init_variables();
		voip_flash_server_update();
		system("/bin/echo x > /var/run/solar_control.fifo");
	}
#endif

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
#ifdef CONFIG_RTK_L34_ENABLE
	FILE* fp = fopen("/tmp/RG_init_finish", "r");
	if(!fp)
		return 0;
	DBG_LOG("rg_init done...\n");
	fclose(fp);
#endif

	// Do not restart WAN if no vlan assigned
	// For CMCC ChongQing to speed up device registeration.
	if(entry.vlan)
#endif
		restartWAN(CONFIGONE, &entry);
	DBG_LOG("omci_configured = %d\n", entry.omci_configured);
#endif

	return 0;
}

static int omci_op_reset_acs()
{
#if !defined(CONFIG_OPENWRT_SDK)
#ifdef _CWMP_MIB_
	unsigned char dynamic_acs_url_selection = 0;
	mib_get_s(CWMP_DYNAMIC_ACS_URL_SELECTION, &dynamic_acs_url_selection, sizeof(dynamic_acs_url_selection));
	if (dynamic_acs_url_selection)
	{
		unsigned char configured = 0;
		mib_set(RS_OMCI_ACS_CONFIGURED, &configured);
	}
#endif
#endif

	return 0;
}

static int omci_op_set_acs(acs_info_t *info)
{
	DBG_LOG("%s is called.\n", __FUNCTION__);

	if(info == NULL)
		return -1;

#if !defined(CONFIG_OPENWRT_SDK)
#ifdef _CWMP_MIB_
	unsigned char dynamic_acs_url_selection = 0;
	mib_get_s(CWMP_DYNAMIC_ACS_URL_SELECTION, &dynamic_acs_url_selection, sizeof(dynamic_acs_url_selection));

	DBG_LOG("dynamic_acs_url_selection = %u\n", dynamic_acs_url_selection);
	DBG_LOG("acs_url = %s, username = %s, password = %s\n", info->acs_url, info->username, info->password);
	DBG_LOG("if_id = %u\n", info->related_if_id);

	if (dynamic_acs_url_selection)
	{
		unsigned char configured = 1, from = CWMP_ACS_FROM_NONE;

		mib_set(RS_OMCI_ACS_URL, info->acs_url);
		mib_set(RS_OMCI_TR069_IF_ID, &info->related_if_id);
		mib_set(RS_OMCI_ACS_USERNAME, &info->username);
		mib_set(RS_OMCI_ACS_PASSWD, &info->password);
		mib_set(RS_OMCI_ACS_CONFIGURED, &configured);

		mib_get(RS_CWMP_USED_ACS_FROM, &from);
		if (from != CWMP_ACS_FROM_DHCP)
		{
			from = CWMP_ACS_FROM_OMCI;
			mib_set(RS_CWMP_USED_ACS_URL, info->acs_url);
			mib_set(RS_CWMP_USED_ACS_FROM, &from);
		}
	}
	else
	{
		mib_set(CWMP_ACS_URL, &info->acs_url);
		mib_set(CWMP_ACS_USERNAME, &info->username);
		mib_set(CWMP_ACS_PASSWORD, &info->password);
	}
#endif
#endif

	return 0;
}
static int omci_op_set_pppoe(pppoe_info_t *info)
{
	int idx;

#if !defined(CONFIG_OPENWRT_SDK)
	MIB_CE_ATM_VC_T entry = {0};
	get_wan_by_if_id(info->related_if_id, &entry, &idx);

	if(idx < 0)
	{
		DBG_LOG("can't find related ifterface id\n");
		return -1;
	}
#ifdef CONFIG_RTK_L34_ENABLE
	else if(entry.enable && entry.rg_wan_idx > 0)
	{
		deleteConnection(CONFIGONE, &entry);
		entry.rg_wan_idx = -1;
		mib_chain_update(MIB_ATM_VC_TBL, &entry, idx);
	}
#else
	else if(entry.enable)
		deleteConnection(CONFIGONE, &entry);
#endif

	entry.napt = info->nat_enabled;
	entry.pppAuth= info->auth_method;
	entry.pppCtype= info->conn_type;
	entry.pppIdleTime= info->release_time;
	entry.dgw = 1;
	memcpy(entry.pppUsername, info->username, sizeof(entry.pppUsername));
	memcpy(entry.pppPassword, info->password, sizeof(entry.pppPassword));

	if(entry.applicationtype & X_CT_SRV_TR069)
		clear_other_tr069_wan(entry.omci_if_id);

	if(idx >= 0)
	{
		DBG_LOG("updating %d, omci_configured = %d\n", idx, entry.omci_configured);
		mib_chain_update(MIB_ATM_VC_TBL, &entry, idx);
	}

#ifdef CONFIG_USER_RTK_VOIP
	if(entry.applicationtype & X_CT_SRV_VOICE)
	{
		voip_flash_server_init_variables();
		voip_flash_server_update();
	}
#endif

	restartWAN(CONFIGONE, &entry);
	DBG_LOG("omci_configured = %d\n", entry.omci_configured);
#endif

	return 0;
}

#if 0
/* If lock failed, try this*/
/*
static pthread_mutex_t set_lock;
static pthread_mutexattr_t lock_attr;
*/
static pthread_mutex_t set_lock = PTHREAD_MUTEX_INITIALIZER;
#else
int pipeFd[2];
#endif

static unsigned int tr142_get_SysUptime(){
	struct sysinfo info={0};
	if (sysinfo(&info) == 0){
		return info.uptime;
	}
	return time(0);
}

void *omci_cfg_set_thread(void *arg)
{
	mgmt_cfg_msg_t param;
	pthread_t tid = pthread_self();
	int ret = 0;
	char errStr[256];
	mgmt_cfg_t info_tr069;
	fd_set fds;
	struct timeval tv;
	int max_fd = pipeFd[0] + 1;
	unsigned int current_time = 0, last_time = 0;
	unsigned int tr069wan_delay = 2;

	prctl(PR_SET_NAME, "libtr142");
	mib_get(MIB_TR142_TR069WAN_DELAY, (void *)&tr069wan_delay);
	while(1)
	{
		if(0 != last_time)
		{
			current_time = tr142_get_SysUptime();
			if(current_time - last_time >= tr069wan_delay){
				printf("%s,current time %d, set tr069 wan over %d seconds, start setting...\n", __FUNCTION__, current_time, tr069wan_delay);
				omci_op_set_if(&info_tr069.if_entry, &info_tr069.pppoe);
				memset(&info_tr069, 0, sizeof(info_tr069));
				last_time = 0;
			}
		}
	
        FD_ZERO(&fds);
        FD_SET(pipeFd[0], &fds);

		tv.tv_sec = 1;
		tv.tv_usec = 0;

		select(max_fd, &fds, NULL, NULL, &tv);
        if(FD_ISSET(pipeFd[0], &fds))
		{
			ret = read(pipeFd[0], &param, sizeof(mgmt_cfg_msg_t));	
			if(ret < 0)
			{
				if(errno != EAGAIN && errno != EINTR){
					strerror_r(errno, errStr, sizeof(errStr));
					DBG_LOG("Read socket failed %s\n", errStr);
				}
				continue;
			}
			else if(ret != sizeof(mgmt_cfg_msg_t))
			{
				DBG_LOG("PIPE read length not equals sizeof(mgmt_cfg_msg_t)\n");
				continue;
			}
			DBG_LOG("tid %li starts, op = %d\n",  (unsigned long int)tid, param.op_id);

			switch(param.op_id)
			{
			case OP_RESET_ALL:
				omci_op_reset_all_if();
				omci_op_reset_acs();
				break;
			case OP_RESET_ACS:
				omci_op_reset_acs();
				break;
			case OP_SET_ACS:
				omci_op_set_acs(&param.cfg.acs);
				break;
			case OP_SET_IF:
				if(param.cfg.if_entry.if_service_type & IF_SERVICE_TR69)
				{
					current_time = tr142_get_SysUptime();
					printf("%s, time %d set tr069 if, before set time is %d,  delay %d start\n", 
						__FUNCTION__, current_time, last_time, tr069wan_delay);
					last_time = current_time;
					memcpy(&info_tr069, &param.cfg, sizeof(info_tr069));
				}
				else
				{
					omci_op_set_if(&param.cfg.if_entry, &param.cfg.pppoe);
				}
				break;
			case OP_RESET_IF:
				omci_op_reset_if(&param.cfg.if_entry);
				break;
			case OP_SET_PPPOE:
				omci_op_set_pppoe(&param.cfg.pppoe);
				break;
			default:
				DBG_ERROR("Unknown command %d!\n", param.op_id);
				break;
			}

			DBG_LOG("tid %li finish, op = %d\n", (unsigned long int)tid, param.op_id);
		}
	}
	return NULL;
}

unsigned int omci_cfg_set(mgmt_cfg_msg_t *pParam, unsigned int len)
{
#if 0
	pthread_t tid = 0, tid2 = 0;
	mgmt_cfg_msg_t *param = malloc(sizeof(mgmt_cfg_msg_t));

	if(pParam == NULL){
		return FAL_FAIL;
	}
#endif

//	memcpy(param, pParam, sizeof(mgmt_cfg_msg_t));

	/* If lock failed, try this*/
	/*
	pthread_mutexattr_init(&lock_attr);
	pthread_mutexattr_settype(&lock_attr, PTHREAD_MUTEX_RECURSIVE);

	if (pthread_mutex_init(&set_lock, &lock_attr) != 0)
	{
		fprintf(stderr,"[libtr142] Mutex init failed\n");
		return NULL;
	}
	*/

	// Use thread to do configurations to avoid OLT timeout
	DBG_LOG("%s is called\n", __FUNCTION__);
	int ret;
	char errStr[256];
reWrite:	
	/* Using PIPE for IPC between main thread and libtr142*/
	ret = write(pipeFd[1], pParam, sizeof(mgmt_cfg_msg_t));
	if(ret < 0)
	{
		if(errno != EAGAIN && errno != EINTR){			
			strerror_r(errno, errStr, sizeof(errStr));
			DBG_ERROR("Error: PIPE write error %s!\n", errStr);
			return FAL_FAIL;
		}
		goto reWrite;
	}
	else if(ret != sizeof(mgmt_cfg_msg_t))
	{		
		DBG_LOG("PIPE write length not equals sizeof(mgmt_cfg_msg_t)\n");
		return FAL_FAIL;
	}
//	memcpy(param, pParam, sizeof(mgmt_cfg_msg_t));

#if 0 // for mutex_lock test
	param = malloc(sizeof(mgmt_cfg_msg_t));
	memcpy(param, pParam, sizeof(mgmt_cfg_msg_t));
	pthread_create(&tid2, NULL, omci_cfg_set_thread, param);
	pthread_detach(tid2);
#endif

	return FAL_OK;
}

unsigned int omci_cfg_parser(va_list argp)
{
	mgmt_cfg_msg_t *pParam = va_arg(argp, mgmt_cfg_msg_t *);
	unsigned int len = va_arg(argp, unsigned int);
	va_end(argp);

	return omci_cfg_set(pParam, len);
}

#ifdef CONFIG_USER_IGMPTR247
static unsigned int rtk_tr142_igmpHook_devStatistic_get(int mcast_cmd_id, unsigned int portId, char *ifname)
{
	unsigned int value = 0;
#if defined(CONFIG_COMMON_RT_API) && defined(CONFIG_RTK_IGMP_MLD_SNOOPING_MODULE)
	int i = 0, total = 0;
	char br_interface[16] = {0};
	MIB_L2BRIDGE_GROUP_T entry = {0};
	rt_igmpHook_devStatistic_t statisticInfo = {0};
	rt_igmpHook_devInfo_t devInfo;
	if(portId == rtk_port_get_wan_phyID())
	{
		total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
		for (i = 0; i < total; i++)
		{
			if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)&entry))
				continue;

			if(entry.omci_configured == 0 && entry.enable)
			{
				sprintf(br_interface, "br%d", entry.groupnum);
				strncpy(devInfo.devIfname, br_interface, sizeof(devInfo.devIfname));
				devInfo.devIfidx = get_dev_ifindex(br_interface);
				rt_igmpHook_devStatistic_get(devInfo, 0, &statisticInfo);
				switch (mcast_cmd_id)
				{
					case OMCI_DM_MCAST_CMD_CURRENT_BW_GET:
						value += statisticInfo.curWeight;
						break;
					case OMCI_DM_MCAST_CMD_JOIN_MSG_COUNT_GET:
						value += statisticInfo.joinCnt;
						break;
					case OMCI_DM_MCAST_CMD_BW_EXCEEDED_COUNT_GET:
						value += statisticInfo.bandwidthExceedCnt;
						break;
					default:
						break;
				}
			}
		}
	}
	else
	{
		strncpy(devInfo.devIfname, ifname, sizeof(devInfo.devIfname));
		devInfo.devIfidx = get_dev_ifindex(ifname);
		rt_igmpHook_devStatistic_get(devInfo, 0, &statisticInfo);
		switch (mcast_cmd_id)
		{
			case OMCI_DM_MCAST_CMD_CURRENT_BW_GET:
				value = statisticInfo.curWeight;
				break;
			case OMCI_DM_MCAST_CMD_JOIN_MSG_COUNT_GET:
				value = statisticInfo.joinCnt;
				break;
			case OMCI_DM_MCAST_CMD_BW_EXCEEDED_COUNT_GET:
				value = statisticInfo.bandwidthExceedCnt;
				break;
			default:
				break;
		}
	}
#endif
	return value;
}
static void reset_ipv4_active_group()
{
	flowCnt = 0;
	while(pIpv4_active_group != NULL)
	{
		rtk_tr142_ipv4_active_group_tp pnode = pIpv4_active_group;
		pIpv4_active_group = pIpv4_active_group->next;
		free(pnode);
	}
}
static int ipv4_active_group_get(omci_dm_mcast_ipv4_active_group_table_t *pIpv4GroupTbl, char *ifname)
{
#if defined(CONFIG_COMMON_RT_API) && defined(CONFIG_RTK_IGMP_MLD_SNOOPING_MODULE)
	rtk_tr142_ipv4_active_group_tp ptr = NULL;
	int  getIdx=0;
	rt_igmpHook_devInfo_t devInfo;
	rt_igmpHook_groupStatistic_t statisticInfo;
	strncpy(devInfo.devIfname, ifname, sizeof(devInfo.devIfname));
	devInfo.devIfidx = get_dev_ifindex(ifname);
	while(1)
	{
		if(rt_igmpHook_nextValidGroupStatistic_get(devInfo, &getIdx, 0, &statisticInfo)==SUCCESS && getIdx >= 0)
		{
			if(pIpv4_active_group == NULL)
			{
				pIpv4_active_group = malloc(sizeof(rtk_tr142_ipv4_active_group_t));
				pIpv4_active_group->groupAddr = statisticInfo.groupAddr[0];
				pIpv4_active_group->sourceAddr = statisticInfo.sourceAddr[0];
				pIpv4_active_group->vid = statisticInfo.vlanId;
				pIpv4_active_group->curClient= statisticInfo.curClient[0];
				pIpv4_active_group->curClientExistTimesSec = statisticInfo.curClientExistTimesSec;
				pIpv4_active_group->next = NULL;
				ptr = pIpv4_active_group;
			}
			else
			{
				rtk_tr142_ipv4_active_group_tp pnode = NULL;
				pnode = malloc(sizeof(rtk_tr142_ipv4_active_group_t));
				pnode->groupAddr = statisticInfo.groupAddr[0];
				pnode->sourceAddr = statisticInfo.sourceAddr[0];
				pnode->vid = statisticInfo.vlanId;
				pnode->curClient= statisticInfo.curClient[0];
				pnode->curClientExistTimesSec = statisticInfo.curClientExistTimesSec;
				pnode->next = NULL;
				ptr->next = pnode;
				ptr = ptr->next;
			}
			flowCnt++;
			getIdx++;
		}
		else
		{
			break;
		}

	}
#endif
	return FAL_OK;
}
static int multicast_new_port_create(MIB_OMCI_DM_MCAST_PORT_ENTRY_T PortEntry, unsigned int portId)
{
	char ifName[16] = {0};
	int ret = -1, i;
	MIB_CE_SW_PORT_T sw_port_entry = {0};
	PortEntry.portId = portId;
	PortEntry.profileId = 0xffff;
	if(portId == rtk_port_get_wan_phyID())
	{
		strncpy((char *)PortEntry.ifName, BRIF, sizeof(PortEntry.ifName));
	}
	else
	{
		if((i = rtk_if_name_get_by_lan_phyID(portId, NULL)) >= 0
				&& mib_chain_get(MIB_SW_PORT_TBL, i, &sw_port_entry))
		{
#if defined(CONFIG_TR142_MODULE) && defined(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)
			if(sw_port_entry.omci_uni_portType == OMCI_PORT_TYPE_PPTP)
			{
				sprintf(ifName, "%s_pptp", ELANRIF[i]);
			}
			else
#endif
			{
				strcpy(ifName, ELANVIF[i]);
			}
			memcpy(PortEntry.ifName, ifName, sizeof(PortEntry.ifName));
		}
	}
	ret = mib_chain_add(MIB_OMCI_DM_MCAST_PORT_TBL, &PortEntry);
	return ret;
}

void set_mcast_acl_entry(omci_dm_mcast_acl_entry_t *pEntry, int action)
{
	int total = 0, i = 0, index = -1, ret = -1;
#if !defined(CONFIG_OPENWRT_SDK)
	MIB_OMCI_DM_MCAST_ACL_ENTRY_T acl_entry = {0};	
	
	total = mib_chain_total(MIB_OMCI_DM_MCAST_ACL_TBL);

	for(i = 0 ; i < total ; i++)
	{
		if(mib_chain_get(MIB_OMCI_DM_MCAST_ACL_TBL, i, &acl_entry)== 0)
			continue;
		
		if((pEntry->aclTableEntryId== acl_entry.aclTableEntryId) && (pEntry->profileId==acl_entry.profileId))
		{
			index = i;
		}
	}

	if(action == 0) //Delete
	{
		if(index < 0)
		{
			DBG_LOG("%s %d: no acl rule in MIB_OMCI_DM_MCAST_ACL_TBL. Do Nothing!\n", __FUNCTION__, __LINE__);
		}
		else
		{
			if(mib_chain_delete(MIB_OMCI_DM_MCAST_ACL_TBL, index) == 0)
			{
				DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_ACL_TBL delete chain fail.\n", __FUNCTION__, __LINE__);
			}
		}
	}
	else //Add
	{	
		memset(&acl_entry, 0, sizeof(MIB_OMCI_DM_MCAST_ACL_ENTRY_T));
		acl_entry.profileId = pEntry->profileId;
		acl_entry.aclTableEntryId = pEntry->aclTableEntryId;
		acl_entry.gemId = pEntry->gemId;
		acl_entry.aniVid = pEntry->aniVid;
		acl_entry.imputedGrpBw = pEntry->imputedGrpBw;
		acl_entry.previewLen = pEntry->previewLen;
		acl_entry.previewRepeatTime = pEntry->previewRepeatTime;
		acl_entry.previewRepeatCnt = pEntry->previewRepeatCnt;
		acl_entry.previewResetTime = pEntry->previewResetTime;
		acl_entry.ipProtocol = pEntry->type;
		if(acl_entry.ipProtocol == 1) //IPv4
		{
			unsigned int ipv4=0;
			ipv4 = ntohl(pEntry->sip.ipv4);
			memcpy(acl_entry.sip_ipv4, &ipv4, sizeof(acl_entry.sip_ipv4));
			ipv4 = ntohl(pEntry->dipStart.ipv4);
			memcpy(acl_entry.dipStart_ipv4, &ipv4, sizeof(acl_entry.dipStart_ipv4));
			ipv4 = ntohl(pEntry->dipEnd.ipv4);
			memcpy(acl_entry.dipEnd_ipv4, &ipv4, sizeof(acl_entry.dipEnd_ipv4));
		}
		else
		{
			memcpy(acl_entry.sip_ipv6, &(pEntry->sip.ipv6), sizeof(acl_entry.sip_ipv6));
			memcpy(acl_entry.dipStart_ipv6, &(pEntry->dipStart.ipv6), sizeof(acl_entry.dipStart_ipv6));
			memcpy(acl_entry.dipEnd_ipv6, &(pEntry->dipEnd.ipv6), sizeof(acl_entry.dipEnd_ipv6));
		}
		if(index < 0)
		{
			ret = mib_chain_add(MIB_OMCI_DM_MCAST_ACL_TBL, &acl_entry);
			if(ret == 0)
			{
				DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_ACL_TBL add chain fail.\n", __FUNCTION__, __LINE__);
			}
			else if(ret == -1)
			{
				DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_ACL_TBL Full.\n", __FUNCTION__, __LINE__);
			}
		}
		else
		{
			if(mib_chain_update(MIB_OMCI_DM_MCAST_ACL_TBL, &acl_entry, index) == 0)
			{
				DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_ACL_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}
		}
	}
#endif
}

unsigned int macst_cfg_parser(va_list argp)
{
	omci_dm_mcast_port_Info_t *pPortInfo = NULL;
	omci_dm_mcast_prof_t *pMcastProfVal = NULL;
	omci_dm_mcast_acl_entry_t *pMcastAclEntry = NULL;
	omci_dm_mcast_ipv4_active_group_table_t *pIpv4GroupTbl = NULL;
#if !defined(CONFIG_OPENWRT_SDK)
	MIB_OMCI_DM_MCAST_PROFILE_ENTRY_T profile_entry = {0};
	MIB_OMCI_DM_MCAST_PORT_ENTRY_T port_entry = {0};
	int index = 0, mib_ret = -1;
	omci_dm_mcast_cmd_t mcast_cmd_id = va_arg(argp, omci_dm_mcast_cmd_t);
	void *omci_dm_mcast_struct = va_arg(argp, void *);
	char cmd[128] = {0}, *force_trap = NULL;
	va_end(argp);
	switch (mcast_cmd_id)
	{
		case OMCI_DM_MCAST_CMD_RESET_ALL:
			DBG_LOG("TR247_MC_RESET_ALL\n");
			if (rtk_tr247_multicast_apply(TR247_MC_RESET_ALL, 0, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_PROFILE_PER_PORT_ADD fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_PROFILE_PER_PORT_ADD:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;

			DBG_LOG("TR247_MC_PORT_ADD: profileId = %u, portId = %u\n", pPortInfo->profileId, pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_PORT_ADD, pPortInfo->profileId, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_PROFILE_PER_PORT_ADD fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_PROFILE_PER_PORT_DEL:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;

			DBG_LOG("TR247_MC_PORT_DEL: profileId = %u, portId = %u\n", pPortInfo->profileId, pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_PORT_DEL, pPortInfo->profileId, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_PROFILE_PER_PORT_DEL fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_PROFILE_ADD:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;

			DBG_LOG("TR247_MC_PROFILE_ADD: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_PROFILE_ADD, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_PROFILE_ADD fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_PROFILE_DEL:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;

			DBG_LOG("TR247_MC_PROFILE_DEL: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_PROFILE_DEL, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_PROFILE_DEL fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_SNOOP_ENABLE_SET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			port_entry.SnoopingEnable = pPortInfo->SnoopingEnable;
			if (index != -1)
			{
				if (mib_chain_update(MIB_OMCI_DM_MCAST_PORT_TBL, &port_entry, index) == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL update chain fail.\n", __FUNCTION__, __LINE__);
				}
			}
			else
			{
				mib_ret = multicast_new_port_create(port_entry, pPortInfo->portId);
				if (mib_ret == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Add chain record.\n", __func__, __LINE__);
				}
				else if (mib_ret == -1)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Full.\n", __func__, __LINE__);
				}
			}

			DBG_LOG("TR247_MC_SNOOP_ENABLE_SET: portId = %u\n", pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_SNOOP_ENABLE_SET, 0, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_SNOOP_ENABLE_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		/*ME-309*/
		case OMCI_DM_MCAST_CMD_IGMP_VERSION_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.IGMPVersion = pMcastProfVal->IGMPVersion;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_IGMP_VERSION_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_IGMP_VERSION_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_IGMP_VERSION_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_IGMP_FUNCTION_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.IGMPFun = pMcastProfVal->IGMPFun;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_IGMP_FUNCTION_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_IGMP_FUNCTION_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_IGMP_FUNCTION_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_FAST_LEAVE_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.ImmediateLeave = pMcastProfVal->ImmediateLeave;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_FAST_LEAVE_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_FAST_LEAVE_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_FAST_LEAVE_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_US_IGMP_RATE_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.UsIGMPRate = pMcastProfVal->UsIGMPRate;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_US_IGMP_RATE_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_US_IGMP_RATE_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_US_IGMP_RATE_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_DYNAMIC_ACL_SET:
			pMcastAclEntry = (omci_dm_mcast_acl_entry_t *)omci_dm_mcast_struct;
			set_mcast_acl_entry(pMcastAclEntry, 1);

			DBG_LOG("TR247_MC_DYNAMIC_ACL_SET: profileId = %u, aclTableEntryId = %u\n", pMcastAclEntry->profileId, pMcastAclEntry->aclTableEntryId);
			if (rtk_tr247_multicast_apply(TR247_MC_DYNAMIC_ACL_SET, pMcastAclEntry->profileId, 0, pMcastAclEntry->aclTableEntryId) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_DYNAMIC_ACL_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_DYNAMIC_ACL_DEL:
			pMcastAclEntry = (omci_dm_mcast_acl_entry_t *)omci_dm_mcast_struct;

			DBG_LOG("TR247_MC_DYNAMIC_ACL_DEL: profileId = %u, aclTableEntryId = %u\n", pMcastAclEntry->profileId, pMcastAclEntry->aclTableEntryId);
			if (rtk_tr247_multicast_apply(TR247_MC_DYNAMIC_ACL_DEL, pMcastAclEntry->profileId, 0, pMcastAclEntry->aclTableEntryId) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_DYNAMIC_ACL_DEL fail\n", __FUNCTION__, __LINE__);
			}
			set_mcast_acl_entry(pMcastAclEntry, 0);
			break;
		case OMCI_DM_MCAST_CMD_STATIC_ACL_SET:
			DBG_LOG("TR247_MC_STATIC_ACL_SET\n");
			break;
		case OMCI_DM_MCAST_CMD_STATIC_ACL_DEL:
			DBG_LOG("TR247_MC_STATIC_ACL_DEL\n");
			break;
		case OMCI_DM_MCAST_CMD_ROBUSTNESS_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			if (pMcastProfVal->robustness == 0)
			{
				profile_entry.robustness = 2;
			}
			else
			{
				profile_entry.robustness = pMcastProfVal->robustness;
			}
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_ROBUSTNESS_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_ROBUSTNESS_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_ROBUSTNESS_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_QUERIER_IPADDR_SET:
			DBG_LOG("TR247_MC_QUERIER_IPADDR_SET\n");
			break;
		case OMCI_DM_MCAST_CMD_QUERY_INTERVAL_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.queryIntval = pMcastProfVal->queryIntval;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_QUERY_INTERVAL_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_QUERY_INTERVAL_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_QUERY_INTERVAL_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_QUERY_MAX_RESPONSE_TIME_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.queryMaxRspTime = pMcastProfVal->queryMaxRspTime;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_QUERY_MAX_RESPONSE_TIME_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_QUERY_MAX_RESPONSE_TIME_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_QUERY_MAX_RESPONSE_TIME_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_LAST_MBR_QUERY_INTERVAL_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.lastMbrQueryIntval = pMcastProfVal->lastMbrQueryIntval;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_LAST_MBR_QUERY_INTERVAL_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_LAST_MBR_QUERY_INTERVAL_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_LAST_MBR_QUERY_INTERVAL_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_UNAUTHORIZED_JOIN_BEHAVIOR_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.unAuthJoinRqtBhvr = pMcastProfVal->unAuthJoinRqtBhvr;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_UNAUTHORIZED_JOIN_BEHAVIOR_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_UNAUTHORIZED_JOIN_BEHAVIOR_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_UNAUTHORIZED_JOIN_BEHAVIOR_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_US_IGMP_TAG_INFO_SET:
			pMcastProfVal = (omci_dm_mcast_prof_t *)omci_dm_mcast_struct;
			get_mcast_profile_by_id(pMcastProfVal->profileId, &profile_entry, &index);
			profile_entry.usIgmpTagCtrl = pMcastProfVal->usIgmpTagCtrl;
			profile_entry.usIgmpVlan = pMcastProfVal->usIgmpTci & 0xfff;
			profile_entry.usIgmpVprio = (pMcastProfVal->usIgmpTci >> 13)+1;
			if (mib_chain_update(MIB_OMCI_DM_MCAST_PROFILE_TBL, &profile_entry, index) == 0)
			{
				printf("%s %d: Error! MIB_OMCI_DM_MCAST_PROFILE_TBL update chain fail.\n", __FUNCTION__, __LINE__);
			}

			DBG_LOG("TR247_MC_US_IGMP_TAG_INFO_SET: profileId = %u\n", pMcastProfVal->profileId);
			if (rtk_tr247_multicast_apply(TR247_MC_US_IGMP_TAG_INFO_SET, pMcastProfVal->profileId, 0, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_US_IGMP_TAG_INFO_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_FORCE_TRAP_SET:
			force_trap = (char *)omci_dm_mcast_struct;
			if(*force_trap)
			{
				snprintf(cmd, sizeof(cmd), "echo DEVIFNAME %s SNOOPING_DISABLE 1 > proc/igmp/ctrl/igmpConfig",ALIASNAME_NAS0);
				va_cmd("/bin/sh", 2, 1, "-c", cmd);
			}
			break;
		/*ME-310*/
		case OMCI_DM_MCAST_CMD_MAX_GRP_NUM_SET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			port_entry.portMaxGrpNum = pPortInfo->portMaxGrpNum;
			if (index != -1)
			{
				if (mib_chain_update(MIB_OMCI_DM_MCAST_PORT_TBL, &port_entry, index) == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL update chain fail.\n", __FUNCTION__, __LINE__);
				}
			}
			else
			{
				mib_ret = multicast_new_port_create(port_entry, pPortInfo->portId);
				if (mib_ret == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Add chain record.\n", __func__, __LINE__);
				}
				else if (mib_ret == -1)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Full.\n", __func__, __LINE__);
				}
			}

			DBG_LOG("TR247_MC_MAX_GRP_NUM_SET: portId = %u\n", pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_MAX_GRP_NUM_SET, 0, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_MAX_GRP_NUM_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_MAX_BW_SET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			port_entry.portMaxBw = pPortInfo->portMaxBw;
			if (index != -1)
			{
				if (mib_chain_update(MIB_OMCI_DM_MCAST_PORT_TBL, &port_entry, index) == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL update chain fail.\n", __FUNCTION__, __LINE__);
				}
			}
			else
			{
				mib_ret = multicast_new_port_create(port_entry, pPortInfo->portId);
				if (mib_ret == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Add chain record.\n", __func__, __LINE__);
				}
				else if (mib_ret == -1)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Full.\n", __func__, __LINE__);
				}
			}

			DBG_LOG("TR247_MC_MAX_BW_SET: portId = %u\n", pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_MAX_BW_SET, 0, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_MAX_BW_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		case OMCI_DM_MCAST_CMD_BW_ENFORCE_SET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			port_entry.bwEnforceB = pPortInfo->bwEnforceB;
			if (index != -1)
			{
				if (mib_chain_update(MIB_OMCI_DM_MCAST_PORT_TBL, &port_entry, index) == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL update chain fail.\n", __FUNCTION__, __LINE__);
				}
			}
			else
			{
				mib_ret = multicast_new_port_create(port_entry, pPortInfo->portId);
				if (mib_ret == 0)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Add chain record.\n", __func__, __LINE__);
				}
				else if (mib_ret == -1)
				{
					DBG_LOG("%s %d: Error! MIB_OMCI_DM_MCAST_PORT_TBL Full.\n", __func__, __LINE__);
				}
			}

			DBG_LOG("TR247_MC_BW_ENFORCE_SET: portId = %u\n", pPortInfo->portId);
			if (rtk_tr247_multicast_apply(TR247_MC_BW_ENFORCE_SET, 0, pPortInfo->portId, 0) == -1)
			{
				DBG_LOG("%s %d: Apply OMCI_DM_MCAST_CMD_BW_ENFORCE_SET fail\n", __FUNCTION__, __LINE__);
			}
			break;
		/*ME-311*/
		case OMCI_DM_MCAST_CMD_CURRENT_BW_GET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			if (index == -1)
			{
				DBG_LOG("%s %d: Error! OMCI_DM_MCAST_CMD_CURRENT_BW_GET there is no port info.\n", __FUNCTION__, __LINE__);
			}
			else
			{
				pPortInfo->currBw = rtk_tr142_igmpHook_devStatistic_get(mcast_cmd_id, port_entry.portId, (char *)port_entry.ifName);
			}
			return FAL_OK;
			DBG_LOG("TR247_MC_CURRENT_BW_GET: portId = %u\n", pPortInfo->portId);
			break;
		case OMCI_DM_MCAST_CMD_JOIN_MSG_COUNT_GET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			if (index == -1)
			{
				DBG_LOG("%s %d: Error! OMCI_DM_MCAST_CMD_CURRENT_BW_GET there is no port info.\n", __FUNCTION__, __LINE__);
			}
			else
			{
				pPortInfo->joinCount= rtk_tr142_igmpHook_devStatistic_get(mcast_cmd_id, port_entry.portId, (char *)port_entry.ifName);
			}
			DBG_LOG("TR247_MC_JOIN_MSG_COUNT_GET: portId = %u, joinCount = %u\n", pPortInfo->portId, pPortInfo->joinCount);
			return FAL_OK;
			break;
		case OMCI_DM_MCAST_CMD_BW_EXCEEDED_COUNT_GET:
			pPortInfo = (omci_dm_mcast_port_Info_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pPortInfo->portId, &port_entry, &index);
			if (index == -1)
			{
				DBG_LOG("%s %d: Error! OMCI_DM_MCAST_CMD_CURRENT_BW_GET there is no port info.\n", __FUNCTION__, __LINE__);
			}
			else
			{
				pPortInfo->bwExcdCount= rtk_tr142_igmpHook_devStatistic_get(mcast_cmd_id, port_entry.portId, (char *)port_entry.ifName);
			}
			DBG_LOG("TR247_MC_BW_EXCEEDED_COUNT_GET: portId = %u, bwExcdCount = %u\n", pPortInfo->portId, pPortInfo->bwExcdCount);
			return FAL_OK;
			break;
		case OMCI_DM_MCAST_CMD_IPV4_ACTIVE_GROUP_GET:
			pIpv4GroupTbl = (omci_dm_mcast_ipv4_active_group_table_t *)omci_dm_mcast_struct;
			get_mcast_port_Info_by_id(pIpv4GroupTbl->portId, &port_entry, &index);
			if (index == -1)
			{
				DBG_LOG("%s %d: Error! OMCI_DM_MCAST_CMD_IPV4_ACTIVE_GROUP_GET there is no port info.\n", __FUNCTION__, __LINE__);
			}
			else
			{
				if(pIpv4GroupTbl->cmd == MCAST_GET_GROUP_TBL_CMD_START)
				{
					reset_ipv4_active_group();
					int total = 0, i = 0;
					MIB_L2BRIDGE_GROUP_T entry = {0};
					char br_interface[16] = {0};
					total = mib_chain_total(MIB_L2BRIDGING_BRIDGE_GROUP_TBL);
					for (i = 0; i < total; i++)
					{
						if (!mib_chain_get(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, i, (void *)&entry))
							continue;

						if(entry.omci_configured == 0 && entry.enable)
						{
							sprintf(br_interface, "br%d", entry.groupnum);
							printf("%s:%d %s\n",__FUNCTION__,__LINE__,br_interface);
							ipv4_active_group_get(pIpv4GroupTbl, br_interface);
						}
					}
					pIpv4GroupTbl->activeGrpCnt = flowCnt;
					return FAL_OK;
				}
				else if(pIpv4GroupTbl->cmd == MCAST_GET_GROUP_TBL_CMD_GET)
				{
					omci_dm_mcast_ipv4_active_group_entry_t *current_pentry =  (omci_dm_mcast_ipv4_active_group_entry_t *)pIpv4GroupTbl->pEntry;
					for(index = 1;index<= pIpv4GroupTbl->entryCnt;index++)
					{
						current_pentry->sip = pIpv4_active_group->sourceAddr;
						current_pentry->dip = pIpv4_active_group->groupAddr;
						current_pentry->vid = pIpv4_active_group->vid;
						current_pentry->clientIp= pIpv4_active_group->curClient;
						current_pentry->elapseTime= pIpv4_active_group->curClientExistTimesSec;
						rtk_tr142_ipv4_active_group_tp pnode = pIpv4_active_group;
						pIpv4_active_group = pIpv4_active_group->next;
						current_pentry = pIpv4GroupTbl->pEntry+index;
						free(pnode);
					}
					return FAL_OK;
				}
			}
			DBG_LOG("TR247_MC_IPV4_ACTIVE_GROUP_GET\n");
			break;
		default:
			break;
	}
	return 0;
#endif
}
#endif

#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
void rtk_tr142_port_isolation_set()
{
#if defined(CONFIG_COMMON_RT_API) && !defined(CONFIG_OPENWRT_SDK)
	int logicport = 0, phyport = 0, searching_phyport = 0, i= 0, bridgeId = 0;
	MIB_CE_SW_PORT_T sw_port_entry = {0}, searching_entry = {0};
	rt_portmask_t portmask;
	rt_portmask_t extPortmask;
	int tr142_customer_flag=0;
	int bridgeEntryIdx = 0;
	MIB_L2BRIDGE_GROUP_T bridgeEntry = {0};
	
	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));

	for(logicport = 0 ; logicport < ELANVIF_NUM ; logicport++)
	{
		if (mib_chain_get(MIB_SW_PORT_TBL, logicport, &sw_port_entry))
		{
			phyport = rtk_port_get_lan_phyID(logicport);
			if(phyport != -1)
			{
				rt_port_isolationEntry_get(0,phyport,&portmask,&extPortmask);
				if(sw_port_entry.omci_uni_portType == OMCI_PORT_TYPE_PPTP)
				{
					portmask.bits[0] = 0;
					for(bridgeId = 1; bridgeId<OMCI_DM_MAX_BRIDGE_NUM ; bridgeId++)
					{
						if((sw_port_entry.omci_uni_bridgeIdmask)&(bridgeId<<i))
						{
							bridgeEntryIdx = rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(bridgeId, &bridgeEntry);
							/* Below is non-isolation bit, so we won't open TR142_CUSTOMER_FLAG_ISOLATION_PER_PORT and isolation should disable. */
							if (!(tr142_customer_flag & TR142_CUSTOMER_FLAG_ISOLATION_PER_PORT) && (bridgeEntryIdx >= 0 && !bridgeEntry.isolation_enable))
							{
								for (i=0 ; i< ELANVIF_NUM ; i++)
								{
									if (mib_chain_get(MIB_SW_PORT_TBL, i, &searching_entry))
									{
										if(((bridgeId)&(searching_entry.omci_uni_bridgeIdmask)) && (logicport != i))
										{
											searching_phyport = rtk_port_get_lan_phyID(i);
											if(searching_phyport != -1)
											{
												portmask.bits[0] |= 1<<searching_phyport;
											}
										}
									}
								}
							}
						}
					}
				}
				else if(sw_port_entry.omci_uni_portType == OMCI_PORT_TYPE_VEIP)
				{
					portmask.bits[0] = 0;
					for (i=0 ; i< ELANVIF_NUM ; i++)
					{
						if (mib_chain_get(MIB_SW_PORT_TBL, i, &searching_entry))
						{
							if(searching_entry.omci_uni_portType == OMCI_PORT_TYPE_VEIP && (logicport != i))
							{
								searching_phyport = rtk_port_get_lan_phyID(i);
								if(searching_phyport != -1)
								{
									portmask.bits[0] |= 1<<searching_phyport;
								}
							}
						}
					}
				}
				portmask.bits[0] |= (rtk_port_get_wan_phyMask()+rtk_port_get_cpu_phyMask());
				rt_port_isolationEntry_set(0,phyport,&portmask,&extPortmask);
			}
		}
	}
#endif
}

void rtk_tr142_flow_mode_set(void)
{
	int logicport = 0, phyport = 0, cur_flow_mode = 0;
	unsigned int cur_pptp_port_mask = 0, l2vpn_port_mask = 0;
	unsigned char flow_mode = 0;
	char cmd[128] = {0};
	FILE *fp = NULL;
	MIB_CE_SW_PORT_T sw_port_entry = {0};

	cur_pptp_port_mask = 0;
	for (logicport = 0; logicport < ELANVIF_NUM; logicport++)
	{
		if (mib_chain_get(MIB_SW_PORT_TBL, logicport, &sw_port_entry))
		{
			phyport = rtk_port_get_lan_phyID(logicport);
			if(phyport != -1)
			{
				if (logicport == 0 || logicport == 1)//LAN1 and LAN2
				{
					l2vpn_port_mask |= (1 << phyport);
				}

				if (sw_port_entry.omci_uni_portType == OMCI_PORT_TYPE_PPTP)
				{
					cur_pptp_port_mask |= (1 << phyport);
				}
			}
		}
	}

	mib_get_s(MIB_FLOW_MODE, (void *)&flow_mode, sizeof(flow_mode));
	cur_flow_mode = flow_mode;

	snprintf(cmd, sizeof(cmd), "cat /proc/fc/ctrl/flow_mode");
	fp = popen(cmd, "r");
	if (fp != NULL)
	{
		memset(cmd, 0, sizeof(cmd));
		if (fgets(cmd, sizeof(cmd), fp) != 0)
		{
			char *p = NULL;
			p = strchr(cmd, '\n');
			if (p) *p = '\0';
			if ((p = strstr(cmd, "Current FB Mode: ")))
			{
				p += strlen("Current FB Mode: ");
				if (p)
				{
					cur_flow_mode = atoi(p);
				}
			}
		}
		pclose(fp);
	}

	if (cur_pptp_port_mask == l2vpn_port_mask)
	{
		if (cur_flow_mode != 0)
		{
			snprintf(cmd, sizeof(cmd), "echo %d > /proc/fc/ctrl/flow_mode", 0);
			va_cmd("/bin/sh", 2, 1, "-c", cmd);
		}
	}
	else
	{
		if (cur_flow_mode != flow_mode)
		{
			snprintf(cmd, sizeof(cmd), "echo %d > /proc/fc/ctrl/flow_mode", flow_mode);
			va_cmd("/bin/sh", 2, 1, "-c", cmd);
		}
	}

	return;
}

unsigned int rtk_tr142_port_type_cfg_set(int port, omci_port_type_t portType, int bridgeIdmask)
{
	//bridgeId = -1 is br0
	int learning_limit = 0, current_learning_limit = 0, org_bridge_id_mask = 0;
	DBG_LOG("(%s) port = %d, portType = %d, bridgeIdmask = %d\n", __FUNCTION__, port, portType, bridgeIdmask);
	int is_change = 0, tr142_customer_flag = 0;
	mib_get_s(MIB_TR142_CUSTOMER_FLAG, &tr142_customer_flag, sizeof(tr142_customer_flag));

#if !defined(CONFIG_OPENWRT_SDK)
	unsigned char ifName[16] = {0};
	MIB_CE_SW_PORT_T sw_port_entry = {0};
	int sw_port_entry_id = 0;
	sw_port_entry_id = rtk_if_name_get_by_lan_phyID(port, ifName);
	if (sw_port_entry_id >= 0)
	{
		if (mib_chain_get(MIB_SW_PORT_TBL, sw_port_entry_id, &sw_port_entry))
		{
			learning_limit = sw_port_entry.omci_uni_learning_limit;
			org_bridge_id_mask = sw_port_entry.omci_uni_bridgeIdmask;
			
			if (sw_port_entry.omci_uni_portType != portType)
			{
				sw_port_entry.omci_uni_portType = portType;
				is_change = 1;
			}

			if (sw_port_entry.omci_uni_bridgeIdmask != bridgeIdmask)
			{
				sw_port_entry.omci_uni_bridgeIdmask = bridgeIdmask;
				is_change = 1;
			}

			if (is_change)
			{
				mib_chain_update(MIB_SW_PORT_TBL, (void *)&sw_port_entry, sw_port_entry_id);
				DBG_LOG("(%s) SW_PORT_TBL.%d, portType = %d, bridgeIdmask = %d\n", __FUNCTION__, sw_port_entry_id, sw_port_entry.omci_uni_portType, sw_port_entry.omci_uni_bridgeIdmask);
			}
		}
	}
#endif

	if(is_change)
	{
		rtk_tr142_port_link_down(port);
	}

#if defined(CONFIG_COMMON_RT_API)
	if(!(tr142_customer_flag & TR142_CUSTOMER_FLAG_L2RULE_TYPE_SMUX_ONLY))
	{
		rt_port_uniType_t current_uniType = RT_PORT_UNI_TYPE_VEIP;
		rt_port_uniType_t uniType = RT_PORT_UNI_TYPE_VEIP;
		if (portType == OMCI_PORT_TYPE_PPTP)
		{
			uniType = RT_PORT_UNI_TYPE_PPTP;
		}

		rt_port_uniType_get(port, &current_uniType);

		if (uniType != current_uniType)
		{
			rt_port_uniType_set(port, uniType);

			/* update port learning limit */
			rt_l2_portLimitLearningCnt_get(port, &current_learning_limit);
			DBG_LOG("(%s) current_learning_limit = %d\n", __FUNCTION__, current_learning_limit);

			if (portType == OMCI_PORT_TYPE_PPTP)
			{
				rt_l2_portLimitLearningCnt_set(port, learning_limit);
			}
			else if (portType == OMCI_PORT_TYPE_VEIP)
			{
				if (current_learning_limit != (-1))
				{
					rt_l2_portLimitLearningCnt_set(port, (-1));
				}
			}
		}
	}
#endif

	if(is_change)
	{
		if (portType == OMCI_PORT_TYPE_PPTP){
			rtk_tr142_set_LAN_l2_rule(port, org_bridge_id_mask);
		}
		else{
			rtk_tr142_reset_LAN_l2_rule(port, org_bridge_id_mask);
		}
		
		rtk_tr142_port_isolation_set();
		
#ifdef CONFIG_USER_IGMPTR247
		if(rtk_tr247_multicast_apply(TR247_MC_PORT_REAPPLY, 0, port ,0) == -1)
		{
			DBG_LOG("(%s) Apply TR247_MC_PORT_REAPPLY fail\n", __FUNCTION__);
		}
#endif

#if defined(CONFIG_00R0)
		rtk_tr142_flow_mode_set();
#endif

		rtk_tr142_port_link_up(port);
	}
	return 0;
}

unsigned int port_type_cfg_parser(va_list argp)
{
	int port = va_arg(argp, int);
	omci_port_type_t portType = va_arg(argp, omci_port_type_t);
	int bridgeIdmask = va_arg(argp, int);
	va_end(argp);

	return rtk_tr142_port_type_cfg_set(port, portType, bridgeIdmask);
}

int rtk_tr142_add_l2_PPTP_bridge_isolation(MIB_L2BRIDGE_GROUP_Tp pBridgeEntry, int omci_bridgeId, int isolation_enable)
{
	int bridgeEntryIdx = 0;
	MIB_L2BRIDGE_GROUP_Tp pEntry = pBridgeEntry;

	pEntry->isolation_enable = isolation_enable;
	if((bridgeEntryIdx = rtk_tr142_add_l2_PPTP_bridge(pEntry, omci_bridgeId)) < 0)
	{
		DBG_LOG("Fail to add L2 bridge isolation, bridgeId = %d\n", omci_bridgeId);
		return 0;
	}
	return bridgeEntryIdx;
}


/* Create and set bridge group and decide if group should isolate its members */
int rtk_tr142_isolation_group_cfg_set(int bridgeId, int isolation_enable)
{
	int bridgeEntryIdx = -1;
	MIB_L2BRIDGE_GROUP_T bridgeEntry = {0};
	MIB_CE_ATM_VC_T wanEntry = {0};

	DBG_LOG("bridgeId = %d, isolation_enable = %d!\n", bridgeId, isolation_enable);
	bridgeEntryIdx = rtk_tr142_get_l2_PPTP_bridge_by_bridgeId(bridgeId, &bridgeEntry);
	if (bridgeEntryIdx < 0)
	{
		if ((bridgeEntryIdx = rtk_tr142_add_l2_PPTP_bridge_isolation(&bridgeEntry, bridgeId, isolation_enable)) < 0)
		{
			DBG_LOG("Cannot create L2 bridge for bridgeId (%d)\n", bridgeId);
			return 0;
		}
		/* We still need add PPTP WAN to avoid we don't have nas0_X because of ME's order with rtk_tr142_port_type_cfg_set() */
		rtk_tr142_add_l2_PPTP_WAN(bridgeEntry.groupnum, &wanEntry, 0);
	}
	else if (bridgeEntryIdx > 0) // bridgeEntry has been exist
	{
		bridgeEntry.isolation_enable = isolation_enable;
		mib_chain_update(MIB_L2BRIDGING_BRIDGE_GROUP_TBL, (void *)&bridgeEntry, bridgeEntryIdx);
		// Should update MIB chain info before set isolation rule
		rtk_layer2bridging_set_group_isolation_firewall_rule(bridgeEntry.groupnum, 1);
	}

	return 0;
}

unsigned int isolation_group_cfg_parser(va_list argp)
{
	int bridgeId = va_arg(argp, int);
	int bridge_enable = va_arg(argp, int);
	int isolation_enable = 0;

	va_end(argp);

	/* Bridge enable means don't isolate members in this group. */
	if (bridge_enable)
		isolation_enable = 0;
	else
		isolation_enable = 1;

	return rtk_tr142_isolation_group_cfg_set(bridgeId, isolation_enable);
}

unsigned int rtk_tr142_port_mac_learning_limit_cfg_set(int port, int learning_limit)
{
	omci_port_type_t portType = OMCI_PORT_TYPE_VEIP;
	DBG_LOG("(%s) port = %d, learning_limit = %d\n", __FUNCTION__, port, learning_limit);

#if !defined(CONFIG_OPENWRT_SDK)
	unsigned char ifName[16] = {0};
	MIB_CE_SW_PORT_T sw_port_entry = {0};
	int sw_port_entry_id = 0;
	sw_port_entry_id = rtk_if_name_get_by_lan_phyID(port, ifName);
	if (sw_port_entry_id >= 0)
	{
		if (mib_chain_get(MIB_SW_PORT_TBL, sw_port_entry_id, &sw_port_entry))
		{
			if (sw_port_entry.omci_uni_learning_limit != learning_limit)
			{
				portType = sw_port_entry.omci_uni_portType;

				sw_port_entry.omci_uni_learning_limit = learning_limit;
				mib_chain_update(MIB_SW_PORT_TBL, (void *)&sw_port_entry, sw_port_entry_id);
			}
		}
	}
#endif

	if (portType == OMCI_PORT_TYPE_PPTP)
	{
		rt_l2_portLimitLearningCnt_set(port, learning_limit);
	}
	else if (portType == OMCI_PORT_TYPE_VEIP)
	{
		rt_l2_portLimitLearningCnt_set(port, (-1));
	}

	return 0;
}

unsigned int port_mac_learning_limit_cfg_parser(va_list argp)
{
	int port = va_arg(argp, int);
	int learning_limit = va_arg(argp, int);
	va_end(argp);

	return rtk_tr142_port_mac_learning_limit_cfg_set(port, learning_limit);
}

unsigned int rtk_tr142_port_max_frame_cfg_set(int port, int frame_size)
{
	char cmd_buff[64] = {0};
	int logPortId = -1;
	MIB_CE_SW_PORT_T sw_port_entry = {0};
	logPortId = rtk_if_name_get_by_lan_phyID(port, NULL);
	if(logPortId >= 0)
	{
		mib_chain_get(MIB_SW_PORT_TBL, logPortId, (void *)&sw_port_entry);
		sw_port_entry.omci_uni_mtu = frame_size;
		mib_chain_update(MIB_SW_PORT_TBL, (void *)&sw_port_entry, logPortId);
		sprintf(cmd_buff, "ifconfig %s mtu %d", ELANRIF[logPortId], frame_size);
		va_cmd("/bin/sh", 2, 1, "-c", cmd_buff);
		return 1;
	}
	return 0;
}

unsigned int port_max_frame_cfg_parser(va_list argp)
{
	int port = va_arg(argp, int);
	int frame_size = va_arg(argp, int);
	va_end(argp);

	return rtk_tr142_port_max_frame_cfg_set(port, frame_size);
}

int rtk_tr142_set_uni_port_type_to_driver(va_list argp)
{
	rtk_tr142_nlmsg_uni_port_type_ctrl_t *p_uni_port_type = va_arg(argp, rtk_tr142_nlmsg_uni_port_type_ctrl_t *);
	va_end(argp);
	DBG_LOG("(%s) uni_port_type = [%d, %d, %d, %d]\n", __FUNCTION__, p_uni_port_type->uni_port_type[0], p_uni_port_type->uni_port_type[1], p_uni_port_type->uni_port_type[2], p_uni_port_type->uni_port_type[3]);
#if !defined(CONFIG_OPENWRT_SDK)
	MIB_CE_SW_PORT_T portEntry;
#endif
	int i = 0, phy_port_id = (-1);

	for (i = 0; i < ELANVIF_NUM; i++)
	{
#if !defined(CONFIG_OPENWRT_SDK)
		if (!mib_chain_get(MIB_SW_PORT_TBL, i, &portEntry))
			continue;
		
		if (p_uni_port_type->uni_port_type[i] == OMCI_PORT_TYPE_PPTP && 
			portEntry.omci_uni_portType != OMCI_PORT_TYPE_VEIP)
		{
			continue;
		}
		else if (p_uni_port_type->uni_port_type[i] == OMCI_PORT_TYPE_VEIP && 
				((portEntry.omci_uni_portType != OMCI_PORT_TYPE_PPTP) || (portEntry.omci_uni_bridgeIdmask != -1)))
		{
			continue;
		}

		phy_port_id = rtk_port_get_lan_phyID(i);
#endif
		if (phy_port_id != (-1))
		{
			rtk_tr142_port_type_cfg_set(phy_port_id, p_uni_port_type->uni_port_type[i], -1);
			rtk_tr142_port_mac_learning_limit_cfg_set(phy_port_id, -1);
		}
	}

	return 0;
}
#endif

unsigned int feature_module_init(unsigned int moduleID)
{
	struct sigaction sa;

	sa.sa_handler = SIG_IGN;
	sa.sa_flags = 0;

	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGCHLD);

	sigaction(SIGCHLD, &sa, NULL);

	call_by_omci = 1;
	DBG_ERROR("== rtk_tr142.so is loaded ==\n");

	rtk_tr142_debug_log_set();

	if(feature_api_register(FEATURE_API_L3SVC_MGMT_CFG_SET, moduleID, &omci_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register OMCI feature API failed!\n");
	}
#ifdef CONFIG_USER_IGMPTR247
	if(feature_api_register(FEATURE_API_MCAST_RG_IGMP_SET, moduleID, &macst_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register MCAST SET feature API failed!\n");
	}
	if(feature_api_register(FEATURE_API_MCAST_RG_IGMP_GET, moduleID, &macst_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register MCAST GET feature API failed!\n");
	}
#endif
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	if(feature_api_register(FEATURE_API_PORT_TYPE_SET, moduleID, &port_type_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register PORT_TYPE_SET feature API failed!\n");
	}
	if(feature_api_register(FEATURE_API_PORT_MAC_LEARNING_LIMIT_SET, moduleID, &port_mac_learning_limit_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register PORT_MAC_LEARNING_LIMIT_SET feature API failed!\n");
	}
	if(feature_api_register(FEATURE_API_GROUP_PORT_BRIDGING_SET, moduleID, &isolation_group_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register ISOLATION_GROUPING_SET feature API failed!\n");
	}
	if(feature_api_register(FEATURE_API_PORT_MAX_FRAME_SET, moduleID, &port_max_frame_cfg_parser) != FAL_OK)
	{
		DBG_ERROR("Error: Register PORT_MAX_FRAME_SET feature API failed!\n");
	}
#endif

	pthread_t tid;
	char errStr[256];
	int ret = pipe(pipeFd);
	if(ret < 0){
		strerror_r(errno, errStr, sizeof(errStr));
		DBG_ERROR("Error: Create PIPE error %s!\n", errStr);
	}
	// Use thread to do configurations to avoid OLT timeout
	pthread_create(&tid, NULL, omci_cfg_set_thread, NULL);
	pthread_detach(tid);

    return FAL_OK;
}

#if defined(CONFIG_OPENWRT_SDK)
#include <sys/wait.h>
int do_cmd(const char *filename, char *argv[], int dowait)
{
	pid_t pid, wpid;
	int ret, status;
	sigset_t tmpset, origset;
	int i, max_fd;

	sigfillset(&tmpset);
	sigprocmask(SIG_BLOCK, &tmpset, &origset);
	pid = vfork();
	sigprocmask(SIG_SETMASK, &origset, NULL);

	if (pid == 0) {
		/* the child */
		if(!dowait){
			if (fork() == 0){
				/* grandchild process execv cmd */
				// Preventing file descriptor leaks to child processes
				max_fd = sysconf(_SC_OPEN_MAX);
				for (i=0; i<max_fd; i++) {
					if (i!=STDIN_FILENO && i!=STDOUT_FILENO && i!=STDERR_FILENO)
						close(i);
				}
	
				signal(SIGINT, SIG_IGN);
				argv[0] = (char *)filename;

				execv(filename, argv);

				DBG_ERROR("exec %s failed\n", filename);
				_exit(EXIT_FAILURE);
			}
			else{
				/* child process return immediately, so that grandchild's ppid will be come to 1(init process) */
				_exit(EXIT_SUCCESS);
			}
		}else{
			signal(SIGINT, SIG_IGN);
			argv[0] = (char *)filename;

			execv(filename, argv);
	
			DBG_ERROR("exec %s failed\n", filename);
			_exit(EXIT_FAILURE);
		}
	} else if (pid > 0) {
		if (!dowait)
			ret = 0;
		else {
			/* parent, wait till rc process dies before spawning */
			while ((wpid = waitpid(pid,&status,0)) != pid) {
				if (wpid == -1 && errno == ECHILD) {	/* see wait(2) manpage */
					break;
				}
			}

			ret = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
		}
	} else if (pid < 0) {
		DBG_ERROR("fork of %s failed\n", filename);
		ret = -1;
	}

	return ret;
}

int va_cmd(const char *cmd, int num, int dowait, ...) //return 0:OK, other:fail
{
	va_list ap;
	int k;
	char *s;
	char *argv[32];
	int status;

	va_start(ap, dowait);

	for (k=0; k<num; k++)
	{
		s = va_arg(ap, char *);
		argv[k+1] = s;
	}
	
	argv[k+1] = NULL;
	status = do_cmd(cmd, argv, dowait);
	va_end(ap);

	return status;
}
#endif

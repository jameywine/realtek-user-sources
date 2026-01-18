#ifndef __RTK_TR142_MODULE_H__
#define __RTK_TR142_MODULE_H__

#include <linux/init.h>
#include <linux/module.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/mutex.h>
#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/seq_file.h>
#include <linux/slab.h>
#include <linux/netlink.h>
#include <linux/skbuff.h>
#include <net/net_namespace.h>
#include <net/sock.h>
#if defined(CONFIG_COMMON_RT_API)
#include <rtk/rt/rt_gpon.h>
#include <rtk/rt/rt_cls.h>
#include <rtk/rt/rt_switch.h>
#include <rtk/rt/rt_qos.h>
#include "rt_misc_ext.h"
#endif

#include "rtk/rtk_tr142.h"

enum {
	TR142_LOG_MOD_NONE    = 0,
	TR142_LOG_MOD_QOS     = (1 << 0),
	TR142_LOG_MOD_MCAST   = (1 << 1),
	TR142_LOG_MOD_VEIP    = (1 << 2),
	TR142_LOG_MOD_WANINFO = (1 << 3),
	TR142_LOG_MOD_L2      = (1 << 4),
	TR142_LOG_MOD_ALL     = (TR142_LOG_MOD_QOS | TR142_LOG_MOD_MCAST | TR142_LOG_MOD_VEIP | TR142_LOG_MOD_WANINFO | TR142_LOG_MOD_L2)
};

enum {
	TR142_LOG_LEVEL_OFF = 0,
	TR142_LOG_LEVEL_ERROR,
	TR142_LOG_LEVEL_WARNING,
	TR142_LOG_LEVEL_INFO,
	TR142_LOG_LEVEL_DEBUG
};

enum {
	TR142_ACTION_DELETE = 0,
	TR142_ACTION_ADD = 1,
	TR142_ACTION_UPDATE = 2
};

enum {
	TR142_RULE_DIRECTION_DS = 0,
	TR142_RULE_DIRECTION_US
};

enum {
	TR142_NL_ACTION_NONE = 0,
	TR142_NL_ACTION_CARRIER_ON = 1,
	TR142_NL_ACTION_CARRIER_OFF = 2
};

enum {
	TR142_RULE_TYPE_SMUX = (1 << 0),
	TR142_RULE_TYPE_CF   = (1 << 1),
	TR142_RULE_TYPE_ALL  = (TR142_RULE_TYPE_SMUX | TR142_RULE_TYPE_CF)
};

typedef struct {
	unsigned int log_module;
	unsigned int log_level;
	unsigned char device_type;
	unsigned char tr247_set_rule_for_unmatched_veip;
	unsigned char tr247_rule_type_for_unmatched_veip;
	unsigned char rule_type_for_pptp;
	unsigned char specific_rule_for_unmatched_veip;
	unsigned int send_success;
	unsigned int send_fail;
	unsigned int resend_success;
	unsigned int resend_max;
	unsigned int resend_loop_max;
	unsigned int no_skb;
	unsigned int no_mem;
	unsigned char ds_ignore_pbit;
} rtk_tr142_control_t;

extern rtk_tr142_control_t g_rtk_tr142_ctrl;
extern struct mutex update_waninfo_lock;

typedef struct
{
	unsigned int ifIndex;
	struct list_head list;
} rtk_tr142_ifIndex_list_t;

typedef struct
{
	unsigned int connectionId;
	struct list_head ifIndex_list;
	unsigned char specific_rule;
	unsigned int valid_queue_num;
	omci_dm_flow_config_t flow_qos_config[WAN_PONMAC_QUEUE_MAX];
	rtk_tr142_vlan_rule_t vlan_rule;
	struct list_head list;
} rtk_tr142_connection_list_t;
extern rtk_tr142_connection_list_t g_rtk_tr142_connection_list;

int rtk_tr142_nl_send_msg(rtk_tr142_nlmsg_cmd_t cmd, void *msg_data);

#define TR142_LOG(module, level, fmt, arg...) \
    do { if ((g_rtk_tr142_ctrl.log_module & module) && \
		(g_rtk_tr142_ctrl.log_level >= level)) { printk(fmt, ##arg); } } while (0);

/***** rtk_tr142_veip *****/
typedef struct
{
	omci_dm_veip_info_t veip_info;
	unsigned char is_match_waninfo;
	unsigned char isRuleCfg;
	struct list_head list;
} rtk_tr142_veipinfo_list_t;
extern rtk_tr142_veipinfo_list_t g_rtk_tr142_veipinfo;

typedef struct
{
	omci_dm_l2_info_t l2_info;
	struct list_head list;
} rtk_tr142_l2info_list_t;
extern rtk_tr142_l2info_list_t g_rtk_tr142_l2info;

typedef struct
{
	omci_dm_ds_bc_mc_info_t mc_bc_info;
	struct list_head list;
} rtk_tr142_mc_bcinfo_list_t;
extern rtk_tr142_mc_bcinfo_list_t g_rtk_tr142_mc_bcinfo;

int rtk_tr142_veip_rule_match(omci_dm_veip_info_t *pVeipInfo, int vid, int pri, int type, unsigned char omci_configured, int omci_if_id);
int rtk_tr142_veip_info_set(omci_dm_veip_info_t *pVeipInfo);
int rtk_tr142_veip_info_del(unsigned int connectionId);
int rtk_tr142_veip_info_free(void);
int rtk_tr142_veip_cls_rule_set(rtk_tr142_veipinfo_list_t *veipinfo_node, int action);
int rtk_tr142_apply_tr247_set_rule_for_unmatched_veip(unsigned char enable);
unsigned int rtk_tr142_veip_get_transparent_ifIndex(void);
rtk_tr142_veipinfo_list_t *rtk_tr142_veip_entry_get(unsigned int connectionId);
rtk_tr142_ifIndex_list_t *rtk_tr142_ifIndex_entry_get(struct list_head *pHead, unsigned int ifIndex);
rtk_tr142_connection_list_t *rtk_tr142_connection_entry_get(unsigned int connectionId);
rtk_tr142_connection_list_t *rtk_tr142_connection_entry_get_by_ifIndex(unsigned int ifIndex);
int rtk_tr142_connection_list_free(void);
int rtk_tr142_connection_set_flow_id_by_connectionId(int connectionId, unsigned int ifIndex, int action);
unsigned int rtk_tr142_connection_get_flow_num_by_ifIndex(unsigned int ifIndex);
int rtk_tr142_set_interface_carrier_by_ifIndex(unsigned int ifIndex, unsigned char action);

int rtk_tr142_l2_info_set(omci_dm_l2_info_t *pL2Info);
int rtk_tr142_l2_info_del(unsigned int connectionId);
int rtk_tr142_l2_info_free(void);

unsigned int rtk_tr142_mc_bc_rule_count(void);
int rtk_tr142_mc_bc_info_set(omci_dm_ds_bc_mc_info_t *pMCASTInfo);
int rtk_tr142_mc_bc_info_del(unsigned int connectionId);
int rtk_tr142_mc_bc_info_free(void);
int rtk_tr142_mc_bc_rule_update_by_waninfo(unsigned int ifIndex, int action, int vid, int pri, int type, int mvid);

int rtk_tr142_cls_rule_add(unsigned int connectionId, unsigned int flowId, unsigned int ingressportmask, int direction, int dsPriAct, unsigned int dsPri, omci_dm_filter_rule_t filter_rule, omci_pon_wan_vlan_action_t outerTagAct, omci_pon_wan_vlan_action_t innerTagAct, unsigned int rulePriority);
int rtk_tr142_cls_rule_delete(unsigned int connectionId);
int rtk_tr142_count_rule_tagging_weight(omci_dm_filter_rule_t filter_rule);
int rtk_tr142_qos_dscp2pbit_set(omci_dm_qos_dscp2pbit_t *pDscp2PbitTable);
int rtk_tr142_vlanGroupMacLimit_add(unsigned int portId, int limiter, int *vlanGroupId);
int rtk_tr142_vlanGroupMacLimit_set(int vlanGroupId, int vid, int limiter);
int rtk_tr142_vlanGroupMacLimit_del(int vlanGroupId, int vid);


/***** rtk_tr142_waninfo *****/
typedef struct {
	unsigned int ifIndex;
	int vid; // (FILTER_VID) 0 ~ 4095, -1: disable
	int pri; // (FILTER_PRI) 0 ~ 7, -1: disable
	int type; // (FILTER_ETHERTYPE) -1: disable
	int mvid; // (FILTER_MVID) 0 ~ 4095, -1: disable
	unsigned char isRuleCfg;
	unsigned char omci_configured;
	int omci_if_id;
	struct list_head list;
} rtk_tr142_waninfo_list_t;
extern rtk_tr142_waninfo_list_t g_rtk_tr142_waninfo;

rtk_tr142_waninfo_list_t *rtk_tr142_waninfo_entry_get(unsigned int ifIndex);
int rtk_tr142_waninfo_update(unsigned int ifIndex, int action, int vid, int pri, int type, int mvid, unsigned char omci_configured, int omci_if_id);
int rtk_tr142_waninfo_free(void);

/***** rtk_tr142_qos *****/
#if defined(CONFIG_RTL9600_SERIES)
#define TR142_QUEUE_UNLIMITED_RATE 131071 //1G
#elif defined(CONFIG_COMMON_RT_API)
#define TR142_QUEUE_UNLIMITED_RATE RT_GPON_PON_QUEUE_PIR_UNLIMITED
#else
#define TR142_QUEUE_UNLIMITED_RATE 262143 //2.5G
#endif

#if defined(CONFIG_COMMON_RT_API)
#define TR142_QUEUE_SCHEDULE_TYPE_SP RT_GPON_TCONT_QUEUE_SCHEDULER_SP
#define TR142_QUEUE_SCHEDULE_TYPE_WRR RT_GPON_TCONT_QUEUE_SCHEDULER_WRR
#else
#define TR142_QUEUE_SCHEDULE_TYPE_SP STRICT_PRIORITY
#define TR142_QUEUE_SCHEDULE_TYPE_WRR WFQ_WRR_PRIORITY
#endif

extern rtk_tr142_qos_queues_t g_rtk_tr142_qosinfo;

int rtk_tr142_qos_queue_info_update(rtk_tr142_qos_queues_t *pQueueInfo);
int rtk_tr142_qos_flow_expand(rtk_tr142_connection_list_t *connection_node, unsigned int flowId, int action);
int rtk_tr142_qos_get_queue_num(void);
int rtk_tr142_connection_list_update(rtk_tr142_veipinfo_list_t *veipinfo_entry, int action, rtk_tr142_waninfo_list_t *waninfo_entry, int specific_rule);
int rtk_tr142_connection_specific_rule_for_wan(rtk_tr142_waninfo_list_t *waninfo_entry, rtk_tr142_veipinfo_list_t *veipinfo_entry, int action);
int rtk_tr142_veip_rule_update_by_waninfo(rtk_tr142_waninfo_list_t *waninfo_node, int action);

/***** rtk_tr142_info_dump *****/
int rtk_tr142_waninfo_dump(void);
int rtk_tr142_veip_info_dump(void);
int rtk_tr142_l2_info_dump(void);
int rtk_tr142_mc_bc_info_dump(void);
int rtk_tr142_connection_list_dump(void);
int rtk_tr142_qos_info_dump(void);
int rtk_tr142_control_options_dump(void);
int rtk_tr142_resend_status_dump(void);

#endif //__RTK_TR142_MODULE_H__


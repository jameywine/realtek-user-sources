#ifndef __RTK_TR142_H__
#define __RTK_TR142_H__

#include <omci_dm_sd.h>
#include <omci_dm_cb.h>

#ifndef SUCCESS
#define SUCCESS 0
#endif

#ifndef FAIL
#define FAIL -1
#endif

typedef struct rtk_tr142_qos_queue_conf_s
{
	unsigned char enable;
	rtk_qos_queue_type_t type;
	unsigned int priority;
	unsigned int weight;
	unsigned int pir;
	unsigned int cir;
#if defined(CONFIG_CMCC) || defined(CONFIG_CU)
	unsigned char dscpval;
	unsigned char logEnable;
#endif
} rtk_tr142_qos_queue_conf_t;

typedef struct  rtk_tr142_qos_queues_s
{
	unsigned char qos_Enable;
	unsigned char qos_user_QueueNum;
	unsigned char qos_omci_QueueNum;
	rtk_tr142_qos_queue_conf_t queue[WAN_PONMAC_QUEUE_MAX];
} rtk_tr142_qos_queues_t;

typedef struct rtk_tr142_pppoe_emu_info_s
{
	int rg_wan_index;
	int vid;
} rtk_tr142_pppoe_emu_info_t;

typedef struct rtk_tr142_if_s
{
	unsigned int ifIndex;
	int vid;
	int pri; 
	int type; 
	int mvid; 
	unsigned char specific_rule;
} rtk_tr142_if_t;

typedef struct {
	omci_rule_dir_t direction;
	omci_dm_filter_rule_t usFilterRule;	
	omci_dm_filter_rule_t dsFilterRule;
	unsigned short usFilterRulePriority; //used for counting priority for filter rule(if have tagif, vid or priority info)
	unsigned short dsFilterRulePriority; //used for counting priority for filter rule(if have tagif, vid or priority info)
	omci_pon_wan_vlan_action_t usOuterTagAct;
	omci_pon_wan_vlan_action_t usInnerTagAct;
	omci_pon_wan_vlan_action_t dsOuterTagAct;
	omci_pon_wan_vlan_action_t dsInnerTagAct;
} rtk_tr142_vlan_rule_t;

typedef struct
{
	unsigned int ifIndex;
	unsigned int valid_flow_num;
	unsigned int connectionId;
	int flowId[WAN_PONMAC_QUEUE_MAX];
	char queueId[WAN_PONMAC_QUEUE_MAX]; // -1: flow not expand
	rtk_tr142_vlan_rule_t vlan_rule;
	unsigned char action; //0: delete, 1: add
	rtk_tr142_if_t ifInfo;
} rtk_tr142_nlmsg_flow_id_ctrl_t;

typedef struct
{
	unsigned int connectionId;
	unsigned int isMcRule;
	int flowId;
	rtk_tr142_vlan_rule_t vlan_rule;
	unsigned char action; //0: delete, 1: add
	unsigned int ifIndex;
	unsigned int dsPriority;
	unsigned char dsPriorityAct;
	rtk_tr142_if_t ifInfo;
} rtk_tr142_nlmsg_mcast_ctrl_t;

typedef struct
{
	omci_port_type_t uni_port_type[4];
} rtk_tr142_nlmsg_uni_port_type_ctrl_t;

typedef struct
{
	int flowId;
	unsigned int ingressPortMask;
	unsigned int connectionId;
	unsigned int dsPriority;
	unsigned char dsPriorityAct;
	int          briIdx;
	rtk_tr142_vlan_rule_t vlan_rule;
	unsigned char action; //0: delete, 1: add
} rtk_tr142_nlmsg_l2_ctrl_t;

typedef struct
{
	unsigned int ifIndex;
	unsigned char action; //0: off, 1: on
} rtk_tr142_nlmsg_interface_carrier_ctrl_t;
typedef struct
{
	unsigned int ifIndex;
	unsigned char dscp[OMCI_DM_MAX_DSCP_NUM];
} rtk_tr142_nlmsg_dscp2pbit_ctrl_t;
typedef enum rtk_tr142_nlmsg_cmd_e {
	RTK_TR142_NLMSG_CMD_NONE = 0,
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
	RTK_TR142_NLMSG_CMD_CMCC = 1,
#endif
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	RTK_TR142_NLMSG_CMD_FLOW_ID = 2,
	RTK_TR142_NLMSG_CMD_MCAST = 3,
	RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE = 4,
	RTK_TR142_NLMSG_CMD_L2 = 5,
	RTK_TR142_NLMSG_CMD_INTERFACE_CARRIER = 6,
	RTK_TR142_NLMSG_CMD_DSCP2PBIT = 7,
#endif
} rtk_tr142_nlmsg_cmd_t;

typedef struct RTK_TR142_MSG_H {
	rtk_tr142_nlmsg_cmd_t rtk_tr142_nlmsg_cmd;
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
	int wanIndex;
#endif
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	union
	{
		rtk_tr142_nlmsg_flow_id_ctrl_t flow_id_ctrl_info;
		rtk_tr142_nlmsg_mcast_ctrl_t mcast_ctrl_info;
		rtk_tr142_nlmsg_uni_port_type_ctrl_t uni_port_type_ctrl_info;
		rtk_tr142_nlmsg_l2_ctrl_t l2_ctrl_info;
		rtk_tr142_nlmsg_interface_carrier_ctrl_t interface_carrier_ctrl_info;
		rtk_tr142_nlmsg_dscp2pbit_ctrl_t dscp2pbit_ctrl_info;
	};
#endif
} rtk_tr142_msg_header_T, *rtk_tr142_msg_header_Tp;

typedef struct rtk_tr142_ipv4_active_group_s{
	unsigned int groupAddr;
	unsigned int sourceAddr;
	unsigned short vid;
	unsigned int curClient;
	unsigned int curClientExistTimesSec;
	struct rtk_tr142_ipv4_active_group_s *next;
} rtk_tr142_ipv4_active_group_t, *rtk_tr142_ipv4_active_group_tp;

typedef enum rtk_tr142_vlan_tag_rule_weigh_e {
	RTK_TR142_WEIGHT_HAVE_ETHERTYPE = 1,
	RTK_TR142_WEIGHT_HAVE_DSCP = 1,
	RTK_TR142_WEIGHT_HAVE_TAGIF = 2,
	RTK_TR142_WEIGHT_HAVE_DEI = 3,
	RTK_TR142_WEIGHT_HAVE_PRI = 4,
	RTK_TR142_WEIGHT_HAVE_VID = 8 // VID priority should > (DEI + PRI)
} rtk_tr142_vlan_tag_rule_weight_t;

typedef enum rtk_tr142_based_rule_type_weight_e {
	RTK_TR142_CLS_WEIGHT_PPTP = 800,
	RTK_TR142_CLS_WEIGHT_VEIP = 900
} rtk_tr142_based_rule_type_weight_t;

typedef struct wanif_flowq {
	unsigned int wanIfidx;
	int usflow[WAN_PONMAC_QUEUE_MAX];
} wanif_flowq_t;

/* IOCTL commands */
#define RTK_TR142_MACIG 'R'
#define RTK_TR142_IOCTL_GET_QOS_QUEUES _IOR(RTK_TR142_MACIG, 0, rtk_tr142_qos_queues_t)
#define RTK_TR142_IOCTL_SET_QOS_QUEUES _IOW(RTK_TR142_MACIG, 1, rtk_tr142_qos_queues_t)
#define RTK_TR142_IOCTL_SET_HTTP_SPEEDUP _IOW(RTK_TR142_MACIG, 2, int)
#define RTK_TR142_IOCTL_SET_PPPOE_EMU_HELPER _IOW(RTK_TR142_MACIG, 3, rtk_tr142_pppoe_emu_info_t)
#define RTK_TR142_IOCTL_DEL_PPPOE_EMU_HELPER _IOW(RTK_TR142_MACIG, 4, int)
#define RTK_TR142_IOCTL_SET_DSIABLE_HWNAT_PATCH _IOW(RTK_TR142_MACIG, 5, int)
#define RTK_TR142_IOCTL_SET_WAN_QUEUE_NUM _IOW(RTK_TR142_MACIG, 6, char)
#define RTK_TR142_IOCTL_SET_DOT1P_VALUE_BYCF _IOW(RTK_TR142_MACIG, 7, char)
#define RTK_TR142_IOCTL_GET_MCAST_RULE_NUM _IOR(RTK_TR142_MACIG, 8, unsigned int)
#define RTK_TR142_IOCTL_GET_MCAST_RULE_INFO _IOR(RTK_TR142_MACIG, 9, char)
#define RTK_TR142_IOCTL_GET_WAN_STREAMID _IOR(RTK_TR142_MACIG, 10, wanif_flowq_t)

#endif //__RTK_TR142_H__


#include "rtk_tr142_module.h"

const char *rtk_tr142_str_tagAction[] =
{
	"TAGIF_TRANSPARENT",
	"TAGIF_TAGGING",
	"TAGIF_MODIFY",
	"TAGIF_REMOVE",
	"TAGIF_END"
};

const char *rtk_tr142_str_tagTpidAction[] =
{
	"TPID_ASSIGN",
	"TPID_COPY_FROM_1ST_TAG",
	"TPID_COPY_FROM_2ND_TAG",
	"TPID_END"
};

const char *rtk_tr142_str_tagVidAction[] =
{
	"VID_ASSIGN",
	"VID_COPY_FROM_1ST_TAG",
	"VID_COPY_FROM_2ND_TAG",
	"VID_TRANSPARENT",
	"VID_END"
};

const char *rtk_tr142_str_tagPriAction[] =
{
	"PRI_ASSIGN",
	"PRI_COPY_FROM_1ST_TAG",
	"PRI_COPY_FROM_2ND_TAG",
	"PRI_COPY_FROM_DSCP_REMAP",
	"PRI_TRANSPARENT",
	"PRI_END"
};

const char *rtk_tr142_str_tagDeiAction[] =
{
	"DEI_ASSIGN",
	"DEI_COPY_FROM_1ST_TAG",
	"DEI_COPY_FROM_2ND_TAG",
	"DEI_END"
};

const char *rtk_tr142_str_direction[] =
{
	"DIR_ONLY_US",
	"DIR_ONLY_DS",
	"DIR_BOTH",
	"DIR_END"
};

const char *rtk_tr142_str_dsPriorityAct[] =
{
	"DS_PRI_ACT_NOP",
	"DS_PRI_ACT_ASSIGN",
	"DS_PRI_ACT_END"
};

int rtk_tr142_waninfo_dump(void)
{
	rtk_tr142_waninfo_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		printk("ifIndex[%u]: vid = %d, mvid = %d, pri = %d, type = %d, isRuleCfg = %u, omci_configured = %d, omci_if_id = %d\n", node->ifIndex, node->vid, node->mvid, node->pri, node->type, node->isRuleCfg, node->omci_configured, node->omci_if_id);
	}

	return 0;
}

int rtk_tr142_filter_rule_info_dump(omci_dm_filter_rule_t filter_rule)
{
	printk("filterMask: 0x%x\n", filter_rule.filterMask);
	if (filter_rule.filterMask & OMCI_DM_FILTER_FLOWID_BIT)
	{
		printk("FILTER_FLOWID: %u\n", filter_rule.flowId);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT)
	{
		printk("FILTER_OUTER_TAGIf: %u\n", filter_rule.outerTagIf);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT)
	{
		printk("FILTER_INNER_TAGIf: %u\n", filter_rule.innerTagIf);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TPID_BIT)
	{
		printk("FILTER_OUTER_TPID: 0x%04x\n", filter_rule.outerTagTpid);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_VID_BIT)
	{
		printk("FILTER_OUTER_VID: %u\n", filter_rule.outerTagVid);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_PRI_BIT)
	{
		printk("FILTER_OUTER_PRI: %u\n", filter_rule.outerTagPri);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_DEI_BIT)
	{
		printk("FILTER_OUTER_DEI: %u\n", filter_rule.outerTagDei);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
	{
		printk("FILTER_INNER_TPID: 0x%04x\n", filter_rule.innerTagTpid);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
	{
		printk("FILTER_INNER_VID: %u\n", filter_rule.innerTagVid);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
	{
		printk("FILTER_INNER_PRI: %u\n", filter_rule.innerTagPri);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT)
	{
		printk("FILTER_INNER_DEI: %u\n", filter_rule.innerTagDei);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_ETHERTYPE)
	{
		printk("FILTER_ETHERTYPE: 0x%04x\n", filter_rule.etherType);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_DSCP_BIT)
	{
		printk("FILTER_DSCP: %02x,%02x,%02x,%02x,%02x,%02x,%02x,%02x\n",
			filter_rule.dscp[0],
			filter_rule.dscp[1],
			filter_rule.dscp[2],
			filter_rule.dscp[3],
			filter_rule.dscp[4],
			filter_rule.dscp[5],
			filter_rule.dscp[6],
			filter_rule.dscp[7]);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_EGRESS_PORT_BIT)
	{
		printk("FILTER_EGRESS_PORT: 0x%x\n", filter_rule.egressPortMask);
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_EGRESS_IF_ID_BIT)
	{
		printk("FILTER_EGRESS_IF_ID: %u\n", filter_rule.egressIfId);
	}

	return 0;
}

int rtk_tr142_vlan_action_info_dump(omci_pon_wan_vlan_action_t vlan_action)
{
	printk("tagAction: %u (%s)\n", vlan_action.tagAction, rtk_tr142_str_tagAction[vlan_action.tagAction]);

	if (vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_TAGGING || vlan_action.tagAction == OMCI_PON_WAN_VLAN_TAGIF_MODIFY)
	{
		printk("tagTpidAction: %u (%s)\n", vlan_action.tagTpidAction, rtk_tr142_str_tagTpidAction[vlan_action.tagTpidAction]);
		printk("tagVidAction: %u (%s)\n", vlan_action.tagVidAction, rtk_tr142_str_tagVidAction[vlan_action.tagVidAction]);
		printk("tagPriAction: %u (%s)\n", vlan_action.tagPriAction, rtk_tr142_str_tagPriAction[vlan_action.tagPriAction]);
		printk("tagDeiAction: %u (%s)\n", vlan_action.tagDeiAction, rtk_tr142_str_tagDeiAction[vlan_action.tagDeiAction]);
		printk("assignedTpid: 0x%04x\n", vlan_action.assignedTpid);
		printk("assignedVid: %d\n", vlan_action.assignedVid);
		printk("assignedPri: %d\n", vlan_action.assignedPri);
		printk("assignedDei: %d\n", vlan_action.assignedDei);
	}

	return 0;
}

int rtk_tr142_veip_info_dump(void)
{
	rtk_tr142_veipinfo_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		printk("\n---------------\n");
		printk("ConnectionId: 0x%x\n", node->veip_info.connectionId);
		printk("FlowId: %u\n", node->veip_info.flowId);
		printk("Direction: %d (%s)\n", node->veip_info.direction, rtk_tr142_str_direction[node->veip_info.direction]);
		printk("dsPriorityAct: %d (%s)\n", node->veip_info.dsPriorityAct, rtk_tr142_str_dsPriorityAct[node->veip_info.dsPriorityAct]);
		printk("dsPriority: %u\n", node->veip_info.dsPriority);
		printk("Match waninfo: %u\n", node->is_match_waninfo);
		printk("Rule config: 0x%x\n", node->isRuleCfg);

		if (node->veip_info.direction == OMCI_RULE_DIR_ONLY_US || node->veip_info.direction == OMCI_RULE_DIR_BOTH)
		{
			printk("[Upstream FilterRule]\n");
			rtk_tr142_filter_rule_info_dump(node->veip_info.usFilterRule);

			printk("[Upstream OuterTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->veip_info.usOuterTagAct);

			printk("[Upstream InnerTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->veip_info.usInnerTagAct);
		}

		if (node->veip_info.direction == OMCI_RULE_DIR_ONLY_DS || node->veip_info.direction == OMCI_RULE_DIR_BOTH)
		{
			printk("[Downstream FilterRule]\n");
			rtk_tr142_filter_rule_info_dump(node->veip_info.dsFilterRule);

			printk("[Downstream OuterTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->veip_info.dsOuterTagAct);

			printk("[Downstream InnerTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->veip_info.dsInnerTagAct);
		}
	}

	return 0;
}

int rtk_tr142_l2_info_dump(void)
{
	rtk_tr142_l2info_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_l2info.list), list)
	{
		printk("\n---------------\n");
		printk("ConnectionId: 0x%x\n", node->l2_info.connectionId);
		printk("FlowId: %u\n", node->l2_info.flowId);
		printk("ingressPortmask: 0x%x\n", node->l2_info.ingressPortMask);
		printk("Direction: %d (%s)\n", node->l2_info.direction, rtk_tr142_str_direction[node->l2_info.direction]);
		printk("isMcrule: %u\n", node->l2_info.isMcRule);
		printk("usPriority: %u\n", node->l2_info.usPriority);
		printk("dsPriorityAct: %d (%s)\n", node->l2_info.dsPriorityAct, rtk_tr142_str_dsPriorityAct[node->l2_info.dsPriorityAct]);
		printk("dsPriority: %u\n", node->l2_info.dsPriority);
		printk("briIdx: %u\n", node->l2_info.briIdx);

		if (node->l2_info.direction == OMCI_RULE_DIR_ONLY_US || node->l2_info.direction == OMCI_RULE_DIR_BOTH)
		{
			printk("[Upstream FilterRule]\n");
			rtk_tr142_filter_rule_info_dump(node->l2_info.usFilterRule);

			printk("[Upstream OuterTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->l2_info.usOuterTagAct);

			printk("[Upstream InnerTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->l2_info.usInnerTagAct);
		}
		if (node->l2_info.direction == OMCI_RULE_DIR_ONLY_DS || node->l2_info.direction == OMCI_RULE_DIR_BOTH)
		{
			printk("[Downstream FilterRule]\n");
			rtk_tr142_filter_rule_info_dump(node->l2_info.dsFilterRule);

			printk("[Downstream OuterTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->l2_info.dsOuterTagAct);

			printk("[Downstream InnerTagAct]\n");
			rtk_tr142_vlan_action_info_dump(node->l2_info.dsInnerTagAct);
		}
	}

	return 0;
}

int rtk_tr142_mc_bc_info_dump(void)
{
	rtk_tr142_mc_bcinfo_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		printk("\n---------------\n");
		printk("ConnectionId: 0x%x\n", node->mc_bc_info.connectionId);
		printk("isMcRule: %u\n", node->mc_bc_info.isMcRule);
		printk("dsPriority: %u\n", node->mc_bc_info.dsPriority);

		printk("[FilterRule]\n");
		rtk_tr142_filter_rule_info_dump(node->mc_bc_info.filterRule);

		printk("[OuterTagAct]\n");
		rtk_tr142_vlan_action_info_dump(node->mc_bc_info.outerTagAct);

		printk("[InnerTagAct]\n");
		rtk_tr142_vlan_action_info_dump(node->mc_bc_info.innerTagAct);
	}

	return 0;
}


int rtk_tr142_connection_list_dump(void)
{
	int i = 0;
	rtk_tr142_connection_list_t *node = NULL, *tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		printk("\n---------------\n");
		printk("ConnectionId: 0x%x\n", node->connectionId);
		printk("ifIndex: ");
		if (!list_empty(&(node->ifIndex_list)))
		{
			i = 0;
			list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(node->ifIndex_list), list)
			{
				printk("%s%u", (i > 0) ? ", ":"", ifIndex_node->ifIndex);
				i++;
			}
		}
		printk("\n");
		
		printk("specific_rule: %u\n", node->specific_rule);

		printk("valid_queue_num: %u\n", node->valid_queue_num);

		for (i = 0; i < node->valid_queue_num; i++)
		{
			printk("flow_qos_config[%d]:\n", i);
			printk("     flowId = %u\n", node->flow_qos_config[i].flowId);
			printk("     priority = %u\n", node->flow_qos_config[i].priority);
			printk("     pir = %u\n", node->flow_qos_config[i].pir);
			printk("     cir = %u\n", node->flow_qos_config[i].cir);
			printk("     scheduleType = %s\n", (node->flow_qos_config[i].scheduleType == TR142_QUEUE_SCHEDULE_TYPE_SP) ? "STRICT" : "WRR");
			printk("     Weight = %u\n", node->flow_qos_config[i].Weight);
		}
	}

	return 0;
}

int rtk_tr142_qos_info_dump(void)
{
	int i = 0;
	printk("qosEnable = %u\n", g_rtk_tr142_qosinfo.qos_Enable);
	printk("qos_user_QueueNum = %u\n", g_rtk_tr142_qosinfo.qos_user_QueueNum);
	printk("qos_omci_QueueNum = %u\n", g_rtk_tr142_qosinfo.qos_omci_QueueNum);

	for (i = 0; i < g_rtk_tr142_qosinfo.qos_user_QueueNum; i++)
	{
		printk("\nqueue[%d]:\n", i);
		printk("     enable = %u\n", g_rtk_tr142_qosinfo.queue[i].enable);
		printk("     type = %s\n", (g_rtk_tr142_qosinfo.queue[i].type == STRICT_PRIORITY) ? "STRICT" : "WRR");
		printk("     priority = %u\n", g_rtk_tr142_qosinfo.queue[i].priority);
		printk("     weight = %u\n", g_rtk_tr142_qosinfo.queue[i].weight);
		printk("     pir = %u\n", g_rtk_tr142_qosinfo.queue[i].pir);
		printk("     cir = %u\n", g_rtk_tr142_qosinfo.queue[i].cir);
	}

	return 0;
}

int rtk_tr142_control_options_dump(void)
{
	printk("Realtek TR142 Control Options:\n");

	printk("\n---------------\n");
	printk("log_module: 0x%x\n", g_rtk_tr142_ctrl.log_module);
	printk("     0x%x: None\n", TR142_LOG_MOD_NONE);
	printk("     0x%x: QoS\n", TR142_LOG_MOD_QOS);
	printk("     0x%x: Multicast\n", TR142_LOG_MOD_MCAST);
	printk("     0x%x: VEIP\n", TR142_LOG_MOD_VEIP);
	printk("     0x%x: WAN info\n", TR142_LOG_MOD_WANINFO);
	printk("     0x%x: PPTP\n", TR142_LOG_MOD_L2);
	printk("     0x%x: ALL\n", TR142_LOG_MOD_ALL);

	printk("\n---------------\n");
	printk("log_level: %d\n", g_rtk_tr142_ctrl.log_level);
	printk("     %d: Off\n", TR142_LOG_LEVEL_OFF);
	printk("     %d: Error\n", TR142_LOG_LEVEL_ERROR);
	printk("     %d: Warning\n", TR142_LOG_LEVEL_WARNING);
	printk("     %d: Info\n", TR142_LOG_LEVEL_INFO);
	printk("     %d: Debug\n", TR142_LOG_LEVEL_DEBUG);

	printk("\n---------------\n");
	printk("device_type: %d\n", g_rtk_tr142_ctrl.device_type);

	printk("\n---------------\n");
	printk("tr247_set_rule_for_unmatched_veip: %d\n", g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip);
	printk("     %d: Enable\n", 1);
	printk("     %d: Disable\n", 0);

	printk("\n---------------\n");
	printk("tr247_rule_type_for_unmatched_veip: 0x%x\n", g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip);
	printk("     0x%x: SMUX\n", TR142_RULE_TYPE_SMUX);
	printk("     0x%x: CF\n", TR142_RULE_TYPE_CF);
	printk("     0x%x: ALL\n", TR142_RULE_TYPE_ALL);

	printk("\n---------------\n");
	printk("rule_type_for_pptp: 0x%x\n", g_rtk_tr142_ctrl.rule_type_for_pptp);
	printk("     0x%x: SMUX\n", TR142_RULE_TYPE_SMUX);
	printk("     0x%x: CF\n", TR142_RULE_TYPE_CF);
	printk("     0x%x: ALL\n", TR142_RULE_TYPE_ALL);
	
	printk("\n---------------\n");
	printk("specific_rule_for_unmatched_veip: %d\n", g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip);
	printk("     %d: Enable\n", 1);
	printk("     %d: Disable\n", 0);
	printk("\n---------------\n");

	printk("\n---------------\n");
	printk("ds_ignore_pbit: %d\n", g_rtk_tr142_ctrl.ds_ignore_pbit);
	return 0;
}

int rtk_tr142_resend_status_dump(void)
{
	printk("send_success: %d\n", g_rtk_tr142_ctrl.send_success);
	printk("send_fail: %d\n", g_rtk_tr142_ctrl.send_fail);
	printk("resend_success: %d\n", g_rtk_tr142_ctrl.resend_success);
	printk("resend_max: %d\n", g_rtk_tr142_ctrl.resend_max);
	printk("resend_loop_max: %d\n", g_rtk_tr142_ctrl.resend_loop_max);
	printk("no_mem: %d\n", g_rtk_tr142_ctrl.no_mem);
	printk("no_skb: %d\n", g_rtk_tr142_ctrl.no_skb);
	printk("resend_reset : to reset success count, fail count, resend success count and max\n");
	return 0;
}

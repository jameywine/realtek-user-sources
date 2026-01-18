#include "rtk_tr142_module.h"

rtk_tr142_veipinfo_list_t g_rtk_tr142_veipinfo;
rtk_tr142_connection_list_t g_rtk_tr142_connection_list;

int rtk_tr142_count_rule_tagging_weight(omci_dm_filter_rule_t filter_rule)
{
	int count = 0;

	//double tagging
	if (((filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT) && (filter_rule.outerTagIf == 1)) &&
		((filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && (filter_rule.innerTagIf == 1)))
	{
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TPID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_TAGIF;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_VID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_VID;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_PRI_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_PRI;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_OUTER_DEI_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_DEI;
		}
	}
	else if ((filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && (filter_rule.innerTagIf == 1)) //single tagging
	{
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_TAGIF;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_VID;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_PRI;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_DEI;
		}
	}
	/* VLAN tagging filter data, this is for VLAN info but no tagif case. Only have VLAN field */
	else if (!(filter_rule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && !(filter_rule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT))
	{
		/* don't care tags number, filter the outermost tag */
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_TAGIF;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_VID;
		}
		if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
		{
			count += RTK_TR142_WEIGHT_HAVE_PRI;
		}
		//if (filter_rule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT) //maybe this case won't have DEI setting
	}

	if (filter_rule.filterMask & OMCI_DM_FILTER_ETHERTYPE)
	{
		count += RTK_TR142_WEIGHT_HAVE_ETHERTYPE;
	}
	if (filter_rule.filterMask & OMCI_DM_FILTER_DSCP_BIT)
	{
		count += RTK_TR142_WEIGHT_HAVE_DSCP;
	}

	return count;
}

int rtk_tr142_veip_rule_match(omci_dm_veip_info_t *pVeipInfo, int vid, int pri, int type, unsigned char omci_configured, int omci_if_id)
{
	int ret = 0;

	if (pVeipInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] pVeipInfo is NULL!\n", __FUNCTION__);
		return (-1);
	}

	if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
	{
		if (g_rtk_tr142_ctrl.device_type != 1 && type == OMCI_MODE_BRIDGE && vid == (-1) && pri == (-1))
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Pass transparent WAN\n", __FUNCTION__);
			return 0;
		}
	}

	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_FLOWID_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT)
	{
		/* filter double-tagged WAN */
		if (pVeipInfo->usFilterRule.outerTagIf == 1)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_OUTER_TAGIf: %u\n", __FUNCTION__, pVeipInfo->usFilterRule.outerTagIf);
			return 0;
		}
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT)
	{
		/* filter untagged WAN */
		if (pVeipInfo->usFilterRule.innerTagIf == 0)
		{
			if (vid >= 0)
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_INNER_TAGIf: %u, vid: %d\n", __FUNCTION__, pVeipInfo->usFilterRule.innerTagIf, vid);
				return 0;
			}
		}

		/* filter single-tagged WAN */
		if (pVeipInfo->usFilterRule.innerTagIf == 1)
		{
			if (vid < 0 && vid != -2)
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_INNER_TAGIf: %u, vid: %d\n", __FUNCTION__, pVeipInfo->usFilterRule.innerTagIf, vid);
				return 0;
			}
		}
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_OUTER_TPID_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_OUTER_VID_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_OUTER_PRI_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_OUTER_DEI_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_TPID_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
	{
		if ((pVeipInfo->usFilterRule.innerTagVid > 0 && vid > 0 && vid != pVeipInfo->usFilterRule.innerTagVid) || (vid < 0 && vid != -2))
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_INNER_VID: wan_info %d != innerTagVid %d\n", __FUNCTION__, vid, pVeipInfo->usFilterRule.innerTagVid);
			return 0;
		}
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
	{
		if (pri >= 0 && pri != pVeipInfo->usFilterRule.innerTagPri)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_INNER_PRI: wan_info %d != innerTagPri %d\n", __FUNCTION__, pri, pVeipInfo->usFilterRule.innerTagPri);
			return 0;
		}
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_DEI_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_ETHERTYPE)
	{
		/* filter PPPoE */
		if ((pVeipInfo->usFilterRule.etherType == 0x8863) || (pVeipInfo->usFilterRule.etherType == 0x8864))
		{
			if ((type != OMCI_MODE_PPPOE) && (type != OMCI_MODE_PPPOE_V4NAPT_V6))
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_ETHERTYPE: Ethertype is PPPoE but type of WAN isn't\n", __FUNCTION__);
				return 0;
			}
		}
		else
		{
			/* etherType filter only applies to routing WAN */
			if ((type != OMCI_MODE_IPOE) && (type != OMCI_MODE_IPOE_V4NAPT_V6))
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_ETHERTYPE: WAN isn't IPOE and IPOE_V4NAPT_V6\n", __FUNCTION__);
				return 0;
			}
		}
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_DSCP_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_EGRESS_PORT_BIT)
	{
		ret = 0;
	}
	if (pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_EGRESS_IF_ID_BIT)
	{
		if(omci_configured == 0)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_EGRESS_IF_ID: WAN isn't created by OMCI\n", __FUNCTION__);
			return 0;
		}
		else if(omci_if_id != pVeipInfo->usFilterRule.egressIfId)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_EGRESS_IF_ID: OMCI created WAN doesn't match interface id\n", __FUNCTION__);
			return 0;
		}
	}
	else
	{
		if(omci_configured == 1)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] FILTER_EGRESS_IF_ID: OMCI created WAN can't be matched without FILTER_EGRESS_IF_ID\n", __FUNCTION__);
			return 0;
		}
	}

	return 1;
}

int rtk_tr142_connection_list_free(void)
{
	rtk_tr142_connection_list_t *node = NULL, *tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;

	mutex_lock(&update_waninfo_lock);
	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Free connectionId: %u\n", __FUNCTION__, node->connectionId);
		list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(node->ifIndex_list), list)
		{
			list_del(&ifIndex_node->list);
			kfree(ifIndex_node);
		}
		list_del(&node->list);
		kfree(node);
	}
	mutex_unlock(&update_waninfo_lock);

	return 0;
}

int rtk_tr142_veip_cls_rule_set(rtk_tr142_veipinfo_list_t *veipinfo_node, int action)
{
	omci_dm_veip_info_t veip_info;
	unsigned int rule_priority = 0;

	if (veipinfo_node == NULL)
		return -1;

	if (action == TR142_ACTION_ADD && !(veipinfo_node->isRuleCfg & TR142_RULE_TYPE_CF))
	{
		memcpy(&veip_info, &(veipinfo_node->veip_info), sizeof(omci_dm_veip_info_t));

		if (veipinfo_node->veip_info.direction == OMCI_RULE_DIR_ONLY_US || veipinfo_node->veip_info.direction == OMCI_RULE_DIR_BOTH)
		{
			if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 0)
			{
				if (veipinfo_node->veip_info.usFilterRule.filterMask & (OMCI_DM_FILTER_INNER_VID_BIT | OMCI_DM_FILTER_INNER_PRI_BIT))
				{
					/* filter untagged from LAN side */
					veip_info.usFilterRule.filterMask = (OMCI_DM_FILTER_OUTER_TAGIf_BIT | OMCI_DM_FILTER_INNER_TAGIf_BIT);
					veip_info.usFilterRule.outerTagIf = 0;
					veip_info.usFilterRule.innerTagIf = 0;
					veip_info.usFilterRule.innerTagVid = 0;
					veip_info.usFilterRule.innerTagPri = 0;

					if (veipinfo_node->veip_info.usInnerTagAct.tagAction == OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT)
					{
						veip_info.usInnerTagAct.tagAction = OMCI_PON_WAN_VLAN_TAGIF_TAGGING;
						veip_info.usInnerTagAct.tagTpidAction = OMCI_PON_WAN_VLAN_TPID_ASSIGN;
						veip_info.usInnerTagAct.assignedTpid = 0x8100;

						veip_info.usInnerTagAct.tagVidAction = OMCI_PON_WAN_VLAN_VID_ASSIGN;
						if (veipinfo_node->veip_info.usFilterRule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT)
						{
							veip_info.usInnerTagAct.assignedVid = veipinfo_node->veip_info.usFilterRule.innerTagVid;
						}
						else
						{
							veip_info.usInnerTagAct.assignedVid = 0;
						}

						veip_info.usInnerTagAct.tagPriAction = OMCI_PON_WAN_VLAN_PRI_ASSIGN;
						if (veipinfo_node->veip_info.usFilterRule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT)
						{
							veip_info.usInnerTagAct.assignedPri = veipinfo_node->veip_info.usFilterRule.innerTagPri;
						}
						else
						{
							veip_info.usInnerTagAct.assignedPri = 0;
						}
					}
				}
			}

			rule_priority = RTK_TR142_CLS_WEIGHT_VEIP+rtk_tr142_count_rule_tagging_weight(veip_info.usFilterRule);
			rtk_tr142_cls_rule_add(veip_info.connectionId, veip_info.flowId, 0, TR142_RULE_DIRECTION_US, veip_info.dsPriorityAct, veip_info.dsPriority, veip_info.usFilterRule, veip_info.usOuterTagAct, veip_info.usInnerTagAct, rule_priority);
		}
		if (veipinfo_node->veip_info.direction == OMCI_RULE_DIR_ONLY_DS || veipinfo_node->veip_info.direction == OMCI_RULE_DIR_BOTH)
		{
			if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 0)
			{
				if (veipinfo_node->veip_info.dsFilterRule.filterMask & (OMCI_DM_FILTER_INNER_VID_BIT | OMCI_DM_FILTER_INNER_PRI_BIT))
				{
					veip_info.dsFilterRule.filterMask |= (OMCI_DM_FILTER_OUTER_TAGIf_BIT | OMCI_DM_FILTER_INNER_TAGIf_BIT);
					veip_info.dsFilterRule.outerTagIf = 0;
					veip_info.dsFilterRule.innerTagIf = 1;

					veip_info.dsFilterRule.filterMask |= (OMCI_DM_FILTER_INNER_TPID_BIT);
					veip_info.dsFilterRule.innerTagTpid = 0x8100;

					veip_info.dsInnerTagAct.tagAction = OMCI_PON_WAN_VLAN_TAGIF_REMOVE;
				}
			}

			rule_priority = RTK_TR142_CLS_WEIGHT_VEIP+rtk_tr142_count_rule_tagging_weight(veip_info.dsFilterRule);
			rtk_tr142_cls_rule_add(veip_info.connectionId, veip_info.flowId, 0, TR142_RULE_DIRECTION_DS, veip_info.dsPriorityAct, veip_info.dsPriority, veip_info.dsFilterRule, veip_info.dsOuterTagAct, veip_info.dsInnerTagAct, rule_priority);
		}
		veipinfo_node->isRuleCfg |= TR142_RULE_TYPE_CF;
	}
	else if (action == TR142_ACTION_DELETE && (veipinfo_node->isRuleCfg & TR142_RULE_TYPE_CF))
	{
		rtk_tr142_cls_rule_delete(veipinfo_node->veip_info.connectionId);
		veipinfo_node->isRuleCfg &= ~(TR142_RULE_TYPE_CF);
	}

	return 0;
}

rtk_tr142_ifIndex_list_t *rtk_tr142_ifIndex_entry_get(struct list_head *pHead, unsigned int ifIndex)
{
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, pHead, list)
	{
		if (ifIndex_node->ifIndex == ifIndex)
		{
			return ifIndex_node;
		}
	}

	return NULL;
}

rtk_tr142_connection_list_t *rtk_tr142_connection_entry_get_by_ifIndex(unsigned int ifIndex)
{
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
		{
			/* ifIndex == 0 -> remove entire list */
			if (ifIndex_node->ifIndex == ifIndex)
			{
				return connection_node;
			}
		}
	}

	return NULL;
}

rtk_tr142_connection_list_t *rtk_tr142_connection_entry_get(unsigned int connectionId)
{
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		if (connection_node->connectionId == connectionId)
		{
			return connection_node;
		}
	}

	return NULL;
}

rtk_tr142_veipinfo_list_t *rtk_tr142_veip_entry_get(unsigned int connectionId)
{
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;
	list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		if (veipinfo_node->veip_info.connectionId == connectionId)
		{
			return veipinfo_node;
		}
	}

	return NULL;
}

unsigned int rtk_tr142_veip_get_transparent_ifIndex(void)
{
	unsigned int ifIndex = 0;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL, *waninfo_tmp = NULL;

	list_for_each_entry_safe(waninfo_node, waninfo_tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		if (waninfo_node->type == OMCI_MODE_BRIDGE && waninfo_node->vid == (-1) && waninfo_node->pri == (-1))
		{
			ifIndex = waninfo_node->ifIndex;
			break;
		}
	}

	TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] ifIndex = %u\n", __FUNCTION__, ifIndex);
	return ifIndex;
}

unsigned int rtk_tr142_veip_get_transparent_num(void)
{
	unsigned int num = 0;
	unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;

	if (transparent_ifIndex > 0)
	{
		list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
		{
			if (veipinfo_node->is_match_waninfo == 0 && veipinfo_node->isRuleCfg != 0)
			{
				num++;
			}
		}
	}

	TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] num = %u\n", __FUNCTION__, num);
	return num;
}

unsigned int rtk_tr142_veip_set_transparent_uni_port_type(unsigned int transparent_ifIndex)
{
	unsigned int transparent_veip_num = 0;
	int i = 0, ret = 0;
	rtk_tr142_waninfo_list_t *transparent_waninfo_node = NULL;
	rtk_tr142_nlmsg_uni_port_type_ctrl_t uni_port_info;
	memset(&uni_port_info, 0, sizeof(rtk_tr142_nlmsg_uni_port_type_ctrl_t));

	if (transparent_ifIndex > 0)
	{
		transparent_waninfo_node = rtk_tr142_waninfo_entry_get(transparent_ifIndex);

		if (transparent_waninfo_node != NULL)
		{
			transparent_veip_num = rtk_tr142_veip_get_transparent_num();

			if (transparent_waninfo_node->isRuleCfg == 0 && transparent_veip_num > 0)
			{
				if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
				{
					TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] set UNI port type to PPTP\n", __FUNCTION__);

					for (i = 0; i < 4; i++)
					{
						uni_port_info.uni_port_type[i] = OMCI_PORT_TYPE_PPTP;
					}
					ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE, (void *)&uni_port_info);
				}
				transparent_waninfo_node->isRuleCfg = 1;
			}
			else if (transparent_waninfo_node->isRuleCfg == 1 && transparent_veip_num == 0)
			{
				if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
				{
					TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] set UNI port type to VEIP\n", __FUNCTION__);

					for (i = 0; i < 4; i++)
					{
						uni_port_info.uni_port_type[i] = OMCI_PORT_TYPE_VEIP;
					}
					ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE, (void *)&uni_port_info);
				}
				transparent_waninfo_node->isRuleCfg = 0;
			}
		}
	}

	return 0;
}

int rtk_tr142_veip_transparent_flow_id_set(rtk_tr142_veipinfo_list_t *veipinfo_node, unsigned int ifIndex, int action)
{
	int ret = 0;
	rtk_tr142_nlmsg_flow_id_ctrl_t flow_id_node;

	rtk_tr142_waninfo_list_t *wanInfo = rtk_tr142_waninfo_entry_get(ifIndex);
	memset(&flow_id_node, 0, sizeof(rtk_tr142_nlmsg_flow_id_ctrl_t));

	flow_id_node.ifIndex = ifIndex;
	if (wanInfo)
	{
		flow_id_node.ifInfo.ifIndex = wanInfo->ifIndex;
		flow_id_node.ifInfo.type = wanInfo->type;
		flow_id_node.ifInfo.vid = wanInfo->vid;
		flow_id_node.ifInfo.mvid = wanInfo->mvid;
		flow_id_node.ifInfo.pri = wanInfo->pri;
	}
	flow_id_node.flowId[0] = veipinfo_node->veip_info.flowId;
	flow_id_node.queueId[0] = (-1);
	flow_id_node.valid_flow_num = 1;
	flow_id_node.connectionId = veipinfo_node->veip_info.connectionId;
	flow_id_node.vlan_rule.direction = veipinfo_node->veip_info.direction;
	/* Count vlan rule priority for us and ds filter */
	flow_id_node.vlan_rule.usFilterRulePriority = rtk_tr142_count_rule_tagging_weight(veipinfo_node->veip_info.usFilterRule);
	flow_id_node.vlan_rule.dsFilterRulePriority = rtk_tr142_count_rule_tagging_weight(veipinfo_node->veip_info.dsFilterRule);

	memcpy(&(flow_id_node.vlan_rule.usFilterRule), &(veipinfo_node->veip_info.usFilterRule), sizeof(omci_dm_filter_rule_t));
	memcpy(&(flow_id_node.vlan_rule.dsFilterRule), &(veipinfo_node->veip_info.dsFilterRule), sizeof(omci_dm_filter_rule_t));
	memcpy(&(flow_id_node.vlan_rule.usOuterTagAct), &(veipinfo_node->veip_info.usOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
	memcpy(&(flow_id_node.vlan_rule.usInnerTagAct), &(veipinfo_node->veip_info.usInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
	memcpy(&(flow_id_node.vlan_rule.dsOuterTagAct), &(veipinfo_node->veip_info.dsOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
	memcpy(&(flow_id_node.vlan_rule.dsInnerTagAct), &(veipinfo_node->veip_info.dsInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
	flow_id_node.action = action;

	ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_FLOW_ID, (void *)&flow_id_node);
	if (ret < 0)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] connectionId %d flowID set fail\n", __FUNCTION__, veipinfo_node->veip_info.connectionId);
	}

	return ret;
}

int rtk_tr142_apply_tr247_set_rule_for_unmatched_veip(unsigned char enable)
{
	int ret = 0;
	unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;
	list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		if (veipinfo_node->is_match_waninfo == 0)
		{
			if (transparent_ifIndex > 0)
			{
				if (enable == 0)
				{
					if (veipinfo_node->isRuleCfg != 0)
					{
						TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] remove transparent veip rule\n", __FUNCTION__);
						if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_DELETE);
							veipinfo_node->isRuleCfg &= ~(TR142_RULE_TYPE_CF);
						}

						if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_SMUX)
						{
							ret = rtk_tr142_veip_transparent_flow_id_set(veipinfo_node, transparent_ifIndex, TR142_ACTION_DELETE);
							if (ret >= 0)
							{
								veipinfo_node->isRuleCfg &= ~(TR142_RULE_TYPE_SMUX);
							}
						}
					}
				}
				else
				{
					if (veipinfo_node->isRuleCfg == 0)
					{
						TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] add transparent veip rule\n", __FUNCTION__);
						if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_ADD);
							veipinfo_node->isRuleCfg |= TR142_RULE_TYPE_CF;
						}

						if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_SMUX)
						{
							ret = rtk_tr142_veip_transparent_flow_id_set(veipinfo_node, transparent_ifIndex, TR142_ACTION_ADD);
							if (ret >= 0)
							{
								veipinfo_node->isRuleCfg |= TR142_RULE_TYPE_SMUX;
							}
						}
					}
				}
			}
			else
			{
				veipinfo_node->isRuleCfg = 0;
			}
		}
	}

	rtk_tr142_veip_set_transparent_uni_port_type(transparent_ifIndex);

	return 0;
}

int rtk_tr142_veip_rule_check_match_specific(omci_dm_veip_info_t *pVeipInfo)
{
	if (pVeipInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] pVeipInfo is NULL!\n", __FUNCTION__);
		return 0;
	}
	
	if(pVeipInfo->direction == OMCI_RULE_DIR_ONLY_US || pVeipInfo->direction == OMCI_RULE_DIR_BOTH)
	{
		if ((pVeipInfo->usFilterRule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) && pVeipInfo->usFilterRule.innerTagIf == 0)
		{
			return 1;
		}
	}
	
	return 0;
}

int rtk_tr142_connection_specific_rule_for_wan(rtk_tr142_waninfo_list_t *waninfo_entry, rtk_tr142_veipinfo_list_t *veipinfo_entry, int action)
{
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL, *waninfo_tmp = NULL;
	int ret, nl_action = 0;
	
	if(action == TR142_ACTION_DELETE)
	{
		if(veipinfo_entry)
		{
			connection_node = rtk_tr142_connection_entry_get(veipinfo_entry->veip_info.connectionId);
			if(connection_node && connection_node->specific_rule)
			{
				list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
				{
					if(waninfo_entry && ifIndex_node->ifIndex != waninfo_entry->ifIndex)
						continue;
					
					waninfo_node = rtk_tr142_waninfo_entry_get(ifIndex_node->ifIndex);
					
					ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_entry->veip_info.connectionId, waninfo_node->ifIndex, TR142_ACTION_DELETE);
					if(ret >= 0)
					{
						// then delete the connection list
						nl_action = rtk_tr142_connection_list_update(veipinfo_entry, TR142_ACTION_DELETE, waninfo_node, 1);
						if (nl_action > TR142_NL_ACTION_NONE)
						{
							rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_node->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
						}
					}
				}
			}
		}
		else if(waninfo_entry)
		{
			list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
			{
				if(connection_node->specific_rule)
				{
					list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
					{
						if (ifIndex_node->ifIndex == waninfo_entry->ifIndex)
						{
							veipinfo_node = rtk_tr142_veip_entry_get(connection_node->connectionId);
							if(veipinfo_node)
							{
								ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_node->veip_info.connectionId, ifIndex_node->ifIndex, TR142_ACTION_DELETE);
								if(ret >= 0)
								{
									// then delete the connection list
									nl_action = rtk_tr142_connection_list_update(veipinfo_node, TR142_ACTION_DELETE, waninfo_entry, 1);
									if (nl_action > TR142_NL_ACTION_NONE)
									{
										rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_entry->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
									}
								}
							}
						}
					}
				}
			}
		}
	}
	else
	{
		if(veipinfo_entry)
		{
			if(!rtk_tr142_veip_rule_check_match_specific(&veipinfo_entry->veip_info))
			{
				return 0;
			}

			list_for_each_entry_safe(waninfo_node, waninfo_tmp, &(g_rtk_tr142_waninfo.list), list)
			{
				if((waninfo_entry && waninfo_node != waninfo_entry) || waninfo_node->isRuleCfg)
					continue;
				
				// update the connection list first
				nl_action = rtk_tr142_connection_list_update(veipinfo_entry, TR142_ACTION_ADD, waninfo_node, 1);
				
				ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_entry->veip_info.connectionId, waninfo_node->ifIndex, TR142_ACTION_ADD);

				if (nl_action > TR142_NL_ACTION_NONE)
				{
					rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_node->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
				}
			}
		}
		else if(waninfo_entry)
		{
			list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
			{
				if(veipinfo_node->is_match_waninfo == 0 && 
					rtk_tr142_veip_rule_check_match_specific(&veipinfo_node->veip_info))
				{	
					// update the connection list first
					nl_action = rtk_tr142_connection_list_update(veipinfo_node, TR142_ACTION_ADD, waninfo_entry, 1);

					// then get flow ID info
					ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_node->veip_info.connectionId, waninfo_entry->ifIndex, TR142_ACTION_ADD);

					if (nl_action > TR142_NL_ACTION_NONE)
					{
						rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_entry->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
					}
				}
			}
		}
	}
	
	return 0;
}

int rtk_tr142_set_interface_carrier_by_ifIndex(unsigned int ifIndex, unsigned char action)
{
	int ret = 0;
	rtk_tr142_nlmsg_interface_carrier_ctrl_t carrier_node;
	memset(&carrier_node, 0, sizeof(rtk_tr142_nlmsg_interface_carrier_ctrl_t));
	carrier_node.ifIndex = ifIndex;
	carrier_node.action = action;
	ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_INTERFACE_CARRIER, (void *)&carrier_node);
	return ret;
}

unsigned int rtk_tr142_connection_get_flow_num_by_ifIndex(unsigned int ifIndex)
{
	unsigned int num = 0;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;

	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
		{
			if (ifIndex_node->ifIndex == ifIndex)
			{
				num += connection_node->valid_queue_num;
			}
		}
	}

	return num;
}

int rtk_tr142_connection_list_update(rtk_tr142_veipinfo_list_t *veipinfo_entry, int action, rtk_tr142_waninfo_list_t *waninfo_entry, int specific_rule)
{
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	omci_dm_veip_info_t *pVeipInfo = NULL;
	unsigned int ifIndex = 0, ifIndex_flow_num_before_update = 0, ifIndex_flow_num_after_update = 0;
	int updated = 0, nl_action = TR142_NL_ACTION_NONE;

	if(veipinfo_entry == NULL || waninfo_entry == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] Error Argument !!\n", __FUNCTION__);
		return -1;
	}

	pVeipInfo = &veipinfo_entry->veip_info;
	ifIndex = waninfo_entry->ifIndex;

	ifIndex_flow_num_before_update = rtk_tr142_connection_get_flow_num_by_ifIndex(ifIndex);

	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		if (connection_node->connectionId == pVeipInfo->connectionId) // Update existed connection list
		{
			if (action == TR142_ACTION_DELETE)
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Delete connectionId %d\n", __FUNCTION__, pVeipInfo->connectionId);

				list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
				{
					/* ifIndex == 0 -> remove entire list */
					if (ifIndex_node->ifIndex == ifIndex)
					{
						list_del(&ifIndex_node->list);
						kfree(ifIndex_node);
					}
				}

				if (list_empty(&(connection_node->ifIndex_list)))
				{
					rtk_tr142_qos_flow_expand(connection_node, pVeipInfo->flowId, TR142_ACTION_DELETE);

					if(veipinfo_entry->isRuleCfg & TR142_RULE_TYPE_CF)
						rtk_tr142_veip_cls_rule_set(veipinfo_entry, TR142_ACTION_DELETE);

					veipinfo_entry->is_match_waninfo = 0;
					veipinfo_entry->isRuleCfg = 0;

					list_del(&connection_node->list);
					kfree(connection_node);
				}

				if (!rtk_tr142_connection_entry_get_by_ifIndex(waninfo_entry->ifIndex))
					waninfo_entry->isRuleCfg = 0;
			}
			else if (action == TR142_ACTION_ADD)
			{
				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Update connectionId %d\n", __FUNCTION__, pVeipInfo->connectionId);
				ifIndex_node = rtk_tr142_ifIndex_entry_get(&(connection_node->ifIndex_list), ifIndex);
				if (ifIndex_node == NULL)
				{
					ifIndex_node = kmalloc(sizeof(rtk_tr142_ifIndex_list_t), GFP_KERNEL);
					if (ifIndex_node == NULL)
					{
						return -1;
					}
					ifIndex_node->ifIndex = ifIndex;
					list_add_tail(&(ifIndex_node->list), &(connection_node->ifIndex_list));

					waninfo_entry->isRuleCfg = 1;

					if (waninfo_entry->type == OMCI_MODE_BRIDGE &&
						(g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_CF))
					{
						if (!list_empty(&(g_rtk_tr142_l2info.list)))
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_entry, TR142_ACTION_ADD);
						}
						else
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_entry, TR142_ACTION_DELETE);
						}
					}
				}
#if 0  //the flow rule when update by new connection
				connection_node->vlan_rule.direction = pVeipInfo->direction;
				memcpy(&(connection_node->vlan_rule.usFilterRule), &(pVeipInfo->usFilterRule), sizeof(omci_dm_filter_rule_t));
				memcpy(&(connection_node->vlan_rule.dsFilterRule), &(pVeipInfo->dsFilterRule), sizeof(omci_dm_filter_rule_t));
				memcpy(&(connection_node->vlan_rule.usOuterTagAct), &(pVeipInfo->usOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
				memcpy(&(connection_node->vlan_rule.usInnerTagAct), &(pVeipInfo->usInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
				memcpy(&(connection_node->vlan_rule.dsOuterTagAct), &(pVeipInfo->dsOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
				memcpy(&(connection_node->vlan_rule.dsInnerTagAct), &(pVeipInfo->dsInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
				connection_node->specific_rule = specific_rule;
				rtk_tr142_qos_flow_expand(connection_node, pVeipInfo->flowId, TR142_ACTION_UPDATE);
#endif
			}
			updated = 1;
			break;
		}
	}

	if (updated == 0)
	{
		if (action == TR142_ACTION_ADD) // Add a new connection list
		{
			connection_node = kmalloc(sizeof(rtk_tr142_connection_list_t), GFP_KERNEL);
			if (connection_node == NULL)
			{
				return -1;
			}
			memset(connection_node, 0, sizeof(rtk_tr142_connection_list_t));
			connection_node->connectionId = pVeipInfo->connectionId;

			INIT_LIST_HEAD(&(connection_node->ifIndex_list));
			ifIndex_node = kmalloc(sizeof(rtk_tr142_ifIndex_list_t), GFP_KERNEL);
			if (ifIndex_node == NULL)
			{
				return -1;
			}
			ifIndex_node->ifIndex = ifIndex;
			list_add_tail(&(ifIndex_node->list), &(connection_node->ifIndex_list));

			connection_node->vlan_rule.direction = pVeipInfo->direction;
			memcpy(&(connection_node->vlan_rule.usFilterRule), &(pVeipInfo->usFilterRule), sizeof(omci_dm_filter_rule_t));
			memcpy(&(connection_node->vlan_rule.dsFilterRule), &(pVeipInfo->dsFilterRule), sizeof(omci_dm_filter_rule_t));
			memcpy(&(connection_node->vlan_rule.usOuterTagAct), &(pVeipInfo->usOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
			memcpy(&(connection_node->vlan_rule.usInnerTagAct), &(pVeipInfo->usInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
			memcpy(&(connection_node->vlan_rule.dsOuterTagAct), &(pVeipInfo->dsOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
			memcpy(&(connection_node->vlan_rule.dsInnerTagAct), &(pVeipInfo->dsInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
			connection_node->specific_rule = specific_rule;
			rtk_tr142_qos_flow_expand(connection_node, pVeipInfo->flowId, TR142_ACTION_ADD);

			veipinfo_entry->is_match_waninfo = 1;
			veipinfo_entry->isRuleCfg |= TR142_RULE_TYPE_SMUX;

			waninfo_entry->isRuleCfg = 1;
			// if has PPTP connection, need config CF rule for VEIP flow of the bridge WAN
			if (waninfo_entry->type == OMCI_MODE_BRIDGE && 
				(g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_CF))
			{
				if (!list_empty(&(g_rtk_tr142_l2info.list)))
				{
					rtk_tr142_veip_cls_rule_set(veipinfo_entry, TR142_ACTION_ADD);
				}
				else
				{
					rtk_tr142_veip_cls_rule_set(veipinfo_entry, TR142_ACTION_DELETE);
				}
			}

			list_add_tail(&(connection_node->list), &(g_rtk_tr142_connection_list.list));
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Add connectionId %d\n", __FUNCTION__, pVeipInfo->connectionId);
		}
	}

	ifIndex_flow_num_after_update = rtk_tr142_connection_get_flow_num_by_ifIndex(ifIndex);

	/* handle interface carrier */
	if (ifIndex_flow_num_before_update == 0 && ifIndex_flow_num_after_update > 0)
	{
		nl_action = TR142_NL_ACTION_CARRIER_ON;
	}
	else if (ifIndex_flow_num_before_update > 0 && ifIndex_flow_num_after_update == 0)
	{
		nl_action = TR142_NL_ACTION_CARRIER_OFF;
	}

	return nl_action;
}

int rtk_tr142_connection_get_flow_id_list_by_connectionId(unsigned int connectionId, rtk_tr142_nlmsg_flow_id_ctrl_t *flow_id_node)
{
	int i = 0, flow_num = 0;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;

	if (flow_id_node == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] flow_id_node is NULL!\n", __FUNCTION__);
		return (-1);
	}

	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		if (connection_node->connectionId == connectionId)
		{
			for (i = 0; i < connection_node->valid_queue_num; i++)
			{
				if (flow_num >= WAN_PONMAC_QUEUE_MAX)
				{
					TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] connectionId %u flow ID table full\n", __FUNCTION__, connectionId);
					break;
				}

				flow_id_node->flowId[flow_num] = connection_node->flow_qos_config[i].flowId;
				flow_id_node->queueId[flow_num] = (connection_node->valid_queue_num > 1) ? (connection_node->valid_queue_num - i - 1) : (-1); // re-mapping to web queue id
				flow_num++;
			}

			flow_id_node->valid_flow_num = flow_num;
			flow_id_node->connectionId = connectionId;
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] connectionId %u flow_num = %d\n", __FUNCTION__, connectionId, flow_num);
			break;
		}
	}

	return 0;
}

int rtk_tr142_connection_set_flow_id_by_connectionId(int connectionId, unsigned int ifIndex, int action)
{
	int ret = 0;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_nlmsg_flow_id_ctrl_t flow_id_node;
	rtk_tr142_waninfo_list_t *wanInfo = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;

	list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
	{
		if (connection_node->connectionId == connectionId || connectionId == (-1)) // connectionId = -1, set all connection
		{
			list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
			{
				/* ifIndex == 0 -> set all ifIndex under this connectionId */
				if (ifIndex == 0 || ifIndex == ifIndex_node->ifIndex)
				{
					memset(&flow_id_node, 0, sizeof(rtk_tr142_nlmsg_flow_id_ctrl_t));
					flow_id_node.ifIndex = ifIndex_node->ifIndex;
					rtk_tr142_connection_get_flow_id_list_by_connectionId(connection_node->connectionId, (rtk_tr142_nlmsg_flow_id_ctrl_t *)&flow_id_node);
					memcpy(&(flow_id_node.vlan_rule), &(connection_node->vlan_rule), sizeof(rtk_tr142_vlan_rule_t));
					flow_id_node.action = action;

					wanInfo = rtk_tr142_waninfo_entry_get(ifIndex_node->ifIndex);
					if (wanInfo)
					{
						flow_id_node.ifInfo.ifIndex = ifIndex_node->ifIndex;
						flow_id_node.ifInfo.type = wanInfo->type;
						flow_id_node.ifInfo.vid = wanInfo->vid;
						flow_id_node.ifInfo.mvid = wanInfo->mvid;
						flow_id_node.ifInfo.pri = wanInfo->pri;
						
						if (flow_id_node.vlan_rule.usInnerTagAct.tagAction == OMCI_PON_WAN_VLAN_TAGIF_TRANSPARENT &&
							!(flow_id_node.vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT) &&
							!(flow_id_node.vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_OUTER_TAGIf_BIT) &&
							!(flow_id_node.vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT) &&
							!(flow_id_node.vlan_rule.dsFilterRule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT))
						{
							if (wanInfo->pri == -1 && wanInfo->vid == -1 && !(flow_id_node.vlan_rule.usFilterRule.filterMask & OMCI_DM_FILTER_INNER_TAGIf_BIT))
							{
								flow_id_node.vlan_rule.dsFilterRule.filterMask |= (OMCI_DM_FILTER_INNER_TAGIf_BIT | OMCI_DM_FILTER_OUTER_TAGIf_BIT);
								flow_id_node.vlan_rule.dsFilterRule.innerTagIf = 0;
								flow_id_node.vlan_rule.dsFilterRule.outerTagIf = 0;
							}
#if 0
							if (wanInfo->pri >= 0 && !(flow_id_node.vlan_rule.usFilterRule.filterMask & OMCI_DM_FILTER_INNER_PRI_BIT))
							{
								flow_id_node.vlan_rule.dsFilterRule.filterMask |= OMCI_DM_FILTER_INNER_PRI_BIT;
								flow_id_node.vlan_rule.dsFilterRule.innerTagPri = wanInfo->pri;
							}
#endif
							if (wanInfo->vid >= 0 && !(flow_id_node.vlan_rule.usFilterRule.filterMask & OMCI_DM_FILTER_INNER_VID_BIT))
							{
								flow_id_node.vlan_rule.dsFilterRule.filterMask |= OMCI_DM_FILTER_INNER_VID_BIT;
								flow_id_node.vlan_rule.dsFilterRule.innerTagVid = wanInfo->vid;
							}
						}
						
						flow_id_node.ifInfo.specific_rule = connection_node->specific_rule;
					}
					/* Count vlan rule priority for us and ds filter */
					flow_id_node.vlan_rule.usFilterRulePriority = rtk_tr142_count_rule_tagging_weight(flow_id_node.vlan_rule.usFilterRule);
					flow_id_node.vlan_rule.dsFilterRulePriority = rtk_tr142_count_rule_tagging_weight(flow_id_node.vlan_rule.dsFilterRule);

					ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_FLOW_ID, (void *)&flow_id_node);
					if (ret < 0)
					{
						TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] connectionId %d flowID set fail\n", __FUNCTION__, connectionId);
					}
				}
			}
		}
	}

	return ret;
}

int rtk_tr142_veip_info_set(omci_dm_veip_info_t *pVeipInfo)
{
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL, *waninfo_tmp = NULL;
	int updated = 0, ret = 0, nl_action = 0;

	if (pVeipInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_ERROR, "[%s] pVeipInfo is NULL!\n", __FUNCTION__);
		return (-1);
	}

	mutex_lock(&update_waninfo_lock);
	list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		if (veipinfo_node->veip_info.connectionId == pVeipInfo->connectionId) // Update existed VEIP
		{
			memcpy(&veipinfo_node->veip_info, pVeipInfo, sizeof(omci_dm_veip_info_t));
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Update connectionId %d\n", __FUNCTION__, pVeipInfo->connectionId);
			updated = 1;
			break;
		}
	}

	if (updated == 0) // Add a new VEIP
	{
		veipinfo_node = kmalloc(sizeof(rtk_tr142_veipinfo_list_t), GFP_KERNEL);
		if (veipinfo_node == NULL)
		{
			mutex_unlock(&update_waninfo_lock);
			return -1;
		}
		memset(veipinfo_node, 0, sizeof(rtk_tr142_veipinfo_list_t));

		memcpy(&veipinfo_node->veip_info, pVeipInfo, sizeof(omci_dm_veip_info_t));
		list_add_tail(&(veipinfo_node->list), &(g_rtk_tr142_veipinfo.list));
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Add connectionId %d\n", __FUNCTION__, pVeipInfo->connectionId);
	}
	
	if (veipinfo_node == NULL)
	{
		mutex_unlock(&update_waninfo_lock);
		return -1;
	}

	list_for_each_entry_safe(waninfo_node, waninfo_tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		//if (waninfo_node->isRuleCfg == 1) // ignore wan that has already matched
			//continue;

		if (rtk_tr142_veip_rule_match(&veipinfo_node->veip_info, waninfo_node->vid, waninfo_node->pri, waninfo_node->type, waninfo_node->omci_configured, waninfo_node->omci_if_id) != 1)
			continue;
		
		if (g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip == 1)
		{
			rtk_tr142_connection_specific_rule_for_wan(waninfo_node, NULL, TR142_ACTION_DELETE);
		}

		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] (veip connectionId %u) match (ifIndex %u)\n", __FUNCTION__, veipinfo_node->veip_info.connectionId, waninfo_node->ifIndex);

		// update the connection list first
		nl_action = rtk_tr142_connection_list_update(veipinfo_node, TR142_ACTION_ADD, waninfo_node, 0);

		// then get flow ID info
		ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_node->veip_info.connectionId, waninfo_node->ifIndex, TR142_ACTION_ADD);

		if (nl_action > TR142_NL_ACTION_NONE)
		{
			rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_node->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
		}
	}
	
	if (g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip == 1 && veipinfo_node->is_match_waninfo == 0
		&& rtk_tr142_veip_rule_check_match_specific(&veipinfo_node->veip_info))
	{
		rtk_tr142_connection_specific_rule_for_wan(NULL, veipinfo_node, TR142_ACTION_ADD);
	}

	if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
	{
		unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();
		//veipinfo_node = rtk_tr142_veip_entry_get(pVeipInfo->connectionId);

		if (/*veipinfo_node != NULL &&*/ veipinfo_node->is_match_waninfo == 0 && veipinfo_node->isRuleCfg == 0 && transparent_ifIndex > 0)
		{
			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] add transparent veip rule\n", __FUNCTION__);
			if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
			{
				rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_ADD);
				veipinfo_node->isRuleCfg |= TR142_RULE_TYPE_CF;
			}

			if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_SMUX)
			{
				ret = rtk_tr142_veip_transparent_flow_id_set(veipinfo_node, transparent_ifIndex, TR142_ACTION_ADD);
				if (ret >= 0)
				{
					veipinfo_node->isRuleCfg |= TR142_RULE_TYPE_SMUX;
				}
			}
			rtk_tr142_set_interface_carrier_by_ifIndex(transparent_ifIndex,  1 );
			rtk_tr142_veip_set_transparent_uni_port_type(transparent_ifIndex);
		}
	}

	mutex_unlock(&update_waninfo_lock);

	return 0;
}

int rtk_tr142_veip_info_del(unsigned int connectionId)
{
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL, *veipinfo_tmp = NULL;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL, *waninfo_tmp = NULL;
	int ret = 0, nl_action = 0;

	mutex_lock(&update_waninfo_lock);
	list_for_each_entry_safe(veipinfo_node, veipinfo_tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		if (veipinfo_node->veip_info.connectionId == connectionId)
		{
			list_for_each_entry_safe(waninfo_node, waninfo_tmp, &(g_rtk_tr142_waninfo.list), list)
			{
				if (rtk_tr142_veip_rule_match(&veipinfo_node->veip_info, waninfo_node->vid, waninfo_node->pri, waninfo_node->type, waninfo_node->omci_configured, waninfo_node->omci_if_id) != 1)
					continue;

				TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] (veip connectionId %u) match (ifIndex %u)\n", __FUNCTION__, veipinfo_node->veip_info.connectionId, waninfo_node->ifIndex);

				// get flow ID info first
				ret = rtk_tr142_connection_set_flow_id_by_connectionId(veipinfo_node->veip_info.connectionId, waninfo_node->ifIndex, TR142_ACTION_DELETE);

				// then delete the connection list
				nl_action = rtk_tr142_connection_list_update(veipinfo_node, TR142_ACTION_DELETE, waninfo_node, 0);

				if (nl_action > TR142_NL_ACTION_NONE)
				{
					rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_node->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
				}
			}

			if (g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip == 1)
			{
				rtk_tr142_connection_specific_rule_for_wan(NULL, veipinfo_node, TR142_ACTION_DELETE);
			}

			if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
			{
				unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();

				if (veipinfo_node->is_match_waninfo == 0 && veipinfo_node->isRuleCfg != 0 && transparent_ifIndex > 0)
				{
					TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] remove transparent veip rule\n", __FUNCTION__);
					if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
					{
						rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_DELETE);
						veipinfo_node->isRuleCfg &= ~(TR142_RULE_TYPE_CF);
					}

					if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_SMUX)
					{
						ret = rtk_tr142_veip_transparent_flow_id_set(veipinfo_node, transparent_ifIndex, TR142_ACTION_DELETE);
						if (ret >= 0)
						{
							veipinfo_node->isRuleCfg &= ~(TR142_RULE_TYPE_SMUX);
						}
					}

					rtk_tr142_veip_set_transparent_uni_port_type(transparent_ifIndex);
				}
			}

			TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Delete connectionId: %u\n", __FUNCTION__, connectionId);
			list_del(&veipinfo_node->list);
			kfree(veipinfo_node);
			break;
		}
	}
	mutex_unlock(&update_waninfo_lock);

	return 0;
}

int rtk_tr142_veip_info_free(void)
{
	rtk_tr142_veipinfo_list_t *node = NULL, *tmp = NULL;

	mutex_lock(&update_waninfo_lock);
	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] Free connectionId: %u\n", __FUNCTION__, node->veip_info.connectionId);
		list_del(&node->list);
		kfree(node);
	}
	mutex_unlock(&update_waninfo_lock);

	return 0;
}

int rtk_tr142_veip_rule_update_by_waninfo(rtk_tr142_waninfo_list_t *waninfo_entry, int action)
{
	rtk_tr142_veipinfo_list_t *node = NULL, *tmp = NULL;
	int ret = 0, waninfo_RuleCfg = 0, nl_action = 0;
	
	if(waninfo_entry == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] Error Argument !!\n", __FUNCTION__);
		return 0;
	}

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_veipinfo.list), list)
	{
		if (rtk_tr142_veip_rule_match(&node->veip_info, waninfo_entry->vid, waninfo_entry->pri, waninfo_entry->type, waninfo_entry->omci_configured, waninfo_entry->omci_if_id) != 1)
			continue;

		TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] (veip connectionId %u) match (ifIndex %u)\n", __FUNCTION__, node->veip_info.connectionId, waninfo_entry->ifIndex);

		if (action == TR142_ACTION_ADD)
		{
			if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
			{
				unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();

				if (node->is_match_waninfo == 0 && node->isRuleCfg != 0 && transparent_ifIndex > 0)
				{
					TR142_LOG(TR142_LOG_MOD_VEIP, TR142_LOG_LEVEL_INFO, "[%s] remove transparent veip rule\n", __FUNCTION__);
					if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_CF)
					{
						rtk_tr142_veip_cls_rule_set(node, TR142_ACTION_DELETE);
						node->isRuleCfg &= ~(TR142_RULE_TYPE_CF);
					}

					if (g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip & TR142_RULE_TYPE_SMUX)
					{
						ret = rtk_tr142_veip_transparent_flow_id_set(node, transparent_ifIndex, TR142_ACTION_DELETE);
						if (ret >= 0)
						{
							node->isRuleCfg &= ~(TR142_RULE_TYPE_SMUX);
						}
					}

					rtk_tr142_veip_set_transparent_uni_port_type(transparent_ifIndex);
				}
			}

			// update the connection list first
			nl_action = rtk_tr142_connection_list_update(node, action, waninfo_entry, 0);

			// then get flow ID info
			ret = rtk_tr142_connection_set_flow_id_by_connectionId(node->veip_info.connectionId, waninfo_entry->ifIndex, TR142_ACTION_ADD);
		}
		else if (action == TR142_ACTION_DELETE)
		{
			// get flow ID info first
			ret = rtk_tr142_connection_set_flow_id_by_connectionId(node->veip_info.connectionId, waninfo_entry->ifIndex, TR142_ACTION_DELETE);

			// then delete the connection list
			nl_action = rtk_tr142_connection_list_update(node, action, waninfo_entry, 0);
		}

		if (nl_action > TR142_NL_ACTION_NONE)
		{
			rtk_tr142_set_interface_carrier_by_ifIndex(waninfo_entry->ifIndex, (nl_action == TR142_NL_ACTION_CARRIER_ON) ? 1 : 0);
		}
	}
	
	if(g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip)
	{
		if (action == TR142_ACTION_ADD){
			if(waninfo_entry->isRuleCfg == 0)
				rtk_tr142_connection_specific_rule_for_wan(waninfo_entry, NULL, TR142_ACTION_ADD);
		}
		else
			rtk_tr142_connection_specific_rule_for_wan(waninfo_entry, NULL, action);
	}

	return waninfo_RuleCfg;
}



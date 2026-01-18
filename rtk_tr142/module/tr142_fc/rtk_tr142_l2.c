#include "rtk_tr142_module.h"

rtk_tr142_l2info_list_t g_rtk_tr142_l2info;

int rtk_tr142_l2_info_set(omci_dm_l2_info_t *pL2Info)
{
	rtk_tr142_l2info_list_t *l2info_node = NULL, *l2info_tmp = NULL;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL;
	rtk_tr142_nlmsg_l2_ctrl_t l2_ctrl_node;
	int ret = 0, updated = 0;
	rt_switch_devInfo_t *devInfo = NULL;
	unsigned int portmask = 0, rule_priority = 0;

	if (pL2Info == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_ERROR, "[%s] pL2Info is NULL!\n", __FUNCTION__);
		return (-1);
	}

	devInfo = kmalloc(sizeof(rt_switch_devInfo_t), GFP_KERNEL);
	if (devInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_ERROR, "[%s] devInfo kmalloc fail!\n", __FUNCTION__);
		return (-1);
	}

	ret = rt_switch_deviceInfo_get(devInfo);
	if (RT_ERR_OK != ret)
	{
		TR142_LOG(TR142_LOG_MOD_L2,TR142_LOG_LEVEL_ERROR,"%s() %d : init fail ret:%d", __FUNCTION__, __LINE__, ret);
		kfree(devInfo);
		return -1;
	}

	list_for_each_entry_safe(l2info_node, l2info_tmp, &(g_rtk_tr142_l2info.list), list)
	{
		if (l2info_node->l2_info.connectionId == pL2Info->connectionId) // Update existed PPTP
		{
			memcpy(&l2info_node->l2_info, pL2Info, sizeof(omci_dm_l2_info_t));
			TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] Update connectionId %d\n", __FUNCTION__, pL2Info->connectionId);
			updated = 1;
			break;
		}
	}

	if (updated == 0) // Add a new PPTP
	{
		l2info_node = kmalloc(sizeof(rtk_tr142_l2info_list_t), GFP_KERNEL);
		if (l2info_node == NULL)
		{
			kfree(devInfo);
			return -1;
		}
		TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] Add connectionId %d\n", __FUNCTION__, pL2Info->connectionId);
		
		memset(l2info_node, 0, sizeof(rtk_tr142_l2info_list_t));

		memcpy(&l2info_node->l2_info, pL2Info, sizeof(omci_dm_l2_info_t));
		list_add_tail(&(l2info_node->list), &(g_rtk_tr142_l2info.list));

		if (g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_CF)
		{
			if (pL2Info->direction == OMCI_RULE_DIR_ONLY_US || pL2Info->direction == OMCI_RULE_DIR_BOTH)
			{
				rule_priority = RTK_TR142_CLS_WEIGHT_PPTP+rtk_tr142_count_rule_tagging_weight(pL2Info->usFilterRule);
				rtk_tr142_cls_rule_add(pL2Info->connectionId, pL2Info->flowId, pL2Info->ingressPortMask, TR142_RULE_DIRECTION_US, pL2Info->dsPriorityAct, pL2Info->dsPriority, pL2Info->usFilterRule, pL2Info->usOuterTagAct, pL2Info->usInnerTagAct, rule_priority);
			}
			if (pL2Info->direction == OMCI_RULE_DIR_ONLY_DS || pL2Info->direction == OMCI_RULE_DIR_BOTH)
			{
				rule_priority = RTK_TR142_CLS_WEIGHT_PPTP+rtk_tr142_count_rule_tagging_weight(pL2Info->dsFilterRule);
				portmask = pL2Info->ingressPortMask;
				// for SFU local in out packet , CF rule will influence unicast packet to CPU port
				// So need add cpu port in CF rule for lut lookup 
				portmask |= (1<<devInfo->cpuPort);
				rtk_tr142_cls_rule_add(pL2Info->connectionId, pL2Info->flowId, portmask, TR142_RULE_DIRECTION_DS, pL2Info->dsPriorityAct, pL2Info->dsPriority, pL2Info->dsFilterRule, pL2Info->dsOuterTagAct, pL2Info->dsInnerTagAct, rule_priority);
			}
		}

		if (g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_SMUX)
		{
			memset(&l2_ctrl_node, 0, sizeof(rtk_tr142_nlmsg_l2_ctrl_t));
			l2_ctrl_node.action = TR142_ACTION_ADD;
			l2_ctrl_node.connectionId = pL2Info->connectionId;
			l2_ctrl_node.vlan_rule.direction = pL2Info->direction;
			l2_ctrl_node.flowId = pL2Info->flowId;
			l2_ctrl_node.dsPriority= pL2Info->dsPriority;
			l2_ctrl_node.dsPriorityAct= pL2Info->dsPriorityAct;
			if (pL2Info->direction == OMCI_RULE_DIR_ONLY_US || pL2Info->direction == OMCI_RULE_DIR_BOTH)
			{
				/* Count vlan rule priority for us filter */
				l2_ctrl_node.vlan_rule.usFilterRulePriority = rtk_tr142_count_rule_tagging_weight(pL2Info->usFilterRule);
				memcpy(&(l2_ctrl_node.vlan_rule.usFilterRule), &(pL2Info->usFilterRule), sizeof(omci_dm_filter_rule_t));
				memcpy(&(l2_ctrl_node.vlan_rule.usOuterTagAct), &(pL2Info->usOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
				memcpy(&(l2_ctrl_node.vlan_rule.usInnerTagAct), &(pL2Info->usInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
			}

			if (pL2Info->direction == OMCI_RULE_DIR_ONLY_DS || pL2Info->direction == OMCI_RULE_DIR_BOTH)
			{
				/* Count vlan rule priority for ds filter */
				l2_ctrl_node.vlan_rule.dsFilterRulePriority = rtk_tr142_count_rule_tagging_weight(pL2Info->dsFilterRule);
				memcpy(&(l2_ctrl_node.vlan_rule.dsFilterRule), &(pL2Info->dsFilterRule), sizeof(omci_dm_filter_rule_t));
				memcpy(&(l2_ctrl_node.vlan_rule.dsOuterTagAct), &(pL2Info->dsOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
				memcpy(&(l2_ctrl_node.vlan_rule.dsInnerTagAct), &(pL2Info->dsInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
				l2_ctrl_node.dsPriority = pL2Info->dsPriority;
			}
			
			l2_ctrl_node.ingressPortMask = pL2Info->ingressPortMask;
			l2_ctrl_node.briIdx = pL2Info->briIdx;
			ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_L2, (void *)&l2_ctrl_node);
			if (ret < 0)
			{
				TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_ERROR, "[%s] connectionId %d to TR142_app set fail\n", __FUNCTION__, l2_ctrl_node.connectionId);
			}
		}
	}
	kfree(devInfo);

	if (!list_empty(&(g_rtk_tr142_l2info.list)))
	{
		list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
		{
			list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
			{
				waninfo_node = rtk_tr142_waninfo_entry_get(ifIndex_node->ifIndex);
				if (waninfo_node)
				{
					if (waninfo_node->type == OMCI_MODE_BRIDGE)
					{
						veipinfo_node = rtk_tr142_veip_entry_get(connection_node->connectionId);
						if (veipinfo_node)
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_ADD);
							break;
						}
					}
				}
			}
		}
	}

	return 0;
}

int rtk_tr142_l2_info_del(unsigned int connectionId)
{
	rtk_tr142_l2info_list_t *l2info_node = NULL, *l2info_tmp = NULL;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
	rtk_tr142_veipinfo_list_t *veipinfo_node = NULL;
	rtk_tr142_waninfo_list_t *waninfo_node = NULL;
	rtk_tr142_nlmsg_l2_ctrl_t l2_ctrl_node;
	omci_dm_l2_info_t *pL2Info;
	int ret = 0;
	rt_switch_devInfo_t *devInfo = NULL;

	devInfo = kmalloc(sizeof(rt_switch_devInfo_t), GFP_KERNEL);
	if (devInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_ERROR, "[%s] devInfo kmalloc fail!\n", __FUNCTION__);
		return (-1);
	}

	ret = rt_switch_deviceInfo_get(devInfo);
	if (RT_ERR_OK != ret)
	{
		TR142_LOG(TR142_LOG_MOD_L2,TR142_LOG_LEVEL_ERROR,"%s() %d : init fail ret:%d", __FUNCTION__, __LINE__, ret);
		kfree(devInfo);
		return -1;
	}
	
	list_for_each_entry_safe(l2info_node, l2info_tmp, &(g_rtk_tr142_l2info.list), list)
	{
		if (l2info_node->l2_info.connectionId == connectionId)
		{
			TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] Delete connectionId: %u\n", __FUNCTION__, connectionId);

			pL2Info = &(l2info_node->l2_info);
			if(pL2Info)
			{
				if (g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_CF)
				{
					rtk_tr142_cls_rule_delete(connectionId);
				}
			
				if (g_rtk_tr142_ctrl.rule_type_for_pptp & TR142_RULE_TYPE_SMUX)
				{
					memset(&l2_ctrl_node, 0, sizeof(rtk_tr142_nlmsg_l2_ctrl_t));
					l2_ctrl_node.action = TR142_ACTION_DELETE;
					l2_ctrl_node.connectionId = pL2Info->connectionId;
					l2_ctrl_node.vlan_rule.direction = pL2Info->direction;
					l2_ctrl_node.flowId = pL2Info->flowId;
					if(pL2Info->direction == OMCI_RULE_DIR_ONLY_US || pL2Info->direction == OMCI_RULE_DIR_BOTH)
					{
						memcpy(&(l2_ctrl_node.vlan_rule.usFilterRule), &(pL2Info->usFilterRule), sizeof(omci_dm_filter_rule_t));
						memcpy(&(l2_ctrl_node.vlan_rule.usOuterTagAct), &(pL2Info->usOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
						memcpy(&(l2_ctrl_node.vlan_rule.usInnerTagAct), &(pL2Info->usInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
					}

					if(pL2Info->direction == OMCI_RULE_DIR_ONLY_DS || pL2Info->direction == OMCI_RULE_DIR_BOTH)
					{
						memcpy(&(l2_ctrl_node.vlan_rule.dsFilterRule), &(pL2Info->dsFilterRule), sizeof(omci_dm_filter_rule_t));
						memcpy(&(l2_ctrl_node.vlan_rule.dsOuterTagAct), &(pL2Info->dsOuterTagAct), sizeof(omci_pon_wan_vlan_action_t));
						memcpy(&(l2_ctrl_node.vlan_rule.dsInnerTagAct), &(pL2Info->dsInnerTagAct), sizeof(omci_pon_wan_vlan_action_t));
						l2_ctrl_node.dsPriority = pL2Info->dsPriority;
					}
					
					l2_ctrl_node.ingressPortMask = pL2Info->ingressPortMask;
					l2_ctrl_node.briIdx = pL2Info->briIdx;
					ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_L2, (void *)&l2_ctrl_node);
					if (ret < 0)
					{
						TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_ERROR, "[%s] connectionId %d to TR142_app set fail\n", __FUNCTION__, l2_ctrl_node.connectionId);
					}
				}
			}

			list_del(&l2info_node->list);
			kfree(l2info_node);
			break;
		}
	}

	kfree(devInfo);

	if (list_empty(&(g_rtk_tr142_l2info.list)))
	{
		list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
		{
			list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(connection_node->ifIndex_list), list)
			{
				waninfo_node = rtk_tr142_waninfo_entry_get(ifIndex_node->ifIndex);
				if (waninfo_node)
				{
					if (waninfo_node->type == OMCI_MODE_BRIDGE)
					{
						veipinfo_node = rtk_tr142_veip_entry_get(connection_node->connectionId);
						if (veipinfo_node)
						{
							rtk_tr142_veip_cls_rule_set(veipinfo_node, TR142_ACTION_DELETE);
							break;
						}
					}
				}
			}
		}
	}

	return 0;
}

int rtk_tr142_l2_info_free(void)
{
	rtk_tr142_l2info_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_l2info.list), list)
	{
		TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] Free connectionId: %u\n", __FUNCTION__, node->l2_info.connectionId);
		list_del(&node->list);
		kfree(node);
	}

	return 0;
}

static int rtk_tr142_cls_filter_rule_add(rt_cls_filter_rule_t *pclsfilterRule, omci_dm_filter_rule_t filter_rule)
{
	pclsfilterRule->filterMask     = filter_rule.filterMask;
	pclsfilterRule->flowId         = filter_rule.flowId;
	pclsfilterRule->outerTagIf     = filter_rule.outerTagIf;
	pclsfilterRule->innerTagIf     = filter_rule.innerTagIf;
	pclsfilterRule->outerTagTpid   = filter_rule.outerTagTpid;
 	pclsfilterRule->outerTagVid    = filter_rule.outerTagVid;
 	pclsfilterRule->outerTagPri    = filter_rule.outerTagPri;
 	pclsfilterRule->outerTagDei    = filter_rule.outerTagDei;
 	pclsfilterRule->innerTagTpid   = filter_rule.innerTagTpid;
 	pclsfilterRule->innerTagVid    = filter_rule.innerTagVid;
 	pclsfilterRule->innerTagPri    = filter_rule.innerTagPri;
 	pclsfilterRule->innerTagDei    = filter_rule.innerTagDei;
 	pclsfilterRule->etherType      = filter_rule.etherType;
	memcpy(pclsfilterRule->dscp,filter_rule.dscp, sizeof(unsigned char)*8);
	pclsfilterRule->egressPortMask = filter_rule.egressPortMask;

	return 0;
}

static int rtk_tr142_cls_tag_action_add(rt_cls_rule_action_t *pclsruleAction, omci_pon_wan_vlan_action_t tag_action)
{
	pclsruleAction->tagAction     = tag_action.tagAction;
	pclsruleAction->tagTpidAction = tag_action.tagTpidAction;
	pclsruleAction->tagVidAction  = tag_action.tagVidAction;
	pclsruleAction->tagPriAction  = tag_action.tagPriAction;
	pclsruleAction->tagDeiAction  = tag_action.tagDeiAction;
	pclsruleAction->assignedTpid  = tag_action.assignedTpid;
	pclsruleAction->assignedVid   = tag_action.assignedVid;
	pclsruleAction->assignedPri   = tag_action.assignedPri;
	pclsruleAction->assignedDei   = tag_action.assignedDei;

	return 0;
}

int rtk_tr142_cls_rule_add(unsigned int connectionId, unsigned int flowId, unsigned int ingressportmask, int direction, int dsPriAct, unsigned int dsPri, omci_dm_filter_rule_t filter_rule, omci_pon_wan_vlan_action_t outerTagAct, omci_pon_wan_vlan_action_t innerTagAct, unsigned int rulePriority)
{
	rt_cls_rule_t ClsRule;
	memset(&ClsRule, 0, sizeof(ClsRule));
	ClsRule.index = connectionId;
	ClsRule.flowId = flowId;
	ClsRule.direction = direction;
	ClsRule.ingressPortMask = ingressportmask;
	ClsRule.dsPriAct = dsPriAct;
	ClsRule.dsPri = dsPri;
	ClsRule.rulePriority = rulePriority;
	TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] index:%u, flowid:%u, ingressportmask:%d, %s, dsPriAct:%d, dsPri:%d, rulePriority:%d\n", __FUNCTION__, ClsRule.index, ClsRule.flowId, ClsRule.ingressPortMask, (direction == TR142_RULE_DIRECTION_US) ? "DIR_US" : "DIR_DS",dsPriAct,dsPri, rulePriority);
	rtk_tr142_cls_filter_rule_add(&ClsRule.filterRule, filter_rule);
	rtk_tr142_cls_tag_action_add(&ClsRule.outerTagAct, outerTagAct);
	rtk_tr142_cls_tag_action_add(&ClsRule.innerTagAct, innerTagAct);
	if((direction == TR142_RULE_DIRECTION_DS) && (g_rtk_tr142_ctrl.ds_ignore_pbit == 1))
	{
		ClsRule.filterRule.filterMask &= ~(OMCI_DM_FILTER_INNER_PRI_BIT|OMCI_DM_FILTER_OUTER_PRI_BIT);
		ClsRule.filterRule.outerTagPri = 0;
		ClsRule.filterRule.innerTagPri = 0;
	}
	rt_cls_rule_add(&ClsRule);
	//rt_misc find vlanGroupMacLimit port 0 vlan 100

	return 0;
}

int rtk_tr142_cls_rule_delete(unsigned int connectionId)
{
	TR142_LOG(TR142_LOG_MOD_L2, TR142_LOG_LEVEL_INFO, "[%s] index:%u\n", __FUNCTION__, connectionId);
	rt_cls_rule_delete(connectionId);

	return 0;
}

int rtk_tr142_qos_dscp2pbit_set(omci_dm_qos_dscp2pbit_t *pDscp2PbitTable)
{
	rtk_tr142_nlmsg_dscp2pbit_ctrl_t dscp2pbit_ctrl_node;
	rt_qos_dscp2Pbit_t Dscp2PbitTbl;
	int ret = 0;
	dscp2pbit_ctrl_node.ifIndex = 0;
	memcpy(dscp2pbit_ctrl_node.dscp,pDscp2PbitTable->dscp, sizeof(unsigned char)*OMCI_DM_MAX_DSCP_NUM);
	memcpy(Dscp2PbitTbl.dscp,pDscp2PbitTable->dscp, sizeof(unsigned char)*OMCI_DM_MAX_DSCP_NUM);
	ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_DSCP2PBIT, (void *)&dscp2pbit_ctrl_node);
	ret |= rt_qos_dscp2pbit_set(&Dscp2PbitTbl);
	return ret;
}

int rtk_tr142_vlanGroupMacLimit_add(unsigned int portId, int limiter, int *vlanGroupId)
{
	return rt_misc_vlanGroupMacLimit_add(portId, limiter, vlanGroupId);
}

int rtk_tr142_vlanGroupMacLimit_set(int vlanGroupId, int vid, int limiter)
{
	return rt_misc_vlanGroupMacLimit_set(vlanGroupId, vid, limiter);
}

int rtk_tr142_vlanGroupMacLimit_del(int vlanGroupId, int vid)
{
	return rt_misc_vlanGroupMacLimit_del(vlanGroupId, vid);
}


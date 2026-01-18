#include "rtk_tr142_module.h"

rtk_tr142_mc_bcinfo_list_t g_rtk_tr142_mc_bcinfo;

unsigned int rtk_tr142_mc_bc_rule_count(void)
{
	unsigned int rule_count = 0;
	rtk_tr142_mc_bcinfo_list_t *mc_bcinfo_node = NULL, *mc_bcinfo_tmp = NULL;
	list_for_each_entry_safe(mc_bcinfo_node, mc_bcinfo_tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		rule_count++;
	}
	return rule_count;
}

int rtk_tr142_set_mcast_rule(omci_dm_ds_bc_mc_info_t *pMCASTInfo, int action)
{
	int ret = 0;
	rtk_tr142_nlmsg_mcast_ctrl_t mcast_node;
	memset(&mcast_node, 0, sizeof(rtk_tr142_nlmsg_mcast_ctrl_t));
	mcast_node.connectionId = pMCASTInfo->connectionId;
	mcast_node.isMcRule = pMCASTInfo->isMcRule;
	mcast_node.dsPriority= pMCASTInfo->dsPriority;
	mcast_node.dsPriorityAct= pMCASTInfo->dsPriorityAct;
	mcast_node.flowId= pMCASTInfo->filterRule.flowId;
	memcpy(&(mcast_node.vlan_rule.dsFilterRule), &(pMCASTInfo->filterRule), sizeof(omci_dm_filter_rule_t));
	memcpy(&(mcast_node.vlan_rule.dsOuterTagAct), &(pMCASTInfo->outerTagAct), sizeof(omci_pon_wan_vlan_action_t));
	memcpy(&(mcast_node.vlan_rule.dsInnerTagAct), &(pMCASTInfo->innerTagAct), sizeof(omci_pon_wan_vlan_action_t));
	mcast_node.action = action;
	ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_MCAST, (void *)&mcast_node);
	return ret;
}

int rtk_tr142_mc_bc_info_set(omci_dm_ds_bc_mc_info_t *pMCASTInfo)
{
	rtk_tr142_mc_bcinfo_list_t *mc_bcinfo_node = NULL, *mc_bcinfo_tmp = NULL;
	int updated = 0;
	if (pMCASTInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] pMCASTInfo is NULL!\n", __FUNCTION__);
		return (-1);
	}
	rtk_tr142_set_mcast_rule(pMCASTInfo,TR142_ACTION_ADD);
	list_for_each_entry_safe(mc_bcinfo_node, mc_bcinfo_tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		if (mc_bcinfo_node->mc_bc_info.connectionId== pMCASTInfo->connectionId) // Update existed MCAST
		{
			memcpy(&mc_bcinfo_node->mc_bc_info, pMCASTInfo, sizeof(omci_dm_ds_bc_mc_info_t));
			TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] Update connectionId %d\n", __FUNCTION__, pMCASTInfo->connectionId);
			updated = 1;
			break;
		}
	}

	if (updated == 0) // Add a new MCAST
	{
		mc_bcinfo_node = kmalloc(sizeof(rtk_tr142_mc_bcinfo_list_t), GFP_KERNEL);
		if (mc_bcinfo_node == NULL)
		{
			return -1;
		}
		memset(mc_bcinfo_node, 0, sizeof(rtk_tr142_mc_bcinfo_list_t));

		memcpy(&mc_bcinfo_node->mc_bc_info, pMCASTInfo, sizeof(omci_dm_ds_bc_mc_info_t));
		
		list_add_tail(&(mc_bcinfo_node->list), &(g_rtk_tr142_mc_bcinfo.list));
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] Add connectionId %d\n", __FUNCTION__, pMCASTInfo->connectionId);
	}

	return 0;
}

int rtk_tr142_mc_bc_info_del(unsigned int connectionId)
{
	rtk_tr142_mc_bcinfo_list_t *mc_bcinfo_node = NULL, *mc_bcinfo_tmp = NULL;

	list_for_each_entry_safe(mc_bcinfo_node, mc_bcinfo_tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		if (mc_bcinfo_node->mc_bc_info.connectionId == connectionId)
		{
			rtk_tr142_set_mcast_rule(&(mc_bcinfo_node->mc_bc_info),TR142_ACTION_DELETE);	
			TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] Delete connectionId: %u\n", __FUNCTION__, connectionId);
			list_del(&mc_bcinfo_node->list);
			kfree(mc_bcinfo_node);
			break;
		}
	}

	return 0;
}

int rtk_tr142_mc_bc_info_free(void)
{
	rtk_tr142_mc_bcinfo_list_t *node = NULL, *tmp = NULL;

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] Free connectionId: %u\n", __FUNCTION__, node->mc_bc_info.connectionId);
		list_del(&node->list);
		kfree(node);
	}

	return 0;
}

int rtk_tr142_mc_bc_rule_update_by_waninfo(unsigned int ifIndex, int action, int vid, int pri, int type, int mvid)
{
	int ret;
	rtk_tr142_nlmsg_mcast_ctrl_t mcast_node;
	rtk_tr142_waninfo_list_t *wanInfo = rtk_tr142_waninfo_entry_get(ifIndex);
	
	TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] %s rule to ifIndex(%u)\n", __FUNCTION__, 
						(action)?"add":"remove", ifIndex);
	memset(&mcast_node, 0, sizeof(rtk_tr142_nlmsg_mcast_ctrl_t));
	mcast_node.action = action;
	mcast_node.ifIndex = ifIndex;
	if(wanInfo) {
		mcast_node.ifInfo.ifIndex = wanInfo->ifIndex;
		mcast_node.ifInfo.type = wanInfo->type;
		mcast_node.ifInfo.vid = wanInfo->vid;
		mcast_node.ifInfo.mvid = wanInfo->mvid;
		mcast_node.ifInfo.pri = wanInfo->pri;
	}
	ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_MCAST, (void *)&mcast_node);
	if (ret < 0)
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] Fail to %s rule to ifIndex(%u)\n", __FUNCTION__, 
					(action)?"add":"remove", ifIndex);
	
#if 0	
	int wanPhyPort = -1;
	omci_dm_ds_bc_mc_info_t *pMCASTInfo;
	rtk_tr142_mc_bcinfo_list_t *mc_bcinfo_node = NULL, *mc_bcinfo_tmp = NULL;

#if defined(CONFIG_COMMON_RT_API)
	if (rt_switch_phyPortId_get(LOG_PORT_PON, &wanPhyPort) != 0)
	{
		TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] Cannot get PON phy port\n", __FUNCTION__);
		return -1;
	}
#endif
	TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] Get PON phy port, wanPhyPort = %d\n", __FUNCTION__, wanPhyPort);

	list_for_each_entry_safe(mc_bcinfo_node, mc_bcinfo_tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
	{
		pMCASTInfo = &(mc_bcinfo_node->mc_bc_info);
		//if (!(pMCASTInfo->filterRule.filterMask & OMCI_DM_FILTER_EGRESS_PORT_BIT) ||
		//	(pMCASTInfo->filterRule.egressPortMask & 1<<wanPhyPort)) 
		{
			TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_INFO, "[%s] %s rule to ifIndex(0x%x) for connectionId(%d)\n", __FUNCTION__, 
						(action)?"add":"remove", ifIndex, pMCASTInfo->connectionId);
			memset(&mcast_node, 0, sizeof(rtk_tr142_nlmsg_mcast_ctrl_t));
			mcast_node.connectionId = pMCASTInfo->connectionId;
			mcast_node.flowId= pMCASTInfo->filterRule.flowId;
			memcpy(&(mcast_node.vlan_rule.dsFilterRule), &(pMCASTInfo->filterRule), sizeof(omci_dm_filter_rule_t));
			memcpy(&(mcast_node.vlan_rule.dsOuterTagAct), &(pMCASTInfo->outerTagAct), sizeof(omci_pon_wan_vlan_action_t));
			memcpy(&(mcast_node.vlan_rule.dsInnerTagAct), &(pMCASTInfo->innerTagAct), sizeof(omci_pon_wan_vlan_action_t));
			mcast_node.action = action;
			mcast_node.ifIndex = ifIndex;
			ret = rtk_tr142_nl_send_msg(RTK_TR142_NLMSG_CMD_MCAST, (void *)&mcast_node);
			if (ret < 0)
				TR142_LOG(TR142_LOG_MOD_MCAST, TR142_LOG_LEVEL_ERROR, "[%s] Fail to %s rule to ifIndex(0x%x) for connectionId(%d)\n", __FUNCTION__, 
							(action)?"add":"remove", ifIndex, pMCASTInfo->connectionId);
		}
	}
#endif
	return 0;
}

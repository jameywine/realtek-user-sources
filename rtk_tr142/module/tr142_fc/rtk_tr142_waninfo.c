#include "rtk_tr142_module.h"

rtk_tr142_waninfo_list_t g_rtk_tr142_waninfo;

rtk_tr142_waninfo_list_t *rtk_tr142_waninfo_entry_get(unsigned int ifIndex)
{
	rtk_tr142_waninfo_list_t *waninfo_node = NULL, *waninfo_tmp = NULL;
	list_for_each_entry_safe(waninfo_node, waninfo_tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		if (waninfo_node->ifIndex == ifIndex)
		{
			return waninfo_node;
		}
	}

	return NULL;
}

int rtk_tr142_waninfo_update(unsigned int ifIndex, int action, int vid, int pri, int type, int mvid, unsigned char omci_configured, int omci_if_id)
{
	rtk_tr142_waninfo_list_t *node = NULL, *tmp = NULL;
	int ret = 0, found = 0;
	TR142_LOG(TR142_LOG_MOD_WANINFO, TR142_LOG_LEVEL_INFO, "[%s] %s ifIndex[%u], vid = %d, pri = %d, type = %d, mvid = %d, omci_configured = %d, omci_if_id = %d\n", __FUNCTION__, (action == 0) ? "Delete":"Add", ifIndex, vid, pri, type, mvid, omci_configured, omci_if_id);

	mutex_lock(&update_waninfo_lock);

	if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
	{
		unsigned int transparent_ifIndex = rtk_tr142_veip_get_transparent_ifIndex();
		if (ifIndex == transparent_ifIndex && action == TR142_ACTION_DELETE)
		{
			rtk_tr142_apply_tr247_set_rule_for_unmatched_veip(0);
		}
	}

	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		if (node->ifIndex == ifIndex) // Update existed WAN
		{
			found = 1;
			break;
		}
	}

	if (found == 0)
	{
		if (action == TR142_ACTION_ADD) // Add a new WAN
		{
			node = kmalloc(sizeof(rtk_tr142_waninfo_list_t), GFP_KERNEL);
			if (node == NULL)
			{
				mutex_unlock(&update_waninfo_lock);
				return -ENOMEM;
			}
			memset(node, 0, sizeof(rtk_tr142_waninfo_list_t));
			node->ifIndex = ifIndex;
			list_add_tail(&(node->list), &(g_rtk_tr142_waninfo.list));
			found = 1;
		}
		else
		{
			node = NULL;
		}
	}

	if (node == NULL)
	{
		mutex_unlock(&update_waninfo_lock);
		return -EINVAL;
	}

	if (action != TR142_ACTION_DELETE)
	{
		node->vid = vid;
		node->mvid = mvid;
		node->pri = pri;
		node->type = type;
		node->omci_configured = omci_configured;
		node->omci_if_id = omci_if_id;
	}

	ret = rtk_tr142_veip_rule_update_by_waninfo(node, action);

	if (g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip == 1)
	{
		rtk_tr142_apply_tr247_set_rule_for_unmatched_veip(1);
	}

	//for BCMC
	rtk_tr142_mc_bc_rule_update_by_waninfo(ifIndex, action, node->vid, node->pri, node->type, node->mvid);

	if (action == TR142_ACTION_DELETE)
	{
		list_del(&node->list);
		kfree(node);
	}

	mutex_unlock(&update_waninfo_lock);

	return 0;
}

int rtk_tr142_waninfo_free(void)
{
	rtk_tr142_waninfo_list_t *node = NULL, *tmp = NULL;

	mutex_lock(&update_waninfo_lock);
	list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_waninfo.list), list)
	{
		TR142_LOG(TR142_LOG_MOD_WANINFO, TR142_LOG_LEVEL_INFO, "[%s] Free node: ifIndex[%u]\n", __FUNCTION__, node->ifIndex);
		list_del(&node->list);
		kfree(node);
	}
	mutex_unlock(&update_waninfo_lock);

	return 0;
}


#include "rtk_tr142_module.h"

rtk_tr142_qos_queues_t g_rtk_tr142_qosinfo;

int rtk_tr142_qos_queue_info_update(rtk_tr142_qos_queues_t *pQueueInfo)
{
	int i = 0, need_update = 0, old_queue_num = 0, current_queue_num = 0;
	rtk_tr142_connection_list_t *connection_node = NULL, *connection_tmp = NULL;
	unsigned int flowId = 0;

	if (pQueueInfo == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_ERROR, "[%s] pQueueInfo is NULL\n", __FUNCTION__);
		return (-1);
	}

	mutex_lock(&update_waninfo_lock);

	old_queue_num = rtk_tr142_qos_get_queue_num();

	if (g_rtk_tr142_qosinfo.qos_Enable != pQueueInfo->qos_Enable)
	{
		g_rtk_tr142_qosinfo.qos_Enable = pQueueInfo->qos_Enable;
		need_update = 1;
	}

	if (g_rtk_tr142_qosinfo.qos_user_QueueNum != pQueueInfo->qos_user_QueueNum)
	{
		g_rtk_tr142_qosinfo.qos_user_QueueNum = pQueueInfo->qos_user_QueueNum;
		need_update = 1;
	}

	if (g_rtk_tr142_qosinfo.qos_omci_QueueNum != pQueueInfo->qos_omci_QueueNum)
	{
		g_rtk_tr142_qosinfo.qos_omci_QueueNum = pQueueInfo->qos_omci_QueueNum;
		need_update = 1;
	}

	for (i = 0; i < pQueueInfo->qos_user_QueueNum; i++)
	{
		if (g_rtk_tr142_qosinfo.queue[i].enable != pQueueInfo->queue[i].enable)
		{
			g_rtk_tr142_qosinfo.queue[i].enable = pQueueInfo->queue[i].enable;
			need_update = 1;
		}

		if (g_rtk_tr142_qosinfo.queue[i].type != pQueueInfo->queue[i].type)
		{
			g_rtk_tr142_qosinfo.queue[i].type = pQueueInfo->queue[i].type;
			need_update = 1;
		}

		if (g_rtk_tr142_qosinfo.queue[i].priority != pQueueInfo->queue[i].priority)
		{
			g_rtk_tr142_qosinfo.queue[i].priority = pQueueInfo->queue[i].priority;
			need_update = 1;
		}

		if (g_rtk_tr142_qosinfo.queue[i].weight != pQueueInfo->queue[i].weight)
		{
			g_rtk_tr142_qosinfo.queue[i].weight = pQueueInfo->queue[i].weight;
			need_update = 1;
		}

		if (g_rtk_tr142_qosinfo.queue[i].pir != pQueueInfo->queue[i].pir)
		{
			g_rtk_tr142_qosinfo.queue[i].pir = pQueueInfo->queue[i].pir;
			need_update = 1;
		}

		if (g_rtk_tr142_qosinfo.queue[i].cir != pQueueInfo->queue[i].cir)
		{
			g_rtk_tr142_qosinfo.queue[i].cir = pQueueInfo->queue[i].cir;
			need_update = 1;
		}
	}

	/* reset remaining queue */
	for ( ; i < WAN_PONMAC_QUEUE_MAX; i++)
	{
		if (g_rtk_tr142_qosinfo.queue[i].enable != 0)
		{
			g_rtk_tr142_qosinfo.queue[i].enable = 0;
			need_update = 1;
		}
		g_rtk_tr142_qosinfo.queue[i].type = 0;
		g_rtk_tr142_qosinfo.queue[i].priority = 0;
		g_rtk_tr142_qosinfo.queue[i].weight = 0;
		g_rtk_tr142_qosinfo.queue[i].pir = 0;
		g_rtk_tr142_qosinfo.queue[i].cir = 0;
	}

	if (need_update == 1)
	{
		current_queue_num = rtk_tr142_qos_get_queue_num();

		/* delete old flow ID mapping */
		if (old_queue_num != current_queue_num)
		{
			rtk_tr142_connection_set_flow_id_by_connectionId((-1), 0, TR142_ACTION_DELETE);
		}

		/* update queue config */
		list_for_each_entry_safe(connection_node, connection_tmp, &(g_rtk_tr142_connection_list.list), list)
		{
			flowId = connection_node->flow_qos_config[0].flowId;
			rtk_tr142_qos_flow_expand(connection_node, flowId, TR142_ACTION_UPDATE);
		}

		/* add new flow ID mapping */
		if (old_queue_num != current_queue_num)
		{
			rtk_tr142_connection_set_flow_id_by_connectionId((-1), 0, TR142_ACTION_ADD);
		}
	}

	mutex_unlock(&update_waninfo_lock);
	return 0;
}

int rtk_tr142_qos_get_queue_num(void)
{
	if (g_rtk_tr142_qosinfo.qos_Enable == 0)
		return 1;
	else if (g_rtk_tr142_qosinfo.qos_user_QueueNum == 0 && g_rtk_tr142_qosinfo.qos_omci_QueueNum == 0)
		return 1;
	else if (g_rtk_tr142_qosinfo.qos_user_QueueNum == 0)
		return g_rtk_tr142_qosinfo.qos_omci_QueueNum;
	else if (g_rtk_tr142_qosinfo.qos_omci_QueueNum == 0)
		return g_rtk_tr142_qosinfo.qos_user_QueueNum;
	else
		return (g_rtk_tr142_qosinfo.qos_user_QueueNum > g_rtk_tr142_qosinfo.qos_omci_QueueNum) ? g_rtk_tr142_qosinfo.qos_omci_QueueNum : g_rtk_tr142_qosinfo.qos_user_QueueNum;
}

static int weight_gcd(int wr1, int wr2)
{
	if (wr1 < wr2)
	{
		return weight_gcd(wr2, wr1);
	}
	else if (wr2 == 0)
	{
		return wr1;
	}
	else
	{
		return weight_gcd(wr2, (wr1 % wr2));
	}
}

static int rtk_tr142_qos_get_weight_gcd(void)
{
	int i = 0, gcdBase = 100;
	int current_queue_num = rtk_tr142_qos_get_queue_num();

	for (i = 0; i < current_queue_num; i++)
	{
		if ((g_rtk_tr142_qosinfo.queue[i].type == WFQ_WRR_PRIORITY) && (g_rtk_tr142_qosinfo.queue[i].weight > 0))
		{
			gcdBase = weight_gcd(gcdBase, g_rtk_tr142_qosinfo.queue[i].weight);
		}
	}

	TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_INFO, "[%s] gcdBase is %d\n", __FUNCTION__, gcdBase);
	return gcdBase;
}

int rtk_tr142_qos_get_queue_config(omci_dm_flow_config_t *pflow_qos_config, int current_queue_num)
{
	int i = 0;
	int gcdBase = rtk_tr142_qos_get_weight_gcd();
	if (gcdBase == 0) gcdBase = 1;

	if (pflow_qos_config == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_ERROR, "[%s] pflow_qos_config is NULL\n", __FUNCTION__);
		return (-1);
	}

	for (i = 0; i < current_queue_num; i++)
	{
		if (g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].type == STRICT_PRIORITY)
			pflow_qos_config[i].priority = (current_queue_num - g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].priority); /* 0~7, 0=>MIN, 7=>MAX */
		else
			pflow_qos_config[i].priority = i; /* separate T-CONT queue id */

		pflow_qos_config[i].pir = (g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].pir == -1) ? TR142_QUEUE_UNLIMITED_RATE : g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].pir;
		pflow_qos_config[i].cir = g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].cir;
		pflow_qos_config[i].scheduleType = (g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].type == STRICT_PRIORITY) ? TR142_QUEUE_SCHEDULE_TYPE_SP : TR142_QUEUE_SCHEDULE_TYPE_WRR;
		pflow_qos_config[i].Weight = (g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].weight / gcdBase);
		if (g_rtk_tr142_qosinfo.queue[current_queue_num-i-1].type == WFQ_WRR_PRIORITY && pflow_qos_config[i].Weight == 0)
			pflow_qos_config[i].Weight = 1;
	}

	return 0;
}

int rtk_tr142_qos_compare_queue_config(omci_dm_flow_config_t *config1, omci_dm_flow_config_t *config2, int do_update)
{
	int is_different = 0;

	if (config1 == NULL || config2 == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_ERROR, "[%s] config is NULL\n", __FUNCTION__);
		return (-1);
	}

	if (config1->priority != config2->priority)
	{
		is_different = 1;
		if (do_update) config1->priority = config2->priority;
	}

	if (config1->pir != config2->pir)
	{
		is_different = 1;
		if (do_update) config1->pir = config2->pir;
	}

	if (config1->cir != config2->cir)
	{
		is_different = 1;
		if (do_update) config1->cir = config2->cir;
	}

	if (config1->scheduleType != config2->scheduleType)
	{
		is_different = 1;
		if (do_update) config1->scheduleType = config2->scheduleType;
	}

	if (config1->Weight != config2->Weight)
	{
		is_different = 1;
		if (do_update) config1->Weight = config2->Weight;
	}

	TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_INFO, "[%s] is_different is %d\n", __FUNCTION__, is_different);

	return is_different;
}

int rtk_tr142_qos_flow_expand(rtk_tr142_connection_list_t *connection_node, unsigned int flowId, int action)
{
	int i = 0, flow_change = 0;
	int current_queue_num = rtk_tr142_qos_get_queue_num();
	omci_dm_flow_config_t current_flow_qos_config[WAN_PONMAC_QUEUE_MAX];

	if (connection_node == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_ERROR, "[%s] connection_node is NULL\n", __FUNCTION__);
		return (-1);
	}

	TR142_LOG(TR142_LOG_MOD_QOS, TR142_LOG_LEVEL_INFO, "[%s] flowId = %u, action = %d, \n", __FUNCTION__, flowId, action);

	if (action == TR142_ACTION_DELETE)
	{
		if (connection_node->valid_queue_num > 1)
		{
			/* Delete expand flow */
			rtk_tr142_qos_get_queue_config((omci_dm_flow_config_t *)connection_node->flow_qos_config, current_queue_num);
			omci_dmm_qos_flow_set((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[0]));
			omci_dmm_qos_flow_expand(flowId, 1, (omci_dm_flow_config_t *)connection_node->flow_qos_config);
			flow_change = 1;
		}
	}
	else if (action == TR142_ACTION_ADD)
	{
		if (current_queue_num == 1)
		{
			/* Get the OMCI original config */
			connection_node->flow_qos_config[0].flowId = flowId;
			omci_dmm_qos_flow_get((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[0]));
		}
		else
		{
			rtk_tr142_qos_get_queue_config((omci_dm_flow_config_t *)connection_node->flow_qos_config, current_queue_num);
			omci_dmm_qos_flow_expand(flowId, current_queue_num, (omci_dm_flow_config_t *)connection_node->flow_qos_config);
		}
		connection_node->valid_queue_num = current_queue_num;
		flow_change = 1;
	}
	else if (action == TR142_ACTION_UPDATE)
	{
		if (connection_node->valid_queue_num != current_queue_num)
		{
			if (connection_node->valid_queue_num > 1)
			{
				/* Delete expand flow */
				rtk_tr142_qos_get_queue_config((omci_dm_flow_config_t *)connection_node->flow_qos_config, current_queue_num);
				omci_dmm_qos_flow_set((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[0]));
				omci_dmm_qos_flow_expand(flowId, 1, (omci_dm_flow_config_t *)connection_node->flow_qos_config);
			}

			if (current_queue_num == 1)
			{
				/* Get the OMCI original config */
				connection_node->flow_qos_config[0].flowId = flowId;
				omci_dmm_qos_flow_get((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[0]));
			}
			else
			{
				rtk_tr142_qos_get_queue_config((omci_dm_flow_config_t *)connection_node->flow_qos_config, current_queue_num);
				omci_dmm_qos_flow_expand(flowId, current_queue_num, (omci_dm_flow_config_t *)connection_node->flow_qos_config);
			}
			connection_node->valid_queue_num = current_queue_num;
			flow_change = 1;
		}
		else
		{
			if (current_queue_num == 1)
			{
				/* Get the OMCI original config */
				connection_node->flow_qos_config[0].flowId = flowId;
				omci_dmm_qos_flow_get((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[0]));
			}
			else
			{
				rtk_tr142_qos_get_queue_config((omci_dm_flow_config_t *)current_flow_qos_config, current_queue_num);
				for (i = 0; i < current_queue_num; i++)
				{
					if (rtk_tr142_qos_compare_queue_config((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[i]), (omci_dm_flow_config_t *)&current_flow_qos_config[i], 1) == 1)
					{
						omci_dmm_qos_flow_set((omci_dm_flow_config_t *)&(connection_node->flow_qos_config[i]));
					}
				}
			}
		}
	}

	return flow_change;
}

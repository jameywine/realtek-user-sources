#include "rtk_tr142_module.h"
//we have define the NETLINK_REALTEK_TR142 in linux-4.4.x/include/uapi/linux/netlink.h
#ifndef NETLINK_REALTEK_TR142
#define NETLINK_REALTEK_TR142 17
#endif

static int major;
static char *rtk_tr142_dev_name = "rtk_tr142";
static dev_t rtk_tr142_dev = 0;
static struct cdev rtk_tr142_cdev;
static struct class *rtk_tr142_class = NULL;

rtk_tr142_control_t g_rtk_tr142_ctrl;
omci_dmm_cb_t omci_cb;
struct mutex update_waninfo_lock;

struct proc_dir_entry *procfs = NULL;
struct proc_dir_entry *wan_info = NULL, *options = NULL, *resend_status = NULL;

struct sock *rtk_tr142_nl_sk = NULL;
int rtk_tr142_nl_pid = 0;

static void rtk_tr142_nl_recv_msg(struct sk_buff *skb)
{
	struct nlmsghdr *nlh;

	nlh = (struct nlmsghdr *) skb->data;	
	rtk_tr142_nl_pid = nlh->nlmsg_pid;
	TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "[%s] rtk_tr142_nl_pid = %d\n", __FUNCTION__, rtk_tr142_nl_pid);
}

int rtk_tr142_nl_send_msg(rtk_tr142_nlmsg_cmd_t cmd, void *msg_data)
{
	struct sk_buff *skb_out = NULL;
	int res = -EAGAIN;
	int msg_size = 0;
	rtk_tr142_msg_header_T *pmsgh = NULL;
	struct nlmsghdr *nlh = NULL;
	char *data_p = NULL;
	int counter_check = 0;
	rtk_tr142_vlan_rule_t *pvlan_rule = NULL;

	if (rtk_tr142_nl_sk == NULL || rtk_tr142_nl_pid == 0)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "[%s] Invalid rtk_tr142_nl_sk or rtk_tr142_nl_pid\n", __FUNCTION__);
		return (-1);
	}

	if (cmd <= RTK_TR142_NLMSG_CMD_NONE)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "[%s] Unknown rtk_tr142_nlmsg_cmd %d\n", __FUNCTION__, cmd);
		return (-1);
	}
	TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "[%s] cmd = %d\n", __FUNCTION__, cmd);

	pmsgh = kmalloc(sizeof(rtk_tr142_msg_header_T), GFP_KERNEL);
	if (pmsgh == NULL)
	{
		g_rtk_tr142_ctrl.no_mem++;
		return -1;
	}
	memset(pmsgh, 0, sizeof(rtk_tr142_msg_header_T));
	pmsgh->rtk_tr142_nlmsg_cmd = cmd;

	if (msg_data)
	{
		if (cmd == RTK_TR142_NLMSG_CMD_FLOW_ID)
		{
			memcpy(&pmsgh->flow_id_ctrl_info, (rtk_tr142_nlmsg_flow_id_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_flow_id_ctrl_t));
		}
		else if (cmd == RTK_TR142_NLMSG_CMD_MCAST)
		{
			memcpy(&pmsgh->mcast_ctrl_info, (rtk_tr142_nlmsg_mcast_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_mcast_ctrl_t));
		}
		else if (cmd == RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE)
		{
			memcpy(&pmsgh->uni_port_type_ctrl_info, (rtk_tr142_nlmsg_uni_port_type_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_uni_port_type_ctrl_t));
		}
		else if (cmd == RTK_TR142_NLMSG_CMD_L2)
		{
			memcpy(&pmsgh->l2_ctrl_info, (rtk_tr142_nlmsg_l2_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_l2_ctrl_t));
		}
		else if (cmd == RTK_TR142_NLMSG_CMD_INTERFACE_CARRIER)
		{
			memcpy(&pmsgh->interface_carrier_ctrl_info, (rtk_tr142_nlmsg_interface_carrier_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_interface_carrier_ctrl_t));
		}
		else if (cmd == RTK_TR142_NLMSG_CMD_DSCP2PBIT)
		{
			memcpy(&pmsgh->dscp2pbit_ctrl_info, (rtk_tr142_nlmsg_dscp2pbit_ctrl_t *)msg_data, sizeof(rtk_tr142_nlmsg_dscp2pbit_ctrl_t));
		}
		// for customer feature, downstream flow ignore pbit
		if(g_rtk_tr142_ctrl.ds_ignore_pbit == 1)
		{
			if (cmd == RTK_TR142_NLMSG_CMD_FLOW_ID)
			{
				pvlan_rule = &pmsgh->flow_id_ctrl_info.vlan_rule;
			}
			else if (cmd == RTK_TR142_NLMSG_CMD_MCAST)
			{
				pvlan_rule = &pmsgh->mcast_ctrl_info.vlan_rule;
			}
			else if (cmd == RTK_TR142_NLMSG_CMD_L2)
			{
				pvlan_rule = &pmsgh->l2_ctrl_info.vlan_rule;
			}
			
			if(pvlan_rule && (pvlan_rule->direction == OMCI_RULE_DIR_ONLY_DS || pvlan_rule->direction == OMCI_RULE_DIR_BOTH))
			{
				pvlan_rule->dsFilterRule.filterMask &= ~(OMCI_DM_FILTER_INNER_PRI_BIT|OMCI_DM_FILTER_OUTER_PRI_BIT);
				pvlan_rule->dsFilterRule.outerTagPri = 0;
				pvlan_rule->dsFilterRule.innerTagPri = 0;
			}
		}
	}

	msg_size = sizeof(rtk_tr142_msg_header_T);

	while(res == -EAGAIN && counter_check < g_rtk_tr142_ctrl.resend_loop_max)//g_rtk_tr142_ctrl.resend_loop_max default 3
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "[%s] msg_size = %d\n", __FUNCTION__, msg_size);
		skb_out = nlmsg_new(msg_size+1, GFP_ATOMIC);
		if (!skb_out)
		{
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "[%s] Failed to allocate new skb\n", __FUNCTION__);
			g_rtk_tr142_ctrl.no_skb++;
			if (pmsgh)
				kfree(pmsgh);
			return -1;
		}

		nlh = nlmsg_put(skb_out, 0, 1, NLMSG_DONE, msg_size+1, 0);

		data_p = nlmsg_data(nlh);
		if (data_p)
		{
			memcpy(data_p, pmsgh, sizeof(rtk_tr142_msg_header_T));
		}

		//res = nlmsg_multicast(rtk_tr142_nl_sk, skb_out, 0, 1, GFP_KERNEL);
		res = nlmsg_unicast(rtk_tr142_nl_sk, skb_out, rtk_tr142_nl_pid);

		if (res < 0)
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "[%s] Failed to send msg to pid(%d), res=%d\n", __FUNCTION__, rtk_tr142_nl_pid, res);
		if (res == -EAGAIN)
			counter_check++;
	}
	if (counter_check > 0)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "[%s] send msg to pid(%d), res=%d, counter_check=%d\n", __FUNCTION__, rtk_tr142_nl_pid, res, counter_check);
		if (res == 0)
			g_rtk_tr142_ctrl.resend_success++;
		else
			g_rtk_tr142_ctrl.send_fail++;
		if (counter_check > g_rtk_tr142_ctrl.resend_max)
			g_rtk_tr142_ctrl.resend_max = counter_check;
	}
	if (res == 0)
		g_rtk_tr142_ctrl.send_success++;
	if (pmsgh)
		kfree(pmsgh);
	return res;
}

int rtk_tr142_nl_init(void)
{
	//This is for 3.6 kernels and above.
	struct netlink_kernel_cfg cfg = {
		.groups = 1,
		.input = rtk_tr142_nl_recv_msg,
	};

	rtk_tr142_nl_sk = netlink_kernel_create(&init_net, NETLINK_REALTEK_TR142, &cfg);
	TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "[%s] Initial TR142 raw socket\n", __FUNCTION__);

	if (!rtk_tr142_nl_sk)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Create TR142 raw socket fail!\n");
		return -1;
	}
	return 0;
}

void rtk_tr142_nl_exit(void)
{
	netlink_kernel_release(rtk_tr142_nl_sk);
}

static int proc_options_read(struct seq_file *seq, void *v)
{
	rtk_tr142_control_options_dump();

	return 0;
}

static int proc_options_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_options_read, inode->i_private);
}

static ssize_t proc_options_write(struct file *filp, const char *buf, size_t count, loff_t *offp)
{
	char tmpbuf[256] = {0};
	char *strptr = NULL, *tokptr = NULL;
	int len = (count > 255) ? 255 : count;
	int value = 0;

	if (buf && !copy_from_user(tmpbuf, buf, len))
	{
		tmpbuf[len] = '\0';
		strptr = tmpbuf;

		while (1)
		{
			tokptr = strsep(&strptr, " ");
			if (tokptr == NULL) return -EFAULT;

			if (strcasecmp(tokptr, "log_module") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 0);
				if ((value & TR142_LOG_MOD_ALL) == 0)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid log_module value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.log_module = value;
				}
			}
			else if (strcasecmp(tokptr, "log_level") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < TR142_LOG_LEVEL_OFF || value > TR142_LOG_LEVEL_DEBUG)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid log_level value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.log_level = value;
				}
			}
			else if (strcasecmp(tokptr, "device_type") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < 0 || value > 9)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid device_type value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.device_type = value;
					if (g_rtk_tr142_ctrl.device_type == 1)
					{
						g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip &= ~(TR142_RULE_TYPE_CF);
					}
				}
			}
			else if (strcasecmp(tokptr, "tr247_set_rule_for_unmatched_veip") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < 0 || value > 1)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid tr247_set_rule_for_unmatched_veip value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip = value;
					rtk_tr142_apply_tr247_set_rule_for_unmatched_veip(value);
				}
			}
			else if (strcasecmp(tokptr, "tr247_rule_type_for_unmatched_veip") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 0);
				if ((value & TR142_RULE_TYPE_ALL) == 0)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid tr247_rule_type_for_unmatched_veip value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip = value;
				}
			}
			else if (strcasecmp(tokptr, "qos_omci_QueueNum") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < 0 || value > 8)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid qos_omci_QueueNum value \"%s\".\n", tokptr);
				}
				else
				{
					if (value != g_rtk_tr142_qosinfo.qos_omci_QueueNum)
					{
						rtk_tr142_qos_queues_t qos_queues;
						memset(&qos_queues, 0, sizeof(rtk_tr142_qos_queues_t));
						memcpy(&qos_queues, &g_rtk_tr142_qosinfo, sizeof(rtk_tr142_qos_queues_t));
						qos_queues.qos_omci_QueueNum = value;
						rtk_tr142_qos_queue_info_update(&qos_queues);
					}
				}
			}
			else if (strcasecmp(tokptr, "rule_type_for_pptp") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 0);
				if ((value & TR142_RULE_TYPE_ALL) == 0)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid rule_type_for_pptp value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.rule_type_for_pptp = value;
				}
			}
			else if (strcasecmp(tokptr, "specific_rule_for_unmatched_veip") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < 0 || value > 1)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid specific_rule_for_unmatched_veip value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip = value;
				}
			}
			else if (strcasecmp(tokptr, "ds_ignore_pbit") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 0);
				if (value < 0 || value > 1)
				{
					TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid ds_ignore_pbit value \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.ds_ignore_pbit= value;
				}
			}
			else
			{
				TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid option \"%s\".\n", tokptr);
			}

			if (strptr == NULL) break;
		}
	}

	return count;
}

static int proc_waninfo_read(struct seq_file *seq, void *v)
{
	printk("\n***** OMCI VEIP WAN info *****\n");
	rtk_tr142_veip_info_dump();

	printk("\n***** OMCI L2 Bridge info *****\n");
	rtk_tr142_l2_info_dump();

	printk("\n***** Down Stream MC/BC info *****\n");
	rtk_tr142_mc_bc_info_dump();

	printk("\n***** QoS info *****\n");
	rtk_tr142_qos_info_dump();

	printk("\n***** User WAN info *****\n");
	rtk_tr142_waninfo_dump();

	printk("\n***** Connection info *****\n");
	rtk_tr142_connection_list_dump();

	return 0;
}

static int proc_waninfo_open(struct inode *inode, struct file *file)
{
    return single_open(file, proc_waninfo_read, NULL);
}

static ssize_t proc_waninfo_write(struct file *filp, const char *buf, size_t count, loff_t *offp)
{
	char tmpbuf[64] = {0};
	char *strptr = NULL, *tokptr = NULL;
	unsigned int ifIndex = 0;
	int action = (-1), vid = (-1), pri = (-1), type = (-1), mvid = (-1), omci_if_id = (-1);
	unsigned char omci_configured;

	if (buf && !copy_from_user(tmpbuf, buf, count))
	{
		strptr = tmpbuf;

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		ifIndex = simple_strtol(tokptr, NULL, 0);
		//printk("ifIndex: %u, ", ifIndex);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		action = simple_strtol(tokptr, NULL, 0);
		//printk("action: %d, ", action);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		vid = simple_strtol(tokptr, NULL, 0);
		//printk("vid: %d, ", vid);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		pri = simple_strtol(tokptr, NULL, 0);
		//printk("pri: %d, ", pri);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		type = simple_strtol(tokptr, NULL, 0);
		//printk("type: %d\n", type);
		
		//if no set mvid, use -1 as default
		tokptr = strsep(&strptr, " ");
		if (tokptr){
			mvid = simple_strtol(tokptr, NULL, 0);
		}
		//printk("type: %d\n", type);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		omci_configured = simple_strtol(tokptr, NULL, 0);
		//printk("omci_configured: %d\n", omci_configured);

		tokptr = strsep(&strptr, " ");
		if (!tokptr) return -EFAULT;
		omci_if_id = simple_strtol(tokptr, NULL, 0);
		//printk("omci_if_id: %d\n", omci_if_id);

		rtk_tr142_waninfo_update(ifIndex, action, vid, pri, type, mvid, omci_configured, omci_if_id);
	}

	return count;
}


static int proc_resendst_read(struct seq_file *seq, void *v)
{
	return 	rtk_tr142_resend_status_dump();
}

static int proc_resendst_open(struct inode *inode, struct file *file)
{
	return single_open(file, proc_resendst_read, inode->i_private);
}

static ssize_t proc_resendst_write(struct file *filp, const char *buf, size_t count, loff_t *offp)
{
	char tmpbuf[256] = {0};
	char *strptr = NULL, *tokptr = NULL;
	int len = (count > 255) ? 255 : count;
	int value = 0;

	if (buf && !copy_from_user(tmpbuf, buf, len))
	{
		tmpbuf[len] = '\0';
		strptr = tmpbuf;

		while (1)
		{
			tokptr = strsep(&strptr, " ");
			if (tokptr == NULL) return -EFAULT;

			if (strcasecmp(tokptr, "resend_loop_max") == 0)
			{
				tokptr = strsep(&strptr, " ");
				if (tokptr == NULL) return -EFAULT;
				value = simple_strtol(tokptr, NULL, 10);
				if (value < 1 || value > 100)// set loop max limit
				{
					printk("Invalid max value, should between 1~100 \"%s\".\n", tokptr);
				}
				else
				{
					g_rtk_tr142_ctrl.resend_loop_max = value;
				}
			}
			else if (strcasecmp(tokptr, "resend_reset") == 0)
			{
				printk("[%s:%d] reset value\n", __func__, __LINE__);
				g_rtk_tr142_ctrl.send_success = 0;
				g_rtk_tr142_ctrl.send_fail = 0;
				g_rtk_tr142_ctrl.resend_success = 0;
				g_rtk_tr142_ctrl.resend_max = 0;
				g_rtk_tr142_ctrl.no_mem = 0;
				g_rtk_tr142_ctrl.no_skb = 0;
			}
			else
			{
				TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Invalid option \"%s\".\n", tokptr);
			}

			if (strptr == NULL) break;
		}
	}

	return count;
}

#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,6,0)
static const struct file_operations options_fops = {
	.owner          = THIS_MODULE,
	.open           = proc_options_open,
	.read           = seq_read,
	.write          = proc_options_write,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static const struct file_operations waninfo_fops = {
	.owner          = THIS_MODULE,
	.open           = proc_waninfo_open,
	.read           = seq_read,
	.write          = proc_waninfo_write,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static const struct file_operations resendst_fops = {
	.owner          = THIS_MODULE,
	.open           = proc_resendst_open,
	.read           = seq_read,
	.write          = proc_resendst_write,
	.llseek         = seq_lseek,
	.release        = single_release,
};
#else
static const struct proc_ops options_fops = {
	.proc_open           = proc_options_open,
	.proc_read           = seq_read,
	.proc_write          = proc_options_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static const struct proc_ops waninfo_fops = {
	.proc_open           = proc_waninfo_open,
	.proc_read           = seq_read,
	.proc_write          = proc_waninfo_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static const struct proc_ops resendst_fops = {
	.proc_open           = proc_resendst_open,
	.proc_read           = seq_read,
	.proc_write          = proc_resendst_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};
#endif

static int rtk_tr142_init_procfs(void)
{
	/* create a directory */
	procfs = proc_mkdir(rtk_tr142_dev_name, NULL);
	if(procfs == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Register /proc/%s failed\n", rtk_tr142_dev_name);
		return -ENOMEM;
	}

	options = proc_create("options", 0644, procfs, &options_fops);
	if (options == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Register /proc/%s/options failed\n", rtk_tr142_dev_name);
		return -ENOMEM;
	}

	wan_info = proc_create("wan_info", 0644, procfs, &waninfo_fops);
	if (wan_info == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Register /proc/%s/wan_info failed\n", rtk_tr142_dev_name);
		return -ENOMEM;
	}

	resend_status = proc_create("resend_status", 0644, procfs, &resendst_fops);
	if (resend_status == NULL)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Register /proc/%s/resend_status failed\n", rtk_tr142_dev_name);
		return -ENOMEM;
	}

	return 0;
}

static long rtk_tr142_ioctl(struct file *filep, unsigned int cmd, unsigned long arg)
{
	rtk_tr142_qos_queues_t qos_queues;
	rtk_tr142_mc_bcinfo_list_t *mc_bcinfo_node = NULL, *mc_bcinfo_tmp = NULL;
	omci_dm_ds_bc_mc_info_t *pMCASTInfo = NULL;
	unsigned int i = 0, rule_count = 0;

	switch (cmd)
	{
		case RTK_TR142_IOCTL_GET_QOS_QUEUES:
			break;
		case RTK_TR142_IOCTL_SET_QOS_QUEUES:
			{
				TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Get tr142 ioctl cmd %u(RTK_TR142_IOCTL_SET_QOS_QUEUES)\n", cmd);
				copy_from_user((void *)&qos_queues, (char *)arg, sizeof(rtk_tr142_qos_queues_t));
				rtk_tr142_qos_queue_info_update(&qos_queues);
			}
			break;
		case RTK_TR142_IOCTL_SET_HTTP_SPEEDUP:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Unused tr142 ioctl cmd %u(RTK_TR142_IOCTL_SET_HTTP_SPEEDUP)\n", cmd);
			break;
		case RTK_TR142_IOCTL_SET_PPPOE_EMU_HELPER:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Unused tr142 ioctl cmd %u(RTK_TR142_IOCTL_SET_PPPOE_EMU_HELPER)\n", cmd);
			break;
		case RTK_TR142_IOCTL_DEL_PPPOE_EMU_HELPER:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Unused tr142 ioctl cmd %u(RTK_TR142_IOCTL_DEL_PPPOE_EMU_HELPER)\n", cmd);
			break;
		case RTK_TR142_IOCTL_SET_DSIABLE_HWNAT_PATCH:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Unused tr142 ioctl cmd %u(RTK_TR142_IOCTL_SET_DSIABLE_HWNAT_PATCH)\n", cmd);
			break;
		case RTK_TR142_IOCTL_SET_WAN_QUEUE_NUM:
			break;
		case RTK_TR142_IOCTL_SET_DOT1P_VALUE_BYCF:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Unused tr142 ioctl cmd %u(RTK_TR142_IOCTL_SET_DOT1P_VALUE_BYCF)\n", cmd);
			break;
		case RTK_TR142_IOCTL_GET_MCAST_RULE_NUM:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Get tr142 ioctl cmd %u(RTK_TR142_IOCTL_GET_MCAST_RULE_NUM)\n", cmd);
			rule_count = rtk_tr142_mc_bc_rule_count();
			copy_to_user((char *)arg, &rule_count, sizeof(unsigned int));
			break;
		case RTK_TR142_IOCTL_GET_MCAST_RULE_INFO:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Get tr142 ioctl cmd %u(RTK_TR142_IOCTL_GET_MCAST_RULE_INFO)\n", cmd);
			rule_count = rtk_tr142_mc_bc_rule_count();

			if (rule_count > 0)
			{
				pMCASTInfo = kmalloc((sizeof(omci_dm_ds_bc_mc_info_t) * rule_count), GFP_KERNEL);

				if (pMCASTInfo == NULL)
					return -1;

				memset(pMCASTInfo, 0, (sizeof(omci_dm_ds_bc_mc_info_t) * rule_count));
				i = 0;
				list_for_each_entry_safe(mc_bcinfo_node, mc_bcinfo_tmp, &(g_rtk_tr142_mc_bcinfo.list), list)
				{
					if (i < rule_count)
					{
						memcpy(&pMCASTInfo[i], &(mc_bcinfo_node->mc_bc_info), sizeof(omci_dm_ds_bc_mc_info_t));
						i++;
					}
					else
						break;
				}
				copy_to_user((char *)arg, pMCASTInfo, (sizeof(omci_dm_ds_bc_mc_info_t) * rule_count));

				if (pMCASTInfo)
					kfree(pMCASTInfo);
			}
			break;
		case RTK_TR142_IOCTL_GET_WAN_STREAMID:
			{
				rtk_tr142_connection_list_t *node = NULL, *tmp = NULL;
				rtk_tr142_ifIndex_list_t *ifIndex_node = NULL, *ifIndex_tmp = NULL;
				unsigned int find = 0;
				struct wanif_flowq wanq;

				copy_from_user((void *)&wanq, (void *)arg, sizeof(wanif_flowq_t));

				find = 0;

				list_for_each_entry_safe(node, tmp, &(g_rtk_tr142_connection_list.list), list)
				{
					list_for_each_entry_safe(ifIndex_node, ifIndex_tmp, &(node->ifIndex_list), list)
					{
						if (ifIndex_node->ifIndex == wanq.wanIfidx)
						{
							if (node->valid_queue_num > 0)
							{
								int k=0;
								while(k < node->valid_queue_num)
								{
										wanq.usflow[k] = node->flow_qos_config[k].flowId;
										k++;
								}
							}
							copy_to_user((void *)arg, (void *)&wanq, sizeof(wanif_flowq_t));
							find = 1;
							break;
						}
					}

					if (find == 1)
						break;
				}
			}
			break;
		default:
			TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "Unknown tr142 ioctl cmd %u\n", cmd);
			return -ENOTTY;
	}
	return 0;
}

static struct file_operations rtk_tr142_fops =
{
	.unlocked_ioctl = rtk_tr142_ioctl,
};

static int rtk_tr142_init_ioctl(void)
{
	int err = 0;

	// create device node for ioctl
	err = alloc_chrdev_region(&rtk_tr142_dev, 0, 1, rtk_tr142_dev_name);
	if (err < 0)
	{
		TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_ERROR, "alloc_chrdev_region() failed. err = %d\n", err);
		return -1;
	}
	major = MAJOR(rtk_tr142_dev);

	rtk_tr142_class = class_create(THIS_MODULE, rtk_tr142_dev_name);
	if (rtk_tr142_class == NULL)
	{
		unregister_chrdev_region(rtk_tr142_dev, 1);
		return -1;
	}

	if (device_create(rtk_tr142_class, NULL, rtk_tr142_dev, NULL, rtk_tr142_dev_name) == NULL)
	{
		class_destroy(rtk_tr142_class);
		unregister_chrdev_region(rtk_tr142_dev, 1);
		return -1;
	}

	cdev_init(&rtk_tr142_cdev, &rtk_tr142_fops);

	if (cdev_add(&rtk_tr142_cdev, rtk_tr142_dev, 1) == -1)
	{
		device_destroy(rtk_tr142_class, rtk_tr142_dev);
		class_destroy(rtk_tr142_class);
		unregister_chrdev_region(rtk_tr142_dev, 1);
		return -1;
	}

	return 0;
}

static int rtk_tr142_init_control_option(void)
{
	g_rtk_tr142_ctrl.log_module = TR142_LOG_MOD_ALL;
	g_rtk_tr142_ctrl.log_level = TR142_LOG_LEVEL_INFO;
	g_rtk_tr142_ctrl.device_type = 2;
	g_rtk_tr142_ctrl.tr247_set_rule_for_unmatched_veip = 0;
	g_rtk_tr142_ctrl.tr247_rule_type_for_unmatched_veip = TR142_RULE_TYPE_ALL;
	g_rtk_tr142_ctrl.specific_rule_for_unmatched_veip = 0;
	g_rtk_tr142_ctrl.send_success = 0;
	g_rtk_tr142_ctrl.send_fail = 0;
	g_rtk_tr142_ctrl.resend_success = 0;
	g_rtk_tr142_ctrl.resend_max = 0;
	g_rtk_tr142_ctrl.resend_loop_max = 3;
	g_rtk_tr142_ctrl.no_mem = 0;
	g_rtk_tr142_ctrl.no_skb = 0;
	g_rtk_tr142_ctrl.ds_ignore_pbit = 0;

	return 0;
}

static int __init rtk_tr142_module_init(void)
{
	int err = 0;

	rtk_tr142_nl_init();

	// Initialize data structures
	memset(&g_rtk_tr142_ctrl, 0, sizeof(rtk_tr142_control_t));

	memset(&g_rtk_tr142_veipinfo, 0, sizeof(rtk_tr142_veipinfo_list_t));
	INIT_LIST_HEAD(&g_rtk_tr142_veipinfo.list);

	memset(&g_rtk_tr142_connection_list, 0, sizeof(rtk_tr142_connection_list_t));
	INIT_LIST_HEAD(&g_rtk_tr142_connection_list.list);

	memset(&g_rtk_tr142_waninfo, 0, sizeof(rtk_tr142_waninfo_list_t));
	INIT_LIST_HEAD(&g_rtk_tr142_waninfo.list);

	memset(&g_rtk_tr142_l2info, 0, sizeof(rtk_tr142_l2info_list_t));
	INIT_LIST_HEAD(&g_rtk_tr142_l2info.list);

	memset(&g_rtk_tr142_mc_bcinfo, 0, sizeof(rtk_tr142_mc_bcinfo_list_t));
	INIT_LIST_HEAD(&g_rtk_tr142_mc_bcinfo.list);

	memset(&g_rtk_tr142_qosinfo, 0, sizeof(rtk_tr142_qos_queues_t));

	mutex_init(&update_waninfo_lock);

	// Register OMCI Dual Management API
	omci_cb.omci_dm_veip_info_set = rtk_tr142_veip_info_set;
	omci_cb.omci_dm_veip_info_del = rtk_tr142_veip_info_del;
	omci_cb.omci_dm_l2_info_set = rtk_tr142_l2_info_set;
	omci_cb.omci_dm_l2_info_del = rtk_tr142_l2_info_del;
	omci_cb.omci_dm_ds_mc_bc_info_set = rtk_tr142_mc_bc_info_set;
	omci_cb.omci_dm_ds_mc_bc_info_del = rtk_tr142_mc_bc_info_del;
	omci_cb.omci_dm_qos_dscp2pbit_set = rtk_tr142_qos_dscp2pbit_set;
	omci_cb.omci_dm_l2_vlanGroupMacLimit_add = rtk_tr142_vlanGroupMacLimit_add;
	omci_cb.omci_dm_l2_vlanGroupMacLimit_set = rtk_tr142_vlanGroupMacLimit_set;
	omci_cb.omci_dm_l2_vlanGroupMacLimit_del = rtk_tr142_vlanGroupMacLimit_del;

	omci_dmm_cb_register(&omci_cb);

	err = rtk_tr142_init_procfs();

	err = rtk_tr142_init_ioctl();

	rtk_tr142_init_control_option();

	TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Realtek TR-142 Module initialized.\n");
	return 0;
}

static void rtk_tr142_module_exit(void)
{
	// remove netlink
	rtk_tr142_nl_exit();

	// remove /dev/rtk_tr142
	cdev_del(&rtk_tr142_cdev);
	device_destroy(rtk_tr142_class, rtk_tr142_dev);
	class_destroy(rtk_tr142_class);
	unregister_chrdev_region(rtk_tr142_dev, 1);

	// remove proc entries
	if (options)
	{
		remove_proc_entry("options", procfs);
		options = NULL;
	}

	if (wan_info)
	{
		remove_proc_entry("wan_info", procfs);
		wan_info = NULL;
	}

	if (resend_status)
	{
		remove_proc_entry("resend_status", procfs);
		resend_status = NULL;
	}

	if (procfs)
	{
		remove_proc_entry(rtk_tr142_dev_name, NULL);
		procfs = NULL;
	}

	// unregister OMCI DM callback functions
	omci_dmm_cb_unregister();

	// free resources
	rtk_tr142_veip_info_free();
	rtk_tr142_l2_info_free();
	rtk_tr142_mc_bc_info_free();
	rtk_tr142_waninfo_free();
	rtk_tr142_connection_list_free();
	mutex_destroy(&update_waninfo_lock);

	TR142_LOG(TR142_LOG_MOD_ALL, TR142_LOG_LEVEL_INFO, "Realtek TR-142 Module unregistered.\n");
}


MODULE_LICENSE("GPL");
module_init(rtk_tr142_module_init);
module_exit(rtk_tr142_module_exit);


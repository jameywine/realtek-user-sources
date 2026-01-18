#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/epoll.h>
#include <sys/timerfd.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <sys/types.h>
#include <dlfcn.h>

#include <rtk/rtk_tr142.h>

typedef struct
{
	unsigned int api_ID;
	int (*reg_Function)(va_list argp);
} rtk_tr142_feature_api_t;

void *rtk_tr142_feature_handle = NULL;
static rtk_tr142_feature_api_t *g_rtk_tr142_feature_api;
#define TR142_FEATURE_API_LIBTR142_PATH "/lib/features/libtr142.so"

//we have define the NETLINK_REALTEK_TR142 in linux-4.4.x/include/uapi/linux/netlink.h
#ifndef NETLINK_REALTEK_TR142
#define NETLINK_REALTEK_TR142 17
#endif

enum
{
	TR142_FEATURE_API_INIT_LIB = 0,
	TR142_FEATURE_API_SET_LOG_ENABLE,
	TR142_FEATURE_API_SET_FLOW_ID_RULE_TO_SMUX,
	TR142_FEATURE_API_SET_MCAST_RULE_TO_SMUX,
	TR142_FEATURE_API_SET_UNI_PORT_TYPE,
	TR142_FEATURE_API_SET_L2_RULE_TO_SMUX,
	TR142_FEATURE_API_SET_INTERFACE_CARRIER,
	TR142_FEATURE_API_SET_DSCP2PBIT_TO_SMUX,
	TR142_FEATURE_API_MAX
};

static int app_log_enable = 0;
void debug_printf(const char *function, int line, const char *fmt, ...)
{
	va_list va;
	char tmpbuf[512] = {0};

	if (app_log_enable)
	{
		va_start(va, fmt);
		vsnprintf(tmpbuf, sizeof(tmpbuf),fmt, va);
		va_end(va);
		printf("[%s:%d] %s\n", function, line, tmpbuf);
	}
}
#define DEBUG_MSG(fmt, args...) debug_printf(__FUNCTION__, __LINE__, (const char*)fmt, ##args)

static void sig_chld(int dummy)
{
	int status;
	pid_t pid;
	
	while ((pid = waitpid(-1, &status, WNOHANG)) > 0);
	return;
}

char *rtk_tr142_feature_api_get_function_name_by_api_ID(unsigned int api_ID, char *function_name)
{
	switch (api_ID)
	{
		case TR142_FEATURE_API_INIT_LIB:
			strcpy(function_name, "rtk_tr142_init_lib");
			break;
		case TR142_FEATURE_API_SET_LOG_ENABLE:
			strcpy(function_name, "rtk_tr142_debug_log_init");
			break;
		case TR142_FEATURE_API_SET_FLOW_ID_RULE_TO_SMUX:
			strcpy(function_name, "rtk_tr142_set_flow_id_rule_to_smux");
			break;
		case TR142_FEATURE_API_SET_MCAST_RULE_TO_SMUX:
			strcpy(function_name, "rtk_tr142_set_mcast_rule_to_smux");
			break;
		case TR142_FEATURE_API_SET_UNI_PORT_TYPE:
			strcpy(function_name, "rtk_tr142_set_uni_port_type_to_driver");
			break;
		case TR142_FEATURE_API_SET_L2_RULE_TO_SMUX:
			strcpy(function_name, "rtk_tr142_set_l2_rule_to_smux");
			break;
		case TR142_FEATURE_API_SET_INTERFACE_CARRIER:
			strcpy(function_name, "rtk_tr142_set_interface_carrier");
			break;
		case TR142_FEATURE_API_SET_DSCP2PBIT_TO_SMUX:
			strcpy(function_name, "rtk_tr142_set_dscp2pbit_to_smux");
			break;
		default:
			DEBUG_MSG("Invalid ID %u\n", api_ID);
			break;
	}

	return function_name;
}

int rtk_tr142_feature_api_register(unsigned int api_ID, char *function_name)
{
	if (api_ID >= TR142_FEATURE_API_MAX || function_name == NULL || strlen(function_name) == 0)
	{
		DEBUG_MSG("Invalid ID %u\n", api_ID);
		return -1;
	}

	if (g_rtk_tr142_feature_api[api_ID].reg_Function)
	{
		DEBUG_MSG("%u has already been registered\n", api_ID);
		return -1;
	}

	g_rtk_tr142_feature_api[api_ID].api_ID = api_ID;
	g_rtk_tr142_feature_api[api_ID].reg_Function = dlsym(rtk_tr142_feature_handle, function_name);

	if (g_rtk_tr142_feature_api[api_ID].reg_Function)
	{
		DEBUG_MSG("Register %u -> %s\n", api_ID, function_name);
	}

	return 0;
}

int rtk_tr142_feature_init(void)
{
	int i = 0;
	char function_name[128] = {0};

	if (rtk_tr142_feature_handle != NULL) dlclose(rtk_tr142_feature_handle);

	rtk_tr142_feature_handle = dlopen(TR142_FEATURE_API_LIBTR142_PATH, RTLD_LAZY|RTLD_GLOBAL);

	if (rtk_tr142_feature_handle)
	{
		if (!(g_rtk_tr142_feature_api = (rtk_tr142_feature_api_t *)malloc(sizeof(rtk_tr142_feature_api_t) * TR142_FEATURE_API_MAX)))
		{
			DEBUG_MSG("Resource is not enough\n");
			return (-1);
		}

		memset(g_rtk_tr142_feature_api, 0, (sizeof(rtk_tr142_feature_api_t) * TR142_FEATURE_API_MAX));

		for (i = 0; i < TR142_FEATURE_API_MAX; i++)
		{
			rtk_tr142_feature_api_register(i, rtk_tr142_feature_api_get_function_name_by_api_ID(i, function_name));
		}
	}
	else
	{
		DEBUG_MSG("rtk_tr142_feature_handle = NULL\n");
	}
	return 0;
}

int rtk_tr142_feature_api(unsigned int api_ID, ...)
{
	int ret = 0;
	va_list argptr;
	va_list argToAPI;

	va_start(argptr, api_ID);
	va_copy(argToAPI, argptr);
	va_end(argptr);

	if (rtk_tr142_feature_handle != NULL && api_ID < TR142_FEATURE_API_MAX)
	{
		if (g_rtk_tr142_feature_api[api_ID].reg_Function)
		{
			ret = g_rtk_tr142_feature_api[api_ID].reg_Function(argToAPI);
		}
	}
	va_end(argToAPI);

	return ret;
}

int read_tr142_event(int sock)
{
	struct sockaddr_nl nladdr;
	struct msghdr msg;
	struct iovec iov[1];
	struct nlmsghdr *nlh;
	char buffer[2048] = {0};
	int len;
	char *data_body_p = NULL;
	rtk_tr142_msg_header_Tp tf_hdr = NULL;

	msg.msg_name = (void *)&(nladdr);
	msg.msg_namelen = sizeof(nladdr);

	iov[0].iov_base = (void *)buffer;
	iov[0].iov_len = sizeof(buffer);
	msg.msg_iov = iov;
	msg.msg_iovlen = sizeof(iov) / sizeof(iov[0]);

	len = recvmsg(sock, &msg, 0);       
	if (len < 0) {
	  DEBUG_MSG("recvmsg error: %d", len);
	  return len;
	}
	DEBUG_MSG("recvmsg form tr142 module, len=%d", len);
	
	for (nlh = (struct nlmsghdr *)buffer; NLMSG_OK(nlh, len); nlh = NLMSG_NEXT(nlh, len))
	{
		if (nlh->nlmsg_type == NLMSG_ERROR) {
			// Do some error handling.
			DEBUG_MSG("read_tr142_event: NLMSG_ERROR");
			return 0;
		}
		DEBUG_MSG("nlh->nlmsg_len =%d", nlh->nlmsg_len);
		if (nlh->nlmsg_len > 0) {
			data_body_p = NLMSG_DATA(nlh);		
			tf_hdr = (rtk_tr142_msg_header_Tp)data_body_p;

			if (tf_hdr->rtk_tr142_nlmsg_cmd > RTK_TR142_NLMSG_CMD_NONE)
			{
				switch (tf_hdr->rtk_tr142_nlmsg_cmd)
				{
#ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
					case RTK_TR142_NLMSG_CMD_FLOW_ID:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_FLOW_ID event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_FLOW_ID_RULE_TO_SMUX, (rtk_tr142_nlmsg_flow_id_ctrl_t *)&(tf_hdr->flow_id_ctrl_info));
						break;
					case RTK_TR142_NLMSG_CMD_MCAST:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_MCAST event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_MCAST_RULE_TO_SMUX, (rtk_tr142_nlmsg_mcast_ctrl_t *)&(tf_hdr->mcast_ctrl_info));
						break;
					case RTK_TR142_NLMSG_CMD_L2:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_L2 event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_L2_RULE_TO_SMUX, (rtk_tr142_nlmsg_l2_ctrl_t *)&(tf_hdr->l2_ctrl_info));
						break;
					case RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_UNI_PORT_TYPE event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_UNI_PORT_TYPE, (rtk_tr142_nlmsg_uni_port_type_ctrl_t *)&(tf_hdr->uni_port_type_ctrl_info));
						break;
					case RTK_TR142_NLMSG_CMD_INTERFACE_CARRIER:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_INTERFACE_CARRIER event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_INTERFACE_CARRIER, (rtk_tr142_nlmsg_interface_carrier_ctrl_t *)&(tf_hdr->interface_carrier_ctrl_info));
						break;
					case RTK_TR142_NLMSG_CMD_DSCP2PBIT:
						DEBUG_MSG("Get RTK_TR142_NLMSG_CMD_DSCP2PBIT event\n");
						rtk_tr142_feature_api(TR142_FEATURE_API_SET_DSCP2PBIT_TO_SMUX, (rtk_tr142_nlmsg_dscp2pbit_ctrl_t *)&(tf_hdr->dscp2pbit_ctrl_info));
						break;
#endif
					default:
						DEBUG_MSG("Unknown rtk_tr142_nlmsg_cmd %d\n", tf_hdr->rtk_tr142_nlmsg_cmd);
						break;
				}
			}
		}
	}
	return 0;
}

int write_tr142_user_pid(int *sock)
{
	struct sockaddr_nl src_addr;
	struct sockaddr_nl dest_addr;
	struct nlmsghdr *nlh = NULL;
	struct iovec iov={0};
	struct msghdr msg={0};
	int tr142ScoketFd = 0;
	
#define MAX_PAYLOAD 128        /* maximum payload size */

	if ((tr142ScoketFd = socket(PF_NETLINK, SOCK_RAW, NETLINK_REALTEK_TR142)) < 0)
	{
		DEBUG_MSG("Create Interrupt Socket Fail!\n");
		return -1;
	}
	memset(&src_addr, 0, sizeof(src_addr));
	src_addr.nl_family = AF_NETLINK;
	src_addr.nl_pid = getpid();
	src_addr.nl_groups = 1;
	
	if (-1 == bind(tr142ScoketFd, (struct sockaddr*)&src_addr, sizeof(struct sockaddr)))
	{
		DEBUG_MSG("Bind Interrupt Socket Fail!\n");
		return -1;
	}
	
	memset(&dest_addr, 0, sizeof(dest_addr));
	dest_addr.nl_family = AF_NETLINK;
	dest_addr.nl_pid = 0;       /* For Linux Kernel */
	dest_addr.nl_groups = 1;    /* multicast */

	nlh = (struct nlmsghdr *)malloc(NLMSG_SPACE(MAX_PAYLOAD));
	memset(nlh, 0, NLMSG_SPACE(MAX_PAYLOAD));
	nlh->nlmsg_len = NLMSG_SPACE(MAX_PAYLOAD);
	nlh->nlmsg_pid = getpid();
	nlh->nlmsg_flags = 0;

	strcpy(NLMSG_DATA(nlh), "rtk_tr142_nl_init User init pid.");

	iov.iov_base = (void *)nlh;
	iov.iov_len = nlh->nlmsg_len;
	msg.msg_name = (void *)&dest_addr;
	msg.msg_namelen = sizeof(dest_addr);
	msg.msg_iov = &iov;
	msg.msg_iovlen = 1;

	DEBUG_MSG("Sending message to kernel\n");
	sendmsg(tr142ScoketFd, &msg, 0);
	*sock = tr142ScoketFd;

	return tr142ScoketFd;
}

int daemon_init(int dochdir, int doclose)
{
	pid_t pid;
	int i, max_fd;

	if ((pid = fork()) != 0)
		exit(0);

	setsid();

	signal(SIGHUP, SIG_IGN);
	if ((pid = fork()) != 0)
		exit(0);

	max_fd = sysconf(_SC_OPEN_MAX);
	for (i = 0; i < max_fd; ++i)
	{
		if (i == STDIN_FILENO ||
			i == STDOUT_FILENO ||
			i == STDERR_FILENO)
			continue;
		close(i);
	}
	
	if (dochdir) chdir("/");
	
	if (doclose)
	{
		close(STDIN_FILENO);
		close(STDOUT_FILENO);
		close(STDERR_FILENO);

		open("/dev/null", O_RDONLY);
		open("/dev/null", O_WRONLY);
		open("/dev/null", O_RDWR);
	}
	return 0;
}

int main(int argc, char **argv)
{
	int maxfdp = 0, retval = 0;
	int tr142ScoketFd = (-1);
	fd_set rfds;

	/* Daemonizing */
	daemon_init(1, 0);

	/* Handle Signals */
	signal(SIGCHLD, sig_chld);

	/* init socket */
	rtk_tr142_feature_init();
	write_tr142_user_pid(&tr142ScoketFd);

	if (tr142ScoketFd != (-1))
	{
		maxfdp = (tr142ScoketFd > (maxfdp - 1)) ? (tr142ScoketFd + 1) : maxfdp;
	}

	retval = rtk_tr142_feature_api(TR142_FEATURE_API_INIT_LIB);
	printf("TR142_FEATURE_API_INIT_LIB ret = %d\n", retval);
	app_log_enable = rtk_tr142_feature_api(TR142_FEATURE_API_SET_LOG_ENABLE);
	printf("tr142_app app_log_enable = %d\n", app_log_enable);

	/* Main Loop */
	DEBUG_MSG("Start tr142_app main loop");
	while (1)
	{
		FD_ZERO(&rfds);
		if (tr142ScoketFd != (-1))
		{
			FD_CLR(tr142ScoketFd, &rfds);
			FD_SET(tr142ScoketFd, &rfds);
		}

		retval = select(FD_SETSIZE, &rfds, NULL, NULL, NULL);
		if (retval == -1)
		{
			DEBUG_MSG("Error select() \n");
		}
		else if (retval)
		{
			if ((tr142ScoketFd != (-1)) && FD_ISSET(tr142ScoketFd, &rfds))
			{
				read_tr142_event(tr142ScoketFd);
			}
		}
	}

	return 0;
}


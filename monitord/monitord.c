#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/epoll.h>
#include <sys/timerfd.h>
#include <sys/wait.h>
#include <rtk/utility.h>

#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>
#include <linux/inotify.h>


static int timeout_monirotd = 15;
static int debug = 0;
int monitor_epollfd = -1;
int monitor_timerfd = -1;
int need_update_list = 0;

void debug_printf(const char *function, int line, const char *fmt, ...)
{
	va_list va;
	char tmpbuf[512] = {0};

	if (debug) {
		va_start(va, fmt);
		vsnprintf(tmpbuf, sizeof(tmpbuf),fmt, va);
		va_end(va);
		printf("[%s:%d] %s\n", function, line, tmpbuf);
	}
}
#define DEBUG_MSG(fmt, args...) debug_printf(__FUNCTION__, __LINE__, (const char*)fmt, ##args)

struct process_node
{
	struct process_node *next;
	void *data;
};
struct process_node *ProcessList = NULL;

static void sig_chld(int dummy)
{
	int status;
	pid_t pid;
	
	while ((pid = waitpid(-1, &status, WNOHANG)) > 0);
	return;
}

static void log_monitord_pid()
{
	FILE *f = NULL;
	pid_t pid;

	pid = getpid();
	DEBUG_MSG("monitord pid = %d", pid);

	if ((f = fopen(MONITORD_PID, "w")) == NULL)
		return;
	fprintf(f, "%d\n", pid);
	fclose(f);
}

int push_data(struct process_node **root, void *data)
{
	struct process_node *new_node;

	if ((root == NULL) || (data == NULL))
		return -1;

	new_node = malloc(sizeof(struct process_node));
	if (new_node == NULL)
		return -1;

	new_node->next = NULL;
	new_node->data = data;

	while (*root)
		root = &(*root)->next;
	*root = new_node;

	return 0;
}

void *pop_data(struct process_node **root)
{
	struct process_node *c;
	void *data;

	if ((root == NULL) || (*root == NULL))
		return NULL;

	c = *root;
	*root = c->next;
	data = c->data;
	free(c);
	return data;
}

static void clear_ProcessList(struct process_node **List)
{
	char *process = NULL;

	if (List == NULL || *List == NULL)
		return;

	while ((process = (char *)pop_data(List)) != NULL)
		free(process);

	*List = NULL;
	return;
}

void printf_monitor_list(void)
{
	if (debug) {
		struct process_node *pn = ProcessList;
		DEBUG_MSG("===== ProcessList =====");
		while (pn != NULL) {
			char *process_name = pn->data;
			DEBUG_MSG("%s", process_name);
			pn = pn->next;
		}
		DEBUG_MSG("=======================");
	}
	return;
}

void set_need_update_list(void)
{
	if (need_update_list != 1)
		need_update_list = 1;
}

void reload_monitor_list(void)
{
	FILE *fp = NULL;
	char *p = NULL;
	char p_name[16] = {0};
	DEBUG_MSG("Get SIGUSR1");

	clear_ProcessList(&ProcessList);

	fp = fopen(MONITOR_LIST, "r");
	if (fp) {

		while (fgets(p_name, sizeof(p_name), fp)) {
			p = strchr(p_name, '\n');
			if (p) {
				*p = '\0';
			}

			if (push_data(&ProcessList, (void *)strdup(p_name)) == -1) {
				clear_ProcessList(&ProcessList);
			}
		}
		fclose(fp);
	}

	printf_monitor_list();

	return;
}

int check_process_status(char *process_name)
{
	char cmd[256] = {0}, pidstr[8] = {0};
	char *p = NULL;
	int retry = 0, ret = 0;
	FILE *fp = NULL;
	snprintf(cmd, sizeof(cmd), "ps | grep -w \"%s\" | egrep -v grep | awk '{ print $1 }'", process_name);
	while (fp == NULL && retry < 5) {
		fp = popen(cmd, "r");
		retry++;
		usleep(100000); // 100ms
	}

	if (fp != NULL) {
		while (fgets(pidstr, sizeof(pidstr), fp)) {
			p = strchr(pidstr, '\n');
			if (p) {
				*p = '\0';
			}
			if (strlen(pidstr) && atoi(pidstr)) {
				ret = 1;
				break;
			}
		}
		pclose(fp);
	}

	DEBUG_MSG("%s(%d) is %s", process_name, atoi(pidstr), (ret == 1) ? "on":"off");
	return ret;
}

static void *cwmp_thread(void *arg)
{
#if defined(CONFIG_E8B)
	va_niced_cmd("/bin/cwmpClient", 0, 0);
#else
	va_cmd("/bin/cwmpClient", 0, 0);
#endif
	return NULL;
}
#if defined(CONFIG_GPON_FEATURE)
static void *omci_thread(void *arg)
{
	char cmd[256] = {0}, moduleStr[20] = {0};
	FILE *fp = NULL;
	char *p = NULL;
	int retry = 0;
	int i;
	char modulePrefixStr[4][20] = {{"bdp_"}, {"rdp_"}, {"me_"}, {"mc_"}};
		
	/*remove all omci kernel modules*/
	for( i = 0; i < 4; i++) 
	{
		while(1)
		{
			retry = 0;
			snprintf(cmd, sizeof(cmd), "grep ^%s /proc/modules | awk '{ print $1 }'", modulePrefixStr[i]);

			while (fp == NULL && retry < 5) {
				fp = popen(cmd, "r");
				retry++;
				usleep(100000); // 100ms
			}

			if (fp != NULL) {
				if ( fgets(moduleStr, sizeof(moduleStr), fp) != NULL) {
					p = strchr(moduleStr, '\n');
					if (p) {
						*p = '\0';
					}
					
					va_cmd("/bin/rmmod", 1, 1, moduleStr);
					//sleep(1); // 1s
				} else { 
					pclose(fp);
					fp = NULL;
					break;
				}
				pclose(fp);
				fp = NULL;
				
			}		
		}
	}
	sleep(1);
	va_cmd("/bin/rmmod", 1, 1, "rtk_tr142");
	va_cmd("/bin/rmmod", 1, 1, "pf_rg");
	va_cmd("/bin/rmmod", 1, 1, "omcidrv");
	sleep(1);
	
	/*restart omciapp*/
#if defined(CONFIG_E8B)
	va_niced_cmd("/etc/insdrv.sh", 0, 1);
	va_niced_cmd("/etc/runomci.sh", 0, 1);
#else
	va_cmd("/etc/insdrv.sh", 0, 1);
	va_cmd("/etc/runomci.sh", 0, 1);
#endif
	sleep(1);
	/*Re-sync /proc/omci/wanInfo*/
	#if defined(CONFIG_RTK_L34_ENABLE)
	RTK_RG_Sync_OMCI_WAN_INFO(SYNC_OMCI_WAN_INFO_ALL);
	#endif
	return NULL;
}
#endif
#if defined(CONFIG_USER_OPENJDK8) && (defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC))
static void *java_thread(void *arg)
{
	//va_cmd("/etc/scripts/java_start", 0, 0);
	//pthread_exit(NULL);
	system("/etc/scripts/java_start &");
	return NULL;
}

static void *osgi_server_thread(void *arg)
{
	//va_cmd("/etc/scripts/java_start", 0, 0);
	//pthread_exit(NULL);
	system("/bin/osgi_server &");
	return NULL;
}

#endif

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
static void *dnsMsg_thread(void *arg)
{
	//va_cmd("/etc/scripts/java_start", 0, 0);
	//pthread_exit(NULL);
	system("/bin/dns_msgserver &");
	return NULL;
}

static void *rsniffer_thread(void *arg)
{
	//va_cmd("/etc/scripts/java_start", 0, 0);
	//pthread_exit(NULL);
	system("/bin/rsniffer &");
	return;
}
#endif

#if defined(CONFIG_CMCC)
const char DHCPD_CONF[] = "/var/udhcpd/udhcpd.conf";
const char DHCPD[] = "/bin/udhcpd";
static void *udhcpd_thread(void *arg)
{
	unsigned char dhcp_mode;
	int ret_val;
	mib_get_s( MIB_DHCP_MODE, (void *)&dhcp_mode, sizeof(dhcp_mode));
	if(dhcp_mode==DHCP_LAN_SERVER)
	{
		ret_val=setupDhcpd();
		if (ret_val == 1)
			va_niced_cmd(DHCPD, 2, 0, "-S", DHCPD_CONF);
	}

	return;
}
#endif


static void *systemd_thread(void *arg)
{
	//va_cmd("/etc/scripts/java_start", 0, 0);
	//pthread_exit(NULL);
	system("/bin/systemd &");
	return NULL;
}

#if defined(CONFIG_USER_P0F) 
static void *p0f_thread(void *arg)
{
	system("/bin/p0f -i br0 -p -f /etc/p0f.fp -s /var/run/p0f.sock -d");
	return NULL;
}
#endif

#ifdef CONFIG_CU_DPI
static void *informgetd_thread(void *arg)
{
	printf("%s:%d:start informgetd!\n",__func__,__LINE__);
	va_cmd("/bin/informgetd", 0, 0);
	return;
}
#endif

void handle_monitor_process(void)
{
	DEBUG_MSG("monitoring");
	uint64_t garbage;
	read(monitor_timerfd, &garbage, sizeof(uint64_t));

	if (need_update_list)
	{
		reload_monitor_list();
		need_update_list = 0;
	}

	printf_monitor_list();

	struct process_node *pn = ProcessList;
	while (pn != NULL) {
		char *process_name = pn->data;
		if (check_process_status(process_name) == 0) {
#if defined(CONFIG_USER_OPENJDK8) && (defined(CONFIG_CMCC) || defined(CONFIG_CU))
			if(strcmp(process_name, "java"))
#endif
				printf("[monitord %s] died!\n", process_name);

			if (strcmp(process_name, "cwmpClient") == 0) {
				pthread_t cwmpClient_tid = 0;
				if (pthread_create(&cwmpClient_tid, NULL, cwmp_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(cwmpClient_tid);
			}
#if defined(CONFIG_GPON_FEATURE)
			else if (strcmp(process_name, "omci_app") == 0) {
				pthread_t omciapp_tid = 0;
				if (pthread_create(&omciapp_tid, NULL, omci_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(omciapp_tid);	
			}
#endif
#if defined(CONFIG_USER_OPENJDK8) && (defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC))
			else if (strcmp(process_name, "java") == 0) {
				if(check_process_status("java_start") == 0){
					printf("[%s] died!\n", process_name);
					pthread_t java_tid = 0;
					if (pthread_create(&java_tid, NULL, java_thread, 0) != 0) {
						DEBUG_MSG("pthread_create error");
					}
					pthread_detach(java_tid);
				}
			}

			else if (strcmp(process_name, "osgi_server") == 0) {
				pthread_t osgi_server_tid = 0;
				if (pthread_create(&osgi_server_tid, NULL, osgi_server_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(osgi_server_tid);
			}
#endif
#ifdef CONFIG_USER_LANNETINFO
			else if (strcmp(process_name, "lanNetInfo") == 0) {
				printf("Restart lanNetInfo !!\n");
				restartlanNetInfo();	
			}
#endif
			else if (strcmp(process_name, "systemd") == 0) {
				pthread_t systemd_tid = 0;
				if (pthread_create(&systemd_tid, NULL, systemd_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(systemd_tid);	
			}
#if defined(CONFIG_USER_DNSMASQ_DNSMASQ)
			else if(strcmp(process_name, "dnsmasq") == 0){
				printf("Restart Dnsmasq !!\n");
				restart_dnsrelay();
			}
#endif
#if (defined(CONFIG_YUEME) || defined(CONFIG_CU_BASEON_YUEME)) && defined(WLAN_SUPPORT)
			else if(strcmp(process_name, WLAN_MONITOR_DAEMON) == 0){
				printf("Restart %s !!\n", WLAN_MONITOR_DAEMON);
				rtk_wlan_monitor_restart_daemon();
			}
#endif
#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
			else if (strcmp(process_name, "dns_msgserver") == 0) {
				pthread_t dns_tid = 0;
				if (pthread_create(&dns_tid, NULL, dnsMsg_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(dns_tid);	
			}
			else if (strcmp(process_name, "rsniffer") == 0) {
				pthread_t tid = 0;
				if (pthread_create(&tid, NULL, rsniffer_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(tid);	
			}
#endif
#if defined(CONFIG_USER_P0F) 
			else if (strcmp(process_name, "p0f") == 0) {
				pthread_t p0f_tid = 0;
				if (pthread_create(&p0f_tid, NULL, p0f_thread, 0) != 0) {
					DEBUG_MSG("pthread_create error");
				}
				pthread_detach(p0f_tid);	
			}
#endif
#ifdef CONFIG_CU_DPI
			else if (strcmp(process_name, "informgetd") == 0) {
				pthread_t informgetd_tid = 0;
				if (pthread_create(&informgetd_tid, NULL, informgetd_thread, 0) != 0) {
					DEBUG_MSG("informgetd pthread_create error");
				}
				pthread_detach(informgetd_tid); 
			}
#endif
#if defined(CONFIG_CMCC)
		else if (strcmp(process_name, "udhcpd") == 0) {
			pthread_t tid = 0;
			if (pthread_create(&tid, NULL, udhcpd_thread, 0) != 0) {
				DEBUG_MSG("pthread_create error");
			}
			pthread_detach(tid);	
		}
#endif
		}
		pn = pn->next;
	}
	return;
}

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define EVENT_BUF_LEN     ( 1024 * ( EVENT_SIZE + 16 ) )

static void *conf_reload(void *arg);
static void *conf_reload(void *arg)
{
	int length, i = 0;
	int fd;
	int wd;
	char buffer[EVENT_BUF_LEN];

	/*creating the INOTIFY instance*/
	fd = inotify_init();
	/*checking for error*/
	if (fd < 0) {
		perror("inotify_init");
	}
	/*adding the "/var/osgi_app/security" directory into watch list. Here, the suggestion is to validate the existence of the directory before adding into monitoring list.*/
	wd = inotify_add_watch(fd, "/var", IN_CREATE | IN_DELETE | IN_MODIFY);
	/*read to determine the event change happens on "/var/osgi_app/security" directory. Actually this read blocks until the change event occurs*/
	for ( ; ;){
		i = 0;
		length = read(fd, buffer, EVENT_BUF_LEN);
 
		/*checking for error*/
		if (length < 0) {
			perror("read");
		}
 
		/*actually read return the list of change events happens. Here, read the change event one by one and process it accordingly.*/
		while (i < length) {
			struct inotify_event *event = (struct inotify_event *) &buffer[i];
			if (event->len) {
				if (event->mask & IN_CREATE || event->mask & IN_DELETE || event->mask & IN_MODIFY) {
					if(!strcmp(event->name, "monitor_list")){
						printf("New file %s change.\n", event->name);
						set_need_update_list();
					}
				} 
			}
			i += EVENT_SIZE + event->len;
		}
	}
	inotify_rm_watch(fd, wd);
	close(fd);
}

void create_conf_reload_thread(void);
void create_conf_reload_thread()
{
	pthread_t per_tid = 0;
	if (pthread_create(&per_tid, NULL, conf_reload, NULL) != 0) {
			printf("[%s:%d] pthread_create error\n", __FUNCTION__, __LINE__);
	}
	else{
		pthread_detach(per_tid);
	}
}

int main(int argc, char **argv)
{
	int i = 0, num_ev = 0;
	struct itimerspec timer = {0};
	pid_t pid;

#ifdef CONFIG_RTK_IPV6_LOGO_TEST
	//Ready && CE-router Logo do not need monitord
	unsigned char logoTestMode=0;
	if ( mib_get_s( MIB_V6_LOGO_TEST_MODE, (void *)&logoTestMode, sizeof(logoTestMode)) ){
		if (logoTestMode)
			return 0;
	}
#endif

	if (argc >= 2) {
		for (i = 1; i < argc; i++) {
			if (strcmp(argv[i], "-d") == 0) {
				debug = 1;
			}
			else if (strcmp(argv[i], "-t") == 0) {
				if (atoi(argv[i + 1]) > 0) {
					timeout_monirotd = atoi(argv[i + 1]);
				}
			}
		}
	}
	printf("===== monitord =====\n");
	printf("Debug message: %s\n", (debug == 1) ? "on":"off");
	printf("Monitor Timer: %d sec.\n", timeout_monirotd);

#if defined(CONFIG_CMCC) || defined(CONFIG_CU_BASEON_CMCC)
	//do not daemonizing
#else
	/* Daemonizing */
	pid = fork();
	if (pid < 0) {
		DEBUG_MSG("fork error");
		exit(1);
	}
	else if (pid > 0) {
		DEBUG_MSG("parent exits");
		exit(0);
	}

	/* Process Independency */
	if (setsid() < 0) {
		DEBUG_MSG("setsid error");
		exit(1);
	}

	/* Fork again, daemon process is re-parented to init(PID 1) */
	pid = fork();
	if (pid < 0) {
		DEBUG_MSG("fork error");
		exit(1);
	}
	else if (pid > 0) {
		DEBUG_MSG("parent exits");
		exit(0);
	}
#endif

	/* Handle Signals */
	signal(SIGCHLD, sig_chld);
	signal(SIGUSR1, (void*)set_need_update_list);

	/* Setup Timer */
	#define MAX_EPOLL_EVENT 2
	struct epoll_event events[MAX_EPOLL_EVENT];
	monitor_epollfd = epoll_create(MAX_EPOLL_EVENT);
	if (monitor_epollfd < 0) {
		DEBUG_MSG("epoll_create fail");
		return 0;
	}

	if (monitor_timerfd == -1) {
		struct epoll_event ev;

		monitor_timerfd = timerfd_create(CLOCK_MONOTONIC, 0);
		if (monitor_timerfd == -1) {
			DEBUG_MSG("timerfd_create fail");
			return 0;
		}

		ev.events = EPOLLIN | EPOLLET;
		if (epoll_ctl(monitor_epollfd, EPOLL_CTL_ADD, monitor_timerfd, &ev) == -1) {
			DEBUG_MSG("epoll_ctl fail");
			return 0;
		}
	}
	else {
		timerfd_gettime(monitor_timerfd, &timer);
	}

	timer.it_value.tv_sec = timeout_monirotd;
	timer.it_value.tv_nsec = 0;
	timer.it_interval.tv_sec = timeout_monirotd;
	timer.it_interval.tv_nsec = 0;

	if(timerfd_settime(monitor_timerfd, 0, &timer, NULL) == -1) {
		DEBUG_MSG("timerfd_settime fail");
	}

	log_monitord_pid();
	reload_monitor_list();
	create_conf_reload_thread();

	/* Main Loop */
	DEBUG_MSG("Start monitord main loop");
	while (1)
	{
		num_ev = epoll_wait(monitor_epollfd, events, MAX_EPOLL_EVENT, -1);
		if (num_ev > 0) {
			for (i = 0; i < num_ev; i++) {
				handle_monitor_process();
			}
		}
	}

	return 0;
}

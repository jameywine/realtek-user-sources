#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <strings.h>
#include <errno.h>
#include <asm/types.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/if_ether.h>
#include <net/if_arp.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <stdarg.h> 
#include <signal.h>
#include <arpa/inet.h>
#include <sys/sysinfo.h>
#include <sys/stat.h>

#if defined(__GLIBC__)
//copy from linux/if_bridge.h
#include <linux/if_ether.h>
#define BRCTL_GET_VERSION 0
#define BRCTL_GET_BRIDGES 1
#define BRCTL_ADD_BRIDGE 2
#define BRCTL_DEL_BRIDGE 3
#define BRCTL_ADD_IF 4
#define BRCTL_DEL_IF 5
#define BRCTL_GET_BRIDGE_INFO 6
#define BRCTL_GET_PORT_LIST 7
#define BRCTL_SET_BRIDGE_FORWARD_DELAY 8
#define BRCTL_SET_BRIDGE_HELLO_TIME 9
#define BRCTL_SET_BRIDGE_MAX_AGE 10
#define BRCTL_SET_AGEING_TIME 11
#define BRCTL_SET_GC_INTERVAL 12
#define BRCTL_GET_PORT_INFO 13
#define BRCTL_SET_BRIDGE_STP_STATE 14
#define BRCTL_SET_BRIDGE_PRIORITY 15
#define BRCTL_SET_PORT_PRIORITY 16
#define BRCTL_SET_PATH_COST 17
#define BRCTL_GET_FDB_ENTRIES 18
struct __fdb_entry {
        __u8 mac_addr[ETH_ALEN];
        __u8 port_no;
        __u8 is_local;
        __u32 ageing_timer_value;
        __u8 port_hi;
        __u8 pad0;
        __u16 unused;
};
#else
#include <linux/if_bridge.h>
#endif
extern char *if_indextoname (unsigned int __ifindex, char *__ifname);

#ifndef IFNAMSIZ
#define	IFNAMSIZ	16
#endif
#ifndef INET6_ADDRSTRLEN
#define INET6_ADDRSTRLEN 46
#endif
#define ARP_MONITOR_RESULT	"/tmp/arp_monitor_info"
#define ARP_MONITOR_RESULT2	"/tmp/arp_monitor_info2"
#define ARP_MONITOR_RUNFILE	"/var/run/arp_monitor.pid"
static int TIMEOUT=120;
static int NEIGHBOR_TIMEOUT=0;
static int NEIGHBOR_FAIL_COUNT=3;
static int DUMP_NEIGHBOR_FILE=0;
#define NEIGHBOR_MAX_COUNT 2048
#define MAC_BCAST_ADDR		(unsigned char *) "\xff\xff\xff\xff\xff\xff"
typedef unsigned int u_int32_t;
long monitor_time = 0;
long next_monitor_time = 0;
char filterIntf[IFNAMSIZ+1]={0};
int filterIntf_fullmatch=1;

typedef enum {
	E_ERROR = 0x1,
	E_INFO = 0x2,
	E_DEBUG = 0x4
}E_LEVEL_t;

#define W_PRINT_ERRNO(s) w_printf(E_ERROR, __FUNCTION__, __LINE__ , s ": %s", strerror(errno));
#define W_PRINT(l,s,arg...) w_printf(l, __FUNCTION__, __LINE__, s, ##arg);

int w_printf(E_LEVEL_t lv, const char *funcN, unsigned int funcL, const char *fmt, ...);

struct arpMsg {
	u_short htype;				/* hardware type (must be ARPHRD_ETHER) */
	u_short ptype;				/* protocol type (must be ETH_P_IP) */
	u_char  hlen;				/* hardware address length (must be 6) */
	u_char  plen;				/* protocol address length (must be 4) */
	u_short operation;			/* ARP opcode */
	u_char  sHaddr[6];			/* sender's hardware address */
	u_char  sInaddr[4];			/* sender's IP address */
	u_char  tHaddr[6];			/* target's hardware address */
	u_char  tInaddr[4];			/* target's IP address */
	u_char  pad[18];			/* pad for min. Ethernet payload (60 bytes) */
};

typedef struct _ARP_Sock{
	char ifname[IFNAMSIZ+1];
	u_int32_t sip;
	unsigned char smac[6];
	int sock;
}ARP_Sock;

typedef struct _neighbors{
	long time;
	long uptime;
	unsigned char mac_data[6];
	unsigned char ip_data[sizeof(unsigned int)*4];
	unsigned char ipv4_address[4]; //snoop arp to get ipv4 address(is_remote_host)
	int family;
	unsigned char fail_count;
	unsigned char fail_check;
	unsigned char is_static;
	unsigned char is_remote_host;
	char real_ifname[IFNAMSIZ+1];
	struct _neighbors *prev;
	struct _neighbors *next;
} neighbors;

typedef struct _intfList{;
	char ifname[IFNAMSIZ+1];
	int neighbors_count;
	neighbors *__neighbor_list_head;
	neighbors *__neighbor_list_tail;
	struct _intfList *prev;
	struct _intfList *next;
} intfList;

static int debug = 0;
static unsigned int debug_level = E_INFO | E_ERROR | E_DEBUG;
static int flush_neighbors_check = 0;
static intfList *__intf_list_head = NULL;
static intfList *__intf_list_tail = NULL;
static int neighbor_total_count = 0;
static int handle_SIGUSR1 = 0;
static ARP_Sock global_arp_sock;

neighbors* find_neighbor_entry(int family, const char *ip_data, int len, const char *ifname);
neighbors* find_neighbor_entry2(const unsigned char *mac_data, int len, char *ifname);
neighbors* insert_neighbor_entry(int family, const unsigned char *ip_data, int ip_len, const unsigned char *mac_data, int mac_len, const char *ifname, unsigned char is_static, const char *real_ifname);
int del_neighbor_entry(neighbors *n, const char *ifname);
int dump_neighbors();
int print_neighbors();
int handle_neighbors();
int flush_neighbors();
int del_neighbor_entry2(neighbors *n, intfList *intf);

#define NDA_RTA(r)  ((struct rtattr*)(((char*)(r)) + NLMSG_ALIGN(sizeof(struct ndmsg))))
static void log_pid()
{
	FILE *f;
	pid_t pid;
	char *pidfile = ARP_MONITOR_RUNFILE;

	pid = getpid();

	if((f = fopen(pidfile, "w")) == NULL)
		return;
	fprintf(f, "%d\n", pid);
	fclose(f);
}

int get_ifname_by_macaddr(const char *brname, unsigned char *macaddr, char *ifname)
{
	int br_socket_fd = -1, ret = 0;
	unsigned char macZero[6] = {0,0,0,0,0,0};
	
	if(brname == NULL || macaddr == NULL || ifname == NULL || 
		*brname == '\0' || memcmp(macaddr, macZero, 6) == 0)
		return 0;

	if (strncmp(brname, "br", strlen("br")) != 0)
		return -1;

	if ((br_socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	{
		return -1;
	}
	else
	{
		struct __fdb_entry fdb[256];
		unsigned long args[4];
		struct ifreq ifr;
		int ifindices[256];
		int list_num = 0, i, num, offset = 0, fdb_num, found = 0;
		unsigned long list_args[4] = { BRCTL_GET_PORT_LIST, (unsigned long)ifindices, 256, 0 };
		struct ifreq list_ifr;

		memset(&ifr, 0, sizeof(ifr));
		memset(ifindices, 0, sizeof(ifindices));
		strncpy(ifr.ifr_name, brname, IFNAMSIZ);
		ifr.ifr_data = (char *) &list_args;
		
		list_num = ioctl(br_socket_fd, SIOCDEVPRIVATE, &ifr);
		if (list_num < 0) {
			close(br_socket_fd);
			return -1;
		}
		
		memset(&ifr, 0, sizeof(ifr));
		fdb_num = sizeof(fdb)/sizeof(struct __fdb_entry);
		args[0] = BRCTL_GET_FDB_ENTRIES;
		args[1] = (unsigned long)fdb;
		args[2] = fdb_num;
		memcpy(ifr.ifr_name, brname, IFNAMSIZ);
		((unsigned long *)(&ifr.ifr_data))[0] = (unsigned long)args;
		
		ret = offset = 0;
		do{
			args[3] = offset;
			num = ioctl(br_socket_fd, SIOCDEVPRIVATE, &ifr);

			for (i = 0; i < num; i++) {
				struct __fdb_entry *f = fdb + i;

				if (memcmp(f->mac_addr, macaddr, 6) == 0) {
					if_indextoname(ifindices[f->port_no], ifname);
					ret = 1;
					break;
				}
			}
			if(num > 0 && num >= fdb_num)
				offset += num;
		} while((num > 0 && num >= fdb_num) && ret == 0);
			
		close(br_socket_fd);
	}
	
	return ret;
}

int parse_rtattr(struct rtattr *tb[], int max, struct rtattr *rta, int len)
{
	while (RTA_OK(rta, len)) {
		if (rta->rta_type <= max)
			tb[rta->rta_type] = rta;
		rta = RTA_NEXT(rta,len);
	}

	return 0;
}
int process_neighbor(struct nlmsghdr *h)
{
	struct ndmsg *r = NLMSG_DATA(h);
	int len = h->nlmsg_len;
	char ifname[IFNAMSIZ+1] = {0};
	char real_ifname[IFNAMSIZ+1] = {0};
	char buf[128] = {0};
	unsigned char ip[INET6_ADDRSTRLEN+1];
	unsigned char mac[20] = {0}, *p, is_static = 0;
	struct rtattr *tb[NDA_MAX+1];
	const char *state;
	neighbors *nb_ebtry = NULL;
	struct sysinfo info;
	int ret = 0;
	
	if (h->nlmsg_type != RTM_NEWNEIGH && h->nlmsg_type != RTM_DELNEIGH) {
		W_PRINT(E_ERROR, "Not RTM_NEWNEIGH: %08x %08x %08x\n",
			h->nlmsg_len, h->nlmsg_type, h->nlmsg_flags);
		return 0;
	}

	len -= NLMSG_LENGTH(sizeof(*r));
	if (len < 0) {
		W_PRINT(E_ERROR, "BUG: wrong nlmsg len %d\n", len);
		return -1;
	}

	if_indextoname(r->ndm_ifindex, ifname);
//#ifdef CONFIG_YUEME
	if(filterIntf[0]){
		if(filterIntf_fullmatch)
			if(strcmp(ifname, filterIntf)) return 0;
		else
			if(strncmp(ifname, filterIntf, strlen(filterIntf))) return 0;
	}
//#endif
	memset(tb, 0, sizeof(tb));
	parse_rtattr(tb, NDA_MAX, NDA_RTA(r), len);

	if (tb[NDA_DST])
	{
		inet_ntop(r->ndm_family, RTA_DATA(tb[NDA_DST]), ip, sizeof(ip)-1);
		if (tb[NDA_LLADDR]) {
			p = RTA_DATA(tb[NDA_LLADDR]);
			sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *p, *(p+1), *(p+2), *(p+3), *(p+4), *(p+5));
		}

		switch(r->ndm_state){
			case NUD_INCOMPLETE: state="NUD_INCOMPLETE"; break;
			case NUD_REACHABLE: state="NUD_REACHABLE"; break; 
			case NUD_STALE: state="NUD_STALE"; break;     
			case NUD_DELAY: state="NUD_DELAY"; break;     
			case NUD_PROBE: state="NUD_PROBE"; break;     
			case NUD_FAILED: state="NUD_FAILED"; break;    
			case NUD_NOARP: state="NUD_NOARP"; break;     
			case NUD_PERMANENT: state="NUD_PERMANENT"; break; 
			default: state="NULL"; break; 
		}
		
		if(tb[NDA_CACHEINFO]){
			struct nda_cacheinfo *ci = RTA_DATA(tb[NDA_CACHEINFO]);
			sprintf(buf, ", ndm_refcnt:%d  ndm_confirmed:%d  ndm_used:%d  ndm_updated:%d", ci->ndm_refcnt, ci->ndm_confirmed, ci->ndm_used, ci->ndm_updated);
		}
		
		if (tb[NDA_LLADDR]) {
			ret = get_ifname_by_macaddr(ifname, RTA_DATA(tb[NDA_LLADDR]), real_ifname);
			W_PRINT(E_INFO, "[%s] %s, %s, %s, %s, %s%s\n", (h->nlmsg_type == RTM_NEWNEIGH)?"RTM_NEWNEIGH":"RTM_DELNEIGH", ip, mac, state, ifname, real_ifname, buf);
		}
		
		//if(r->ndm_family != AF_INET) return 0;
		
		//only accept lan port host
		if((ret == 1 && !strncmp(real_ifname, "nas0", 4)) || ret <=0) return 0;
		
		if(h->nlmsg_type == RTM_NEWNEIGH)
		{
			if(r->ndm_state == NUD_REACHABLE || r->ndm_state == NUD_PERMANENT)
			{
				nb_ebtry = find_neighbor_entry(r->ndm_family, RTA_DATA(tb[NDA_DST]), RTA_PAYLOAD(tb[NDA_DST]), ifname);
				if(nb_ebtry)
				{
					sysinfo(&info);
					nb_ebtry->time = info.uptime;
					if(!memcmp(nb_ebtry->mac_data , RTA_DATA(tb[NDA_LLADDR]), 6))
					{
						nb_ebtry->fail_count = 0;
					}
					else nb_ebtry->fail_check = 1;
				}
				else
				{
					if(r->ndm_state == NUD_PERMANENT)
						is_static = 1;
					nb_ebtry = insert_neighbor_entry(r->ndm_family, RTA_DATA(tb[NDA_DST]), RTA_PAYLOAD(tb[NDA_DST]), RTA_DATA(tb[NDA_LLADDR]), RTA_PAYLOAD(tb[NDA_LLADDR]), ifname, is_static, real_ifname);
					if(nb_ebtry)
					{
						nb_ebtry->fail_count = 0;
					}
				}
			}
			else if(r->ndm_state == NUD_FAILED || r->ndm_state == NUD_STALE)
			{
				nb_ebtry = find_neighbor_entry(r->ndm_family, RTA_DATA(tb[NDA_DST]), RTA_PAYLOAD(tb[NDA_DST]), ifname);
				if(nb_ebtry)
				{
					nb_ebtry->fail_check = 1;
				}
				/*Check again if need; so it will delete and suddenly live again, to arpin again make sure not wrong judgement*/
				/*else if(r->ndm_state == NUD_STALE)
				{
					nb_ebtry = insert_neighbor_entry(r->ndm_family, RTA_DATA(tb[NDA_DST]), RTA_PAYLOAD(tb[NDA_DST]), RTA_DATA(tb[NDA_LLADDR]), RTA_PAYLOAD(tb[NDA_LLADDR]), ifname, is_static);
					if(nb_ebtry)
					{
						nb_ebtry->fail_check = 1;
					}
				}*/
			}
		}
		else 
		{
			nb_ebtry = find_neighbor_entry(r->ndm_family, RTA_DATA(tb[NDA_DST]), RTA_PAYLOAD(tb[NDA_DST]), ifname);
			if(nb_ebtry)
			{
				if(r->ndm_state == NUD_NOARP || r->ndm_state == NUD_NONE)
				{
					del_neighbor_entry(nb_ebtry, ifname);
				}
				else nb_ebtry->fail_check = 1;
			}
		}
		
		return 1;
	}

	return 0;
}

void signalHandler(int sig)
{
	if(sig == SIGHUP)
		debug = !debug;
	else if(sig == SIGUSR1)
	{
		if (handle_SIGUSR1 == 0)
			handle_SIGUSR1 = 1;
	}
	else if(sig == SIGUSR2)
		flush_neighbors_check = 1;
}

int daemon_init(int dochdir, int doclose)
{
	pid_t	pid;

	if ( (pid = fork()) != 0)
		exit(0);

	setsid();		

	signal(SIGHUP, SIG_IGN);
	if ( (pid = fork()) != 0)
		exit(0);

	if(dochdir) chdir("/"); 
	
	if(doclose){
		close(STDIN_FILENO);
		close(STDOUT_FILENO);
		//close(STDERR_FILENO);
		
		open("/dev/null", O_RDONLY);
		open("/dev/null", O_WRONLY);
		open("/dev/null", O_RDWR);
	}
	return 0;
}

int help()
{
	printf( "\t-d, daemon mode\n"
			"\t-D, debug mode\n"
			"\t-F [DUMP_NEIGHBOR_FILE], dump neighbor info to file\n"
			"\t-t [TIMEOUT], set timeout for neighbor request interval\n"
			"\t-nf [NEIGHBOR_FAIL_COUNT], set fail count of neighbor entry\n"
			"\t-nt [NEIGHBOR_TIMEOUT], set timeout of neighbor entry\n"
			"\t-i [INTF], set filter interface\n"
			"\tSIGHUP, disable/enable debug mode\n"
			"\tSIGUSR1, dump neighbors status\n"
			"\tSIGUSR2, flush all neighbors\n");
			
	exit(1);
	return 0;
}

int main(  int argc ,  char *argv[]  )
{
    int sock, len, retval, i, daemonlize=0;
    static struct sockaddr_nl   g_addr ;
	char buf[4096], *p = NULL;
	struct iovec iov = {buf, sizeof(buf)} ;
	struct sockaddr_nl sa;
	struct msghdr msg = {(void *)&sa, sizeof(sa), &iov, 1, NULL, 0, 0} ;
	struct nlmsghdr *nh ;
	long t1, t2;
	struct sysinfo info;
	struct timeval timeout_tv;
	fd_set rfds;
	int optval;
	int sock_fd;
	int	ret = 0;			/* return value */
	struct sockaddr addr;		/* for interface name */
	struct arpMsg	*arp;
	struct ethhdr *ethhdr;
	char packet_buf[256];
	unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
	char mac[20] = {0};
	neighbors *n = NULL;
	unsigned short h_proto;
	char brname[IFNAMSIZ+1] = {0};
	char real_ifname[IFNAMSIZ+1] = {0};
	neighbors *nb_ebtry = NULL;
	
	i = 1;
	while(i<argc)
	{
		if(!strcmp(argv[i],"-d")) daemonlize = 1;
		else if(!strcmp(argv[i],"-D")) debug = 1;
		else if(!strcmp(argv[i],"-F")) DUMP_NEIGHBOR_FILE = 1;
		else if(!strcmp(argv[i],"-t")) {
			if((++i)<argc && argv[i] && *(argv[i])){
				TIMEOUT = atoi(argv[i]);
				if(TIMEOUT<=0) {
					printf("Error input value of TIMEOUT !!!\n");
					help();
				}
			}
			else help();
		}
		else if(!strcmp(argv[i],"-nf")) {
			if((++i)<argc && argv[i] && *(argv[i])){
				NEIGHBOR_FAIL_COUNT = atoi(argv[i]);
				if(NEIGHBOR_FAIL_COUNT<=0) {
					printf("Error input value of NEIGHBOR_FAIL_COUNT !!!\n");
					help();
				}
			}
			else help();
		}
		else if(!strcmp(argv[i],"-nt")) {
			if((++i)<argc && argv[i] && *(argv[i])){
				NEIGHBOR_TIMEOUT = atoi(argv[i]);
				if(NEIGHBOR_TIMEOUT<0) {
					printf("Error input value of NEIGHBOR_TIMEOUT !!!\n");
					help();
				}
			}
			else help();
		}
		else if(!strcmp(argv[i],"-t")) {
			if((++i)<argc && argv[i] && *(argv[i])){
				TIMEOUT = atoi(argv[i]);
				if(TIMEOUT<=0) help();
			}
			else help();
		}
		else if(!strcmp(argv[i],"-i")) {
			if((++i)<argc && argv[i] && *(argv[i])){
				memset(filterIntf, 0, sizeof(filterIntf));
				strncpy(filterIntf, argv[i], sizeof(filterIntf)-1);
				if((p = strchr(filterIntf,'+'))){
					*p = '\0';
					filterIntf_fullmatch = 0;
				}
			}
			else help();
		}
		else help();
		i++;
	}

    bzero(  &g_addr, sizeof(g_addr)  ) ;
    g_addr.nl_family = AF_NETLINK ;
    g_addr.nl_groups = RTM_NEWNEIGH ;

    if((sock = socket(AF_NETLINK, SOCK_DGRAM, NETLINK_ROUTE)) < 0)
    {
        fprintf(stderr, "socket() error: %s", strerror(errno)) ;
        return -1 ;
    }

    if(bind(sock, (struct sockaddr *)&g_addr, sizeof(g_addr)) < 0)
    {
		fprintf(stderr, "bind() error: %s", strerror(errno)) ;
        return -1 ;
    }
	
	if(daemonlize) {
		if (daemon_init(1, 0) == -1) {
			perror("fork");
			exit(1);
		}
	}
	
	signal(SIGHUP, signalHandler);
	signal(SIGUSR1, signalHandler);
	signal(SIGUSR2, signalHandler);

	log_pid();
	W_PRINT(E_INFO,"enter\n");
	
	timeout_tv.tv_sec = TIMEOUT;
	timeout_tv.tv_usec = 0;
	
	sysinfo(&info);
	next_monitor_time = info.uptime+TIMEOUT;

	//arp_request_monitor_thread();
	bzero( &global_arp_sock, sizeof(global_arp_sock));
	global_arp_sock.sock=-1;
	if (( sock_fd= socket (PF_PACKET, SOCK_PACKET, htons(ETH_P_ARP))) == -1) {
		W_PRINT_ERRNO("socket");
	}
			
	optval = 1;
	if (setsockopt(sock_fd, SOL_SOCKET, SO_BROADCAST, &optval, sizeof(optval)) == -1) {
		W_PRINT_ERRNO("SOL_SOCKET");
		close(sock_fd);
	}
	else{
		global_arp_sock.sock = sock_fd;
	}
	
    while(1)
    {
		FD_ZERO(&rfds);
		FD_SET(sock, &rfds);
		if(global_arp_sock.sock >=0){
			FD_SET(global_arp_sock.sock, &rfds);
		}
		retval = select(FD_SETSIZE, &rfds, NULL, NULL, &timeout_tv);
		//W_PRINT(E_ERROR,"retval = %d, flush_neighbors_check = %d\n", retval, flush_neighbors_check) ;
		sysinfo(&info);
		if(retval > 0)
		{
			if(FD_ISSET(sock,&rfds))
			{
			len = recvmsg(sock, &msg, 0) ;

			if( len  ==  -1 )
			{
				W_PRINT_ERRNO( "recvmsg" ) ;
			}
			else
			{
				for ( nh = (struct nlmsghdr *) buf ; NLMSG_OK (nh, len) ;nh = NLMSG_NEXT (nh, len))
				{
					if (  nh->nlmsg_type  ==  NLMSG_DONE  )
						return -1 ;

					if (  nh->nlmsg_type  ==  NLMSG_ERROR  )
					{
						continue ;
					}

					if (nh->nlmsg_type == RTM_NEWNEIGH || nh->nlmsg_type == RTM_DELNEIGH)
					{
						process_neighbor(nh);
					}
				}
			}
		}
			else if(FD_ISSET(global_arp_sock.sock,&rfds))
			{
				memset(&packet_buf, 0, sizeof(packet_buf));
				if ((len = recv(global_arp_sock.sock, &packet_buf, sizeof(packet_buf), 0)) > 0)
				{
					p = packet_buf;
					ethhdr = (struct ethhdr *)p;
					sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", ethhdr->h_source[0], ethhdr->h_source[1], ethhdr->h_source[2], ethhdr->h_source[3], ethhdr->h_source[4], ethhdr->h_source[5]);
					W_PRINT(E_INFO,"search mac %s\n", mac);
					n = find_neighbor_entry2(ethhdr->h_source, 6, brname);
					if(n)
					{
						W_PRINT(E_INFO,"found mac %s\n", mac);
						p+=sizeof(struct ethhdr);
						h_proto = ethhdr->h_proto;
						arp = NULL;
						while(h_proto != htons(ETH_P_ARP))
						{
							if(h_proto == htons(ETH_P_8021Q)){
								h_proto = *((unsigned short*)(p+2));
								p += 4;
							}
							else break;
						}
						if(h_proto == htons(ETH_P_ARP)) 
						{
							arp = (struct arpMsg *)p;
							sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *(n->mac_data), *(n->mac_data+1), *(n->mac_data+2), *(n->mac_data+3), *(n->mac_data+4), *(n->mac_data+5));
							W_PRINT(E_INFO,"receive arping, mac %s, %x(%x), %08x, %08x\n", mac, arp->operation, htons(ARPOP_REQUEST), *((u_int *) arp->sInaddr), *((u_int *) arp->tInaddr));
							if(arp->operation == htons(ARPOP_REQUEST))
							{
								memcpy(n->ipv4_address, arp->sInaddr, 4);
							}
						}
					}
					else{
						for(i=0; i < 16; i++){
							snprintf(brname, sizeof(brname), "br%d", i);
							ret = get_ifname_by_macaddr(brname, ethhdr->h_source, real_ifname);
							if(ret==1){ //found lan host
								unsigned char ip_data[sizeof(unsigned int)*4];
								memset(ip_data, 0, sizeof(ip_data));
								nb_ebtry = insert_neighbor_entry(AF_INET6, ip_data, sizeof(ip_data), ethhdr->h_source, 6, brname, 0, real_ifname);
								if(nb_ebtry)
								{
									nb_ebtry->fail_count = 0;
								}								
							}
						}
					}
				}
			}
		}
		if(flush_neighbors_check == 0 && (retval == 0 || info.uptime > next_monitor_time))
		{
			sysinfo(&info);
			t1 = info.uptime;
			monitor_time = t1;
			
			handle_neighbors();
			
			sysinfo(&info);
			t2 = TIMEOUT - (info.uptime-t1);
			if((info.uptime-t1) > TIMEOUT || (info.uptime-t1) > TIMEOUT/2)
				t2 = (TIMEOUT/2);
			else
				t2 = TIMEOUT - (info.uptime-t1);
			next_monitor_time = info.uptime+t2;
			timeout_tv.tv_sec = t2;
			timeout_tv.tv_usec = 0;
			W_PRINT(E_DEBUG,"count:%d, timeout, %u\n", neighbor_total_count, t2);
		}

		if(flush_neighbors_check)
		{
			W_PRINT(E_DEBUG,"\n");
			flush_neighbors();
			flush_neighbors_check = 0;
		}

		if (handle_SIGUSR1 == 1)
		{
			if(DUMP_NEIGHBOR_FILE){
				dump_neighbors();
			}
			else{
				print_neighbors();
			}
			handle_SIGUSR1 = 0;
		}
    }
	
	flush_neighbors();
	
	W_PRINT(E_INFO,"exit\n");
	
	return 0;
}

intfList *find_intf_entry(const char *ifname)
{
	if(ifname == NULL) return NULL;
	intfList *intf = __intf_list_head;
	while(intf)
	{
		if(!strcmp(intf->ifname, ifname))
		{
			break;
		}
		intf = intf->next;
	}
	if(intf){
		W_PRINT(E_DEBUG,"%s\n",ifname);
	}
	else{
		W_PRINT(E_DEBUG,"error find entry %s\n",ifname);
	}
	return intf;
}

intfList *insert_intf_entry(const char *ifname)
{
	intfList *intf = NULL;
	if((intf = calloc(sizeof(intfList), 1)))
	{
		W_PRINT(E_INFO,"%s\n", ifname);
		
		strcpy(intf->ifname, ifname);
		
		if(__intf_list_tail){
			intf->prev = __intf_list_tail;
			__intf_list_tail->next = intf;
			__intf_list_tail = intf;
		}
		else{
			__intf_list_tail = intf;
			__intf_list_head = intf;
		}
	}
	else{
		W_PRINT(E_ERROR,"error insert entry\n");
	}
	
	return intf;
}

int del_intf_entry(intfList *intf)
{
	if(intf == NULL) return 0;
	if(intf->__neighbor_list_head || intf->__neighbor_list_tail)
	{
		W_PRINT(E_ERROR,"error insert entry %s\n", intf->ifname);
		return 0;
	}
	if(__intf_list_head == intf){
		__intf_list_head = intf->next;
		if(__intf_list_head) __intf_list_head->prev = NULL;
		else __intf_list_tail = NULL;
	}
	else if(__intf_list_tail == intf){
		__intf_list_tail = intf->prev;
		if(__intf_list_tail) __intf_list_tail->next = NULL;
		else __intf_list_head = NULL;
	}
	else{
		intf->prev->next = intf->next;
		intf->next->prev = intf->prev;
	}
	intf->next = NULL;
	intf->prev = NULL;
	W_PRINT(E_INFO,"%s\n", intf->ifname);
	
	free(intf);
	return 1;
}

neighbors* find_neighbor_entry(int family, const char *ip_data, int len, const char *ifname)
{
	if(ifname == NULL || ip_data == NULL) return NULL;
	
	intfList *intf = NULL;
	neighbors *n = NULL;
	char ip[INET6_ADDRSTRLEN+1] = {0};
	char mac[20] = {0};
	int is_remote_host=0;

	if(family == AF_INET6) is_remote_host=1;
		
	intf = find_intf_entry(ifname);
	if(intf)
	{
		n = intf->__neighbor_list_head;
		while(n){
			if(n->family == family && !memcmp(n->ip_data, ip_data, len) && n->is_remote_host == is_remote_host)
				break;
			n = n->next;
		}
	}
	
	if(n)
	{
		if(n->ip_data) inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
		if(n->mac_data) sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *(n->mac_data), *(n->mac_data+1), *(n->mac_data+2), *(n->mac_data+3), *(n->mac_data+4), *(n->mac_data+5));
		W_PRINT(E_DEBUG,"%s, %s, %s\n", ip, mac, ifname);
	}
	else {
		inet_ntop(family, ip_data, ip, sizeof(ip)-1);
		W_PRINT(E_DEBUG,"error find entry %s on %s\n", ip, ifname);
	}
	return n;
}

neighbors* find_neighbor_entry2(const unsigned char *mac_data, int len, char *ifname)
{
	if(mac_data == NULL || ifname == NULL) return NULL;
	
	intfList *intf = NULL;
	neighbors *n = NULL;
	char ip[INET6_ADDRSTRLEN+1] = {0};
	char mac[20] = {0};
	int is_found = 0;

	intf = __intf_list_head;
	while(intf)
	{
		n = intf->__neighbor_list_head;
		while(n){
			if(!memcmp(n->mac_data, mac_data, len) && n->is_remote_host==1){
				is_found = 1;
				strcpy(ifname, intf->ifname);
				break;
			}
			n = n->next;
		}
		if(is_found)
			break;
		intf = intf->next;
	}
	
	if(n)
	{
		if(n->ip_data) inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
		if(n->mac_data) sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *(n->mac_data), *(n->mac_data+1), *(n->mac_data+2), *(n->mac_data+3), *(n->mac_data+4), *(n->mac_data+5));
		W_PRINT(E_DEBUG,"%s, %s\n", ip, mac, intf->ifname);
	}
	else {
		sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", mac_data[0], mac_data[1], mac_data[2], mac_data[3], mac_data[4], mac_data[5]);
		W_PRINT(E_DEBUG,"error find entry %s\n", mac);
	}
	return n;
}

neighbors* insert_neighbor_entry(int family, const unsigned char *ip_data, int ip_len, const unsigned char *mac_data, int mac_len, const char *ifname, unsigned char is_static, const char *real_ifname)
{
	struct sysinfo info;
	neighbors *n = NULL, *tmp_n;
	intfList *intf = NULL;
	
	/*if(neighbor_total_count >= NEIGHBOR_MAX_COUNT) {
		fprintf(stderr, "ARPM> Over Neighbor MAX count (%d)\n", neighbor_total_count);
		return NULL;
	}*/
	
	intf = find_intf_entry(ifname);
	if(intf == NULL){
		intf = insert_intf_entry(ifname);
	}
	
	if(!is_static && intf->neighbors_count >= NEIGHBOR_MAX_COUNT)
	{
		n = intf->__neighbor_list_head;
		while(n)
		{
			if(!n->is_static){
				del_neighbor_entry2(n, intf);
				break;
			}
			n = n->next;
		}
	
	}
	
	if(!is_static && intf->neighbors_count >= NEIGHBOR_MAX_COUNT){
		W_PRINT(E_DEBUG, "ARPM> Over Neighbor MAX count (%d)\n", intf->neighbors_count);
		return NULL;
	}
	
	if(intf && (n = calloc(sizeof(neighbors), 1)))
	{
		unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
		unsigned char mac[20] = {0};
		if(ip_data) inet_ntop(family, ip_data, ip, sizeof(ip)-1);
		if(mac_data) sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *mac_data, *(mac_data+1), *(mac_data+2), *(mac_data+3), *(mac_data+4), *(mac_data+5));
		W_PRINT(E_INFO,"%s, %s, %s\n", ip, mac, ifname);
		
		sysinfo(&info);
		n->time = info.uptime;
		n->uptime = info.uptime;
		n->family = family;
		n->is_static = is_static;
		if(ip_data) memcpy(n->ip_data, ip_data, ip_len);
		if(mac_data) memcpy(n->mac_data, mac_data, 6);
		if(n->family==AF_INET6) n->is_remote_host=1;
		strcpy(n->real_ifname, real_ifname);
		
		if(is_static){
			if(intf->__neighbor_list_head){
				n->next = intf->__neighbor_list_head;
				intf->__neighbor_list_head->prev = n;
			}
			else intf->__neighbor_list_tail = n;
			intf->__neighbor_list_head = n;
		}
		else{
			if(intf->__neighbor_list_tail){
				n->prev = intf->__neighbor_list_tail;
				intf->__neighbor_list_tail->next = n;
				intf->__neighbor_list_tail = n;
			}
			else{
				intf->__neighbor_list_tail = n;
				intf->__neighbor_list_head = n;
			}
		}
		intf->neighbors_count++;
		neighbor_total_count++;
	}
	else{
		W_PRINT(E_ERROR,"error insert entry\n");
	}
	
	return n;
}
#if defined(CONFIG_00R0)
#define WIZARD_IN_PROCESS "/tmp/wizard_in_process"

int remove_login_wizard_file(unsigned char* ip)
{
	FILE *fp;
	unsigned char ipaddr[INET6_ADDRSTRLEN+1] = {0};
	if(access(WIZARD_IN_PROCESS, F_OK) == 0)
	{
		if ((fp = fopen(WIZARD_IN_PROCESS, "r"))== NULL){
			W_PRINT(E_ERROR,"ERROR: open file %s error!\n", WIZARD_IN_PROCESS);
			return 0;
		}
		fscanf(fp, "%s\n", ipaddr);
		fclose(fp);
		if (strcmp(ipaddr, ip) == 0) {
			W_PRINT(E_INFO,"unlink the wizard tmp file : %s for ip (%s)\n", WIZARD_IN_PROCESS, ipaddr);
			unlink(WIZARD_IN_PROCESS);
		}
	}
	return 1;
}
#endif
int del_neighbor_entry2(neighbors *n, intfList *intf)
{
	if(intf && n){
		unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
		unsigned char mac[20] = {0};
		if(n->ip_data) inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
		if(n->mac_data) sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *(n->mac_data), *(n->mac_data+1), *(n->mac_data+2), *(n->mac_data+3), *(n->mac_data+4), *(n->mac_data+5));
		W_PRINT(E_INFO,"%s, %s, %s\n", ip, mac, intf->ifname);

#if defined(CONFIG_00R0)
		remove_login_wizard_file(ip);
#endif
		if(intf->__neighbor_list_head == n){
			intf->__neighbor_list_head = n->next;
			if(intf->__neighbor_list_head) intf->__neighbor_list_head->prev = NULL;
			else intf->__neighbor_list_tail = NULL;
		}
		else if(intf->__neighbor_list_tail == n){
			intf->__neighbor_list_tail = n->prev;
			if(intf->__neighbor_list_tail) intf->__neighbor_list_tail->next = NULL;
			else intf->__neighbor_list_head = NULL;
		}
		else{
			n->prev->next = n->next;
			n->next->prev = n->prev;
		}
		n->next = NULL;
		n->prev = NULL;
		free(n);
		intf->neighbors_count--;
		neighbor_total_count--;
		
		return 1;
	}
	else{
		W_PRINT(E_ERROR,"error delete entry\n");
	}
	return 0;
}

int del_neighbor_entry(neighbors *n, const char *ifname)
{
	int ret = 0;
	if(n == NULL || ifname == NULL) return 0;
	
	intfList *intf = NULL;
	intf = find_intf_entry(ifname);
	
	if(intf)
	{
		ret = del_neighbor_entry2(n, intf);
		
		if(intf && intf->neighbors_count <= 0)
			del_intf_entry(intf);
	}
	
	return ret;
}

int print_neighbors()
{
	int count = 0, i=0;
	struct sysinfo info;
	int times;
	char *ifname = NULL;
	intfList *intf = __intf_list_head;
	neighbors *n = NULL;

	sysinfo(&info);
	if(next_monitor_time > info.uptime)
		times = next_monitor_time - info.uptime;
	else
		times = -1;
	printf("Debug: %s\n", (debug)?"on":"off");
	printf("Neighbors: %d\n", neighbor_total_count);
	printf("Next Monitor Timeout: %d\n",times);
	printf(" %4s %16s %18s %8s %10s %5s\n", "ID", "IP", "MAC", "IFNAME", "TIME", "FAIL");
	printf("===========================================================================\n");
	while(intf)
	{
		count += intf->neighbors_count;
		ifname = intf->ifname;
		n = intf->__neighbor_list_head;
		while(n){
			unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
			unsigned char mac[20] = {0};
			inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
			sprintf(mac,"%02X:%02X:%02X:%02X:%02X:%02X", *(n->mac_data), *(n->mac_data+1), *(n->mac_data+2), *(n->mac_data+3), *(n->mac_data+4), *(n->mac_data+5));

			printf(" %c%3d %16s %18s %8s %10lu %5u\n", (n->is_static)?'*':' ', ++i, ip, mac, ifname, n->time, n->fail_count);
			n = n->next;
		}
		intf = intf->next;
	}
	if(neighbor_total_count != count)
		fprintf(stderr, "ARPM>>>>> Error neighbor count %d != %d <<<<<\n", neighbor_total_count, count);

	return 0;
}

int dump_neighbors()
{
	int count = 0, neighbors_count = 0;
	struct sysinfo info;
	int times;
	intfList *intf = __intf_list_head;
	neighbors *n = NULL;
	FILE *farp = NULL, *farp2 = NULL;
	
	farp = fopen(ARP_MONITOR_RESULT, "w+");
	farp2 = fopen(ARP_MONITOR_RESULT2, "w+");
	sysinfo(&info);
	if(next_monitor_time > info.uptime)
		times = next_monitor_time - info.uptime;
	else
		times = -1;
	fprintf(farp, "Neighbors: %d\n", neighbor_total_count);
	fprintf(farp2, "Neighbors: %d\n", neighbor_total_count);
	while(intf)
	{
		count += intf->neighbors_count;
		n = intf->__neighbor_list_head;
		neighbors_count = 0;
		while(n){
			unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
			unsigned char mac[20] = {0};
			sprintf(mac,"%02x:%02x:%02x:%02x:%02x:%02x",n->mac_data[0], n->mac_data[1], n->mac_data[2], n->mac_data[3], n->mac_data[4], n->mac_data[5]);
			if(n->is_remote_host){
				inet_ntop(AF_INET, n->ipv4_address, ip, sizeof(ip)-1);
			}
			else
			inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
			fprintf(farp, "%16s\n", ip);
			fprintf(farp2, "%18s %16s\n", mac, ip);
			n = n->next;
			neighbors_count++;
			if (neighbors_count >= intf->neighbors_count)
				break;
		}
		intf = intf->next;
		if (count >= neighbor_total_count)
			break;
	}
	if(neighbor_total_count != count)
		fprintf(stderr, "ARPM>>>>> Error neighbor count %d != %d <<<<<\n", neighbor_total_count, count);

	fclose(farp);
	fclose(farp2);
	return 0;
}


int flush_intf_neighbors(intfList *intf)
{
	neighbors *nb = NULL, *tmp_nb=NULL;
	W_PRINT(E_DEBUG,"enter, %s\n", intf->ifname);
	
	nb = intf->__neighbor_list_head;
	while(nb){
		tmp_nb = nb->next; 
		del_neighbor_entry2(nb, intf);
		nb = tmp_nb;
	}
	
	intf->__neighbor_list_head = NULL;
	intf->__neighbor_list_tail = NULL;
	intf->next = NULL;
	intf->prev = NULL;
	free(intf);
	
	return 1;
}

int flush_neighbors()
{
	intfList *intf = __intf_list_head, *tmp_intf;
	neighbors *nb = NULL, *tmp_nb = NULL;
	__intf_list_head = NULL;
	__intf_list_tail = NULL;
	W_PRINT(E_DEBUG,"enter\n");
	
	while(intf)
	{
		tmp_intf = intf->next;
		flush_intf_neighbors(intf);
		intf = tmp_intf;
	}
	return 1;
}

int w_printf(E_LEVEL_t lv, const char *funcN, unsigned int funcL, const char *fmt, ...)
{
	if(debug != 1 || !(debug_level & lv)) return 0;
	
	const char *lvStr = NULL, *tmp;
	va_list argList;
	char buf[100];
	int len = 0, maxlen = 99;
	
	va_start(argList, fmt);
	
	switch(lv){
		case E_ERROR:	lvStr = "ERROR"; 	break;
		case E_INFO:	lvStr = "INFO"; 	break;
		case E_DEBUG:	lvStr = "DEBUG"; 	break;
		default:		lvStr = ""; 		break;
	}
	len += snprintf(buf, maxlen, "ARPM> [%s]", lvStr);
	if((maxlen-=len) > 0 && funcN) len += snprintf(buf+len, maxlen, " %s:%u", funcN, funcL);
	if((maxlen-=len) > 0) len += snprintf(buf+len, maxlen, ": ");
	printf("%s", buf);
	len += vprintf(fmt, argList);
	va_end(argList);
	
	return len;
}

int build_arp_sock(const char *ifname, ARP_Sock *arp_sock)
{
	int ret = 1, sock_fd, optval;
	struct ifreq ifr;
	W_PRINT(E_DEBUG,"enter, ifname = %s\n", ifname);
	
	arp_sock->sock = -1;
	
	if (( sock_fd= sock_fd = socket(AF_PACKET, SOCK_DGRAM, 0)) == -1) {
		W_PRINT_ERRNO("socket");
		return 0;
	}
	memset(&ifr, 0, sizeof(ifr));
	strcpy(ifr.ifr_name, ifname);
	strcpy(arp_sock->ifname, ifname);
	
	ifr.ifr_addr.sa_family = AF_INET;
	if(ioctl(sock_fd, SIOCGIFADDR, &ifr) != 0)
	{
		W_PRINT_ERRNO("ioctl");
		close(sock_fd);
		return 0;
	}
	arp_sock->sip = ((struct sockaddr_in*) &ifr.ifr_addr)->sin_addr.s_addr;
	
	if(ioctl(sock_fd, SIOCGIFHWADDR, &ifr) != 0)
	{
		W_PRINT_ERRNO("ioctl");
		close(sock_fd);
		return 0;
	}
	memcpy(arp_sock->smac, ifr.ifr_hwaddr.sa_data, 6);
	close(sock_fd);
	
	if (( sock_fd= socket (PF_PACKET, SOCK_PACKET, htons(ETH_P_ARP))) == -1) {
		W_PRINT_ERRNO("socket");
		return 0;
	}
	
	optval = 1;
	if (setsockopt(sock_fd, SOL_SOCKET, SO_BROADCAST, &optval, sizeof(optval)) == -1) {
		W_PRINT_ERRNO("SOL_SOCKET");
		close(sock_fd);
		return 0;
	}
	
	if (setsockopt(sock_fd, SOL_SOCKET, SO_BINDTODEVICE, &ifr.ifr_name, sizeof(ifr.ifr_name)) == -1) {
		W_PRINT_ERRNO("SO_BINDTODEVICE");
		close(sock_fd);
		return 0;
	}
	
	arp_sock->sock = sock_fd;
	
	return 1;
}

int flush_arp_sock(ARP_Sock *arp_sock)
{
	if(arp_sock->sock >= 0)
		close(arp_sock->sock);
	memset(arp_sock, 0, sizeof(ARP_Sock));
	arp_sock->sock = -1;
	return 1;
}

int arpping(ARP_Sock *arp_sock, neighbors *n)
{
	int	rv = 1, len;			/* return value */
	struct sockaddr addr;		/* for interface name */
	struct arpMsg	*arp;
	struct ethhdr *ethhdr;
	char packet_buf[256], *p;
	unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
	
	if(arp_sock->sock < 0){
		W_PRINT(E_ERROR,"Error socket\n");
		return 0;
	}
	
	inet_ntop(n->family, n->ip_data, ip, sizeof(ip)-1);
	W_PRINT(E_INFO,"arping to %s\n", ip);
	
	/* send arp request */
	memset(packet_buf, 0, sizeof(packet_buf));
	len = 0;
	ethhdr = (struct ethhdr *)packet_buf;
	memcpy(ethhdr->h_dest, MAC_BCAST_ADDR, 6);	/* MAC DA */
	memcpy(ethhdr->h_source, arp_sock->smac, 6);		/* MAC SA */
	ethhdr->h_proto = htons(ETH_P_ARP);		/* protocol type (Ethernet) */
	len += sizeof(struct ethhdr);
	
	arp = (struct arpMsg *)(packet_buf + len);
	arp->htype = htons(ARPHRD_ETHER);		/* hardware type */
	arp->ptype = htons(ETH_P_IP);			/* protocol type (ARP message) */
	arp->hlen = 6;					/* hardware address length */
	arp->plen = 4;					/* protocol address length */
	arp->operation = htons(ARPOP_REQUEST);		/* ARP op code */
	memcpy(arp->sInaddr, &arp_sock->sip, sizeof(arp_sock->sip));		/* source IP address */
	memcpy(arp->sHaddr, arp_sock->smac, 6);			/* source hardware address */
	memcpy(arp->tInaddr, n->ip_data, 4);	/* target IP address */
	len += sizeof(struct arpMsg);
	
	memset(&addr, 0, sizeof(addr));
	strcpy(addr.sa_data, arp_sock->ifname);
	if (sendto(arp_sock->sock, packet_buf, len, 0, &addr, sizeof(addr)) < 0){
		//printf("sendto() error: %s", strerror(errno)) ;
		W_PRINT_ERRNO("sendto");
		return 0;
	}
#if 0
	fd_set		fdset;
	struct timeval	tm;
	unsigned short h_proto;
	/* wait arp reply, and check it */
	tm.tv_sec = 0;
	tm.tv_usec = 300000;
retry:
	FD_ZERO(&fdset);
	FD_SET(s, &fdset);
	
	if (select(s + 1, &fdset, (fd_set *) NULL, (fd_set *) NULL, &tm) < 0) {
		if (errno == EINTR) goto retry;
	} else if (FD_ISSET(s, &fdset)) {
		memset(&packet_buf, 0, sizeof(packet_buf));
		if ((len = recv(s, &packet_buf, sizeof(packet_buf), 0)) < 0 ) rv = 0;
		else {
			p = packet_buf;
			ethhdr = (struct ethhdr *)p;
			p+=sizeof(struct ethhdr);
			h_proto = ethhdr->h_proto;
			arp = NULL;
			while(h_proto != htons(ETH_P_ARP))
			{
				if(h_proto == htons(ETH_P_8021Q)){
					h_proto = *((unsigned short*)(p+2));
					p += 4;
				}
				else break;
			}
			if(h_proto == htons(ETH_P_ARP)) 
			{
				arp = (struct arpMsg *)p;
				W_PRINT(E_INFO,"receive arping, %x(%x), %08x, %08x\n", arp->operation, htons(ARPOP_REPLY), *((u_int *) arp->sInaddr), *((u_int *) arp->tInaddr));
				if (arp->operation == htons(ARPOP_REPLY) && 
					*((u_int *) arp->tInaddr) == sip && 
					*((u_int *) arp->sInaddr) == yiaddr &&
					(mac_check && !memcmp(mac_check, arp->sHaddr, 6))) 
				{
					W_PRINT(E_INFO,"receive arping %08x\n", yiaddr);
					rv = 1;
				}
				else rv = 0;
			}
			else rv = 0;
		}
	}
#endif
	 
	return rv;
}

int arpping_chk_intf(ARP_Sock *arp_sock, intfList *intf)
{
	struct sysinfo info;
	int	ret = 0, len;			/* return value */
	struct sockaddr addr;		/* for interface name */
	struct arpMsg	*arp;
	struct ethhdr *ethhdr;
	char packet_buf[256], *p;
	unsigned char ip[INET6_ADDRSTRLEN+1] = {0};
	neighbors *n = NULL;
	fd_set		fdset;
	struct timeval	tm;
	unsigned short h_proto;
	
	W_PRINT(E_DEBUG,"enter, %s\n", intf->ifname);
	/* wait arp reply, and check it */
	tm.tv_sec = 0;
	tm.tv_usec = 500000;
retry:
	FD_ZERO(&fdset);
	FD_SET(arp_sock->sock, &fdset);
	
	ret = select(arp_sock->sock + 1, &fdset, (fd_set *) NULL, (fd_set *) NULL, &tm);
	if (ret < 0) {
		if (errno == EINTR) goto retry;
	else if(ret == 0)
		return 0;
	} else if (FD_ISSET(arp_sock->sock, &fdset)) {
		memset(&packet_buf, 0, sizeof(packet_buf));
		if ((len = recv(arp_sock->sock, &packet_buf, sizeof(packet_buf), 0)) > 0)
		{
			p = packet_buf;
			ethhdr = (struct ethhdr *)p;
			p+=sizeof(struct ethhdr);
			h_proto = ethhdr->h_proto;
			arp = NULL;
			while(h_proto != htons(ETH_P_ARP))
			{
				if(h_proto == htons(ETH_P_8021Q)){
					h_proto = *((unsigned short*)(p+2));
					p += 4;
				}
				else break;
			}
			if(h_proto == htons(ETH_P_ARP)) 
			{
				arp = (struct arpMsg *)p;
				W_PRINT(E_INFO,"receive arping, %x(%x), %08x, %08x\n", arp->operation, htons(ARPOP_REPLY), *((u_int *) arp->sInaddr), *((u_int *) arp->tInaddr));
				if(arp->operation == htons(ARPOP_REPLY))
				{
					sysinfo(&info);
					n = intf->__neighbor_list_head;
					while(n)
					{
						if (*((u_int *) arp->tInaddr) == arp_sock->sip && 
							*((u_int *) arp->sInaddr) == *((u_int *)n->ip_data) &&
							(n->mac_data && !memcmp(n->mac_data, arp->sHaddr, 6))) 
						{
							n->fail_count = 0;
							n->time = info.uptime;
							break;
						}
						n = n->next;
					}
				}
			}
			goto retry;
		}
	}
	return 0;
}

int check_intf_status(const char *ifname)
{
	int ret = 1, sock_fd;
	struct ifreq ifr;
	
	W_PRINT(E_DEBUG,"enter, ifname = %s\n", ifname);
	memset(&ifr, 0, sizeof(ifr));
	strcpy(ifr.ifr_name, ifname);
	sock_fd = socket(AF_PACKET, SOCK_DGRAM, 0);
	
	if (ioctl(sock_fd, SIOCGIFFLAGS, (char *) &ifr) != 0)
	{
		W_PRINT_ERRNO("ioctl");
		ret = 0;
	}
	else if (!(ifr.ifr_flags & (IFF_UP | IFF_RUNNING)) 
		|| ifr.ifr_flags & (IFF_NOARP | IFF_LOOPBACK)) 
	{
		W_PRINT(E_ERROR,"Error interface flags 0x%x\n", ifr.ifr_flags);
		ret = 0;
	}
	close(sock_fd);
	
	return ret ;
}

int handle_neighbors2(intfList *intf)
{
	struct sysinfo info;
	neighbors *tmp = NULL, *n = NULL, *tmp2 = NULL;
	ARP_Sock arp_sock;
	int ret = 0;
	char real_ifname[IFNAMSIZ+1] = {0};
	char brname[IFNAMSIZ+1] = {0};
	char cmd[256] = {0};
	char mac[16] = {0};
	struct stat st;
	
	W_PRINT(E_DEBUG,"enter, %s\n", intf->ifname);
	
	if(check_intf_status(intf->ifname) == 0)
	{
		flush_intf_neighbors(intf);
		return 0;
	}
	
	memset(&arp_sock, 0, sizeof(ARP_Sock));
	build_arp_sock(intf->ifname, &arp_sock);
	sysinfo(&info);
	
	n = intf->__neighbor_list_head;
	while(n && flush_neighbors_check==0)
	{
		if(n->fail_check)
		{
			if(n->family == AF_INET){
			n->fail_count = NEIGHBOR_FAIL_COUNT;
			arpping(&arp_sock, n);
			}
			n->fail_check = 0;
		}
		else if(!n->is_remote_host && ((!n->is_static && (n->fail_count >= NEIGHBOR_FAIL_COUNT ||  (NEIGHBOR_TIMEOUT > 0 && (info.uptime - n->time) >= NEIGHBOR_TIMEOUT))) ||
				(n->is_static && NEIGHBOR_TIMEOUT > 0 && (info.uptime - n->time) >= NEIGHBOR_TIMEOUT)) )
		{
			tmp = n->next;
			del_neighbor_entry2(n, intf);
			n = tmp;
			continue;
		}
		else if(n->is_remote_host){
			tmp2 = find_neighbor_entry2(n->mac_data, 6, brname);
			if(tmp2){
				if(!strncmp(n->real_ifname, "wlan", 4)){
					snprintf(mac, sizeof(mac), "%02x%02x%02x%02x%02x%02x", n->mac_data[0], n->mac_data[1], n->mac_data[2], n->mac_data[3], n->mac_data[4], n->mac_data[5]);
					snprintf(cmd, sizeof(cmd), "/proc/%s/sta_info", n->real_ifname);
					W_PRINT(E_DEBUG,"cmd %s\n", cmd);
					if(!access(cmd, F_OK)){
						snprintf(cmd, sizeof(cmd), "cat /proc/%s/sta_info | grep %s > /tmp/arp_monitor_wifi", n->real_ifname, mac);

						system("rm -rf /tmp/arp_monitor_wifi");
						system(cmd);

						//if size > 0
						stat("/tmp/arp_monitor_wifi", &st);
						W_PRINT(E_DEBUG,"/tmp/arp_monitor_wifi size %jd\n", (intmax_t)st.st_size);
						if(st.st_size <=0){
							tmp = n->next;
							del_neighbor_entry2(n, intf);
							n = tmp;
							continue;
						}
					}
					
				}
				else{
					ret = get_ifname_by_macaddr(brname, n->mac_data, real_ifname);
					if(ret != 1){
						//brx has no this mac
						tmp = n->next;
						del_neighbor_entry2(n, intf);
						n = tmp;
						continue;
					}
				}
			}
		}
		else if(n->family == AF_INET)
		{
			n->fail_count++;
			arpping(&arp_sock, n);
		}
		
		n = n->next;
	}
	
	if(intf && intf->neighbors_count <= 0)
		del_intf_entry(intf);
	else{
		arpping_chk_intf(&arp_sock, intf);
	}
	
	flush_arp_sock(&arp_sock);
	
	return 1;
}

int handle_neighbors()
{
	W_PRINT(E_DEBUG,"enter\n");
	
	intfList *intf = __intf_list_head, *tmp_intf;
	while(intf && flush_neighbors_check==0)
	{
		tmp_intf = intf->next;
		handle_neighbors2(intf);
		intf = tmp_intf;
	}

	return 0;
}


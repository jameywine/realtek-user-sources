
EXEC = systemd
ifeq ($(CONFIG_LIB_LIBNETFILTER_LOG), y)
EXEC_NFLOG = system_nflogd
LDFLAGS += -lnfnetlink -lnetfilter_log
NFLOG_OBJS = $(EXEC_NFLOG).o
endif
ifeq ($(CONFIG_LIB_LIBRTK_TIMERLIST), y)
LDFLAGS += -lrtk_timerlist
endif
OBJS = main.o platform_rg.o usock_cmd.o

RC_LEVEL_SYSTEMD=/etc/init.d/rc18

ifeq ($(CONFIG_USER_RTK_VOIP),y)
VOIP_APP = $(ROOTDIR)/user/rtk_voip
CFLAGS += -DVOIP_SUPPORT -I$(VOIP_APP)/includes
endif

all: $(EXEC) arp_monitor $(EXEC_NFLOG)

#ifeq ($(CONFIG_USER_CTCAPD),y)
ifeq ($(CONFIG_USER_ADAPTER_API_ISP),y)
ISP_API_DIR = $(ROOTDIR)/user/adapter-api/rtk_isp_api
CFLAGS += -I$(ISP_API_DIR) -I$(ROOTDIR)/user/boa/src/LINUX
CFLAGS += -I$(ISP_API_DIR)
LDFLAGS += -L$(ISP_API_DIR)
LDLIBS += -l_rtk_isp_adapter $(LIBMIB)
endif
#endif

CFLAGS += -Werror

CFLAGS += -I$(APOLLODIR)/sdk/system/linux \
		-I$(APOLLODIR)/sdk/include \
		-I$(APOLLODIR)/sdk/system/include \
		-I$(ROOTDIR)/include
LDLIBS += -L$(ROOTDIR)/lib/librtk

ifeq ($(CONFIG_TR142_MODULE),y)
LDFLAGS += -lomci_api -ldl
CFLAGS += -I$(APOLLODIR)/sdk/system/linux \
		-I$(APOLLODIR)/sdk/src/app/omci_v1/API \
		-I$(APOLLODIR)/sdk/src/app/omci_v1/OMCI/inc \
		-I$(APOLLODIR)/sdk/src/app/omci_v1/OMCI/src \
		-I$(APOLLODIR)/sdk/src/app/omci_v1/GOS/inc 
LDLIBS += -L$(APOLLODIR)/sdk/src/app/omci_v1/LIB

ifeq ($(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE),y)
CFLAGS += -I$(APOLLODIR)/FleetConntrackDriver -I$(APOLLODIR)/FleetConntrackDriver/rt/include
endif
endif
ifdef CONFIG_LIB_LIBRTK_LED
CFLAGS += -I$(TMPFSDIR)/include/librtk_led
LDFLAGS += -L$(TMPFSDIR)/lib -lrtk_led
endif

CFLAGS += -include $(ROOTDIR)/include/linux/autoconf.h -include $(ROOTDIR)/config/autoconf.h

LDFLAGS += -lcrypt -lrt

## statck memory override debug
#CFLAGS += -g -O0 -fstack-protector-all 
#LDFLAGS += -lssp

$(EXEC): $(OBJS)
ifndef CONFIG_USER_BOA_SRC_BOA
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)
else  #CONFIG_USER_BOA_SRC_BOA
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS) $(LIBMIB) $(LIBVOIP)
endif #CONFIG_USER_BOA_SRC_BOA

ifdef CONFIG_YUEME
arp_monitor: arp_monitor.o
else
ifdef CONFIG_CU_BASEON_YUEME
arp_monitor: arp_monitor.o
else
ifndef CONFIG_USER_LANNETINFO
arp_monitor: arp_monitor.o
else
arp_monitor: 
	# not build
endif
endif
endif

ifeq ($(CONFIG_LIB_LIBNETFILTER_LOG), y)
$(EXEC_NFLOG): $(NFLOG_OBJS)
	$(CC) $(LDFLAGS) -o $@ $(EXEC_NFLOG).o $(LDLIBS) $(LIBMIB) $(LIBVOIP)
endif

.PHONY: rcX
rcX:
#	$(ROMFSINST) -a "::respawn:/bin/systemd" /etc/inittab
ifdef CONFIG_CMCC
	$(ROMFSINST) -a "nice -n -20 /bin/systemd&" $(RC_LEVEL_SYSTEMD)
else
	$(ROMFSINST) -a "/bin/systemd&" $(RC_LEVEL_SYSTEMD)
endif
ifeq ($(CONFIG_LIB_LIBNETFILTER_LOG), y)
	$(ROMFSINST) -a "/bin/$(EXEC_NFLOG)&" $(RC_LEVEL_SYSTEMD)
endif
#	if [ -f arp_monitor ]; then\
#		$(ROMFSINST) -a "::respawn:/bin/arp_monitor" /etc/inittab; \
#	fi 

	# GTB ARK
ifdef CONFIG_ARK_QOS
	$(ROMFSINST) -a "[ -f /etc/gtb/ark_start.sh ] && /bin/sh /etc/gtb/ark_start.sh" /etc/init.d/rc63
endif

romfs:
	$(ROMFSINST) /bin/$(EXEC)
	if [ -f arp_monitor ]; then \
		$(ROMFSINST) /bin/arp_monitor; \
	fi
ifeq ($(CONFIG_LIB_LIBNETFILTER_LOG), y)
	$(ROMFSINST) /bin/system_nflogd
endif

clean:
	-rm -f $(EXEC) $(EXEC_NFLOG) *.elf *.o arp_monitor


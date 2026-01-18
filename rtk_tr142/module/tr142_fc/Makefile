include $(APOLLODIR)/Compiler_Flag

srctree = $(KDIR)

EXTRA_CFLAGS += -Wall -Werror
EXTRA_CFLAGS += $(PON_CFLAGS)
ifeq ($(CONFIG_APOLLO_ROMEDRIVER),y)
EXTRA_CFLAGS += -I$(APOLLODIR)/romeDriver
else
EXTRA_CFLAGS += -I$(APOLLODIR)/FleetConntrackDriver
endif

ifeq ($(CONFIG_LUNA_G3_SERIES),y)
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-ne/ni-drv
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-ne/aal/include
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-ne/cortina-api/include
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-plat/inc
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-plat/osal/include
EXTRA_CFLAGS += -I$(APOLLODIR)/ca-plat/osal/osal/linux_kernel
ifeq ($(CONFIG_CA8277B_SERIES)_$(CONFIG_RTL8277C_SERIES),y_y)
LINUXINCLUDE += -include $(ROOTDIR)/ca_packages/ca-network-engine/1.0-r0/ca-network-engine-1.0-venus/include/generated/ca_ne_autoconf.h
else
LINUXINCLUDE += -include $(APOLLODIR)/ca-ne/include/generated/ca_ne_autoconf.h
endif

EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/system/linux
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/src/app/omci_v1/OMCI/src
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/src/app/omci_v1
endif

EXTRA_CFLAGS += -I$(srctree)/drivers/net
EXTRA_CFLAGS += -DCONFIG_SDK_KERNEL_LINUX
ifeq ($(CONFIG_DEFAULTS_KERNEL_3_18),y)
    EXTRA_CFLAGS += -I$(srctree)/drivers/net/ethernet/realtek
else
ifeq ($(CONFIG_DEFAULTS_KERNEL_4_4),y)
    EXTRA_CFLAGS += -I$(srctree)/drivers/net/ethernet/realtek
else
    EXTRA_CFLAGS += -I$(srctree)/drivers/net
endif
endif

EXTRA_CFLAGS += -I$(src)/include
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/include
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/system/include
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/src/app/diag_rtk/include
EXTRA_CFLAGS += -I$(APOLLODIR)/sdk/src/app/omci_v1/API
ifneq ($(CONFIG_OPENWRT_SDK),y)
LINUXINCLUDE += -include $(ROOTDIR)/config/autoconf.h -include $(ROOTDIR)/include/linux/autoconf.h
endif

MODULE_NAME = rtk_tr142
CFILES := rtk_tr142_main.c rtk_tr142_veip.c rtk_tr142_waninfo.c rtk_tr142_qos.c rtk_tr142_info_dump.c rtk_tr142_l2.c rtk_tr142_ds_bc_mc.c
obj-m := $(MODULE_NAME).o
$(MODULE_NAME)-objs := $(CFILES:.c=.o)


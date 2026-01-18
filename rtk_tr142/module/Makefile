PWD := $(shell pwd)
MODULE_NAME = rtk_tr142

ifneq ($(CONFIG_OPENWRT_SDK),y)
-include $(LINUX_CONFIG)

TR142_PATH = $(APOLLODIR)/tr142

ifeq ($(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE),y)
TR142_PATH = $(PWD)/tr142_fc
else
TR142_PATH = $(APOLLODIR)/tr142
endif

else
TR142_PATH = $(PWD)/tr142_fc
LDFLAGS=
endif


all:
	$(MAKE) -C $(KDIR) M=$(TR142_PATH) CROSS_COMPILE="$(CROSS_COMPILE)" modules V=1

install:
	mkdir -p $(DESTDIR)/lib/modules
	cp -af $(TR142_PATH)/$(MODULE_NAME).ko $(DESTDIR)/lib/modules
	mkdir -p $(DESTDIR)/etc
	cp -af $(TR142_PATH)/$(MODULE_NAME).sh $(DESTDIR)/etc

clean:
	$(MAKE) -C $(KDIR) M=$(TR142_PATH) clean

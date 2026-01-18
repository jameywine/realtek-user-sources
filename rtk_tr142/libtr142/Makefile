LIB = libtr142

CFLAGS += -Wall -Werror -Wno-error=unused-variable
NEED_UNUSED_BUT_SET = $(shell $(CC) -dumpversion | gawk '{print $$1>=4.6?"1":"0"}')
ifeq ("$(NEED_UNUSED_BUT_SET)", "1")
    CFLAGS += -Wno-unused-but-set-variable
endif

NEED_FORTMAT_OVERFLOW = $(shell $(CC) -dumpversion | gawk '{print $$1>=8.0?"1":"0"}')
ifeq ("$(NEED_FORTMAT_OVERFLOW)", "1")
    CFLAGS += -Wno-format-overflow
endif

CFLAGS += -I$(APOLLODIR)/sdk/include
CFLAGS += -I$(APOLLODIR)/sdk/system/include
CFLAGS += -I$(APOLLODIR)/sdk/src/app/omci_v1/API

ifeq ($(CONFIG_RTK_IGMP_MLD_SNOOPING_MODULE), m)
CFLAGS += -I$(APOLLODIR)/igmpHookModule/rt_igmpHook/include
endif

ifeq ($(CONFIG_USER_BOA_SRC_BOA), y)
CFLAGS += -include $(ROOTDIR)/config/autoconf.h
LDFLAGS += -L$(APOLLODIR)/object/src/app/lib \
		-L$(ROOTDIR)/lib/librtk \
		$(LIBMIB) 
endif

ifeq ($(CONFIG_USER_RTK_VOIP),y)
CFLAGS += -I$(ROOTDIR)/user/rtk_voip/includes
LDFLAGS += -L$(ROOTDIR)/rtk_voip/voip_manager_1.6/ -lvoip_manager
endif

libtr142.o: libtr142.c
	$(CC) -Os -c -o $@ $(CFLAGS) -fPIC $?

all: libtr142.o
	$(CC) -shared -o $(LIB).so $(LDFLAGS) $?

clean:
	rm -rf $(LIB).so
	rm -rf *.o

install:
	mkdir -p $(DESTDIR)/lib/features
	cp -af $(LIB).so $(DESTDIR)/lib/features

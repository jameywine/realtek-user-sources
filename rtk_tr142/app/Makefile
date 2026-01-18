EXEC = tr142_app
OBJS = tr142_app.o

CFLAGS += -Wall -Werror -Wno-error=unused-variable
NEED_UNUSED_BUT_SET = $(shell $(CC) -dumpversion | gawk '{print $$1>=4.6?"1":"0"}')
ifeq ("$(NEED_UNUSED_BUT_SET)", "1")
    CFLAGS += -Wno-unused-but-set-variable
endif

CFLAGS += -I$(APOLLODIR)/sdk/include
CFLAGS += -I$(APOLLODIR)/sdk/system/include
CFLAGS += -I$(APOLLODIR)/sdk/src/app/omci_v1/API

LDFLAGS += -ldl

ifeq ($(CONFIG_OPENWRT_SDK), y)
EXEC += tr142_qosctl
OBJS1 = tr142_qosctl.o
endif

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

all: $(EXEC)

tr142_app: $(OBJS)
	$(CC) -o $@ $(OBJS) $(LDFLAGS)
	
tr142_qosctl: $(OBJS1)
	$(CC) -o $@ $(OBJS1) $(LDFLAGS)

install:
	mkdir -p $(DESTDIR)/bin
	cp -af $(EXEC) $(DESTDIR)/bin

clean:
	-rm -f $(EXEC) *.o

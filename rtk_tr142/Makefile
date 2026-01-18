# Path for kernel module

#.EXPORT_ALL_VARIABLES:

TR142_PATH = module

# Path for user space app
TR142APP_PATH = app

# Path for user space library
LIBTR142_PATH = libtr142

ifeq ("$(ROMFSDIR)", "")
ROMFSDIR=`pwd`/.install
endif

all: 
	$(MAKE) -C $(TR142_PATH) all
	$(MAKE) -C $(LIBTR142_PATH) all
ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	$(MAKE) -C $(TR142APP_PATH) all
endif

clean:
	$(MAKE) -C $(TR142_PATH) clean
	$(MAKE) -C $(LIBTR142_PATH) clean
	$(MAKE) -C $(TR142APP_PATH) clean

romfs:
	$(MAKE) -C $(TR142_PATH) install DESTDIR=$(ROMFSDIR)
	$(MAKE) -C $(LIBTR142_PATH) install DESTDIR=$(ROMFSDIR) 
ifdef CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE
	$(MAKE) -C $(TR142APP_PATH) install DESTDIR=$(ROMFSDIR) 
endif

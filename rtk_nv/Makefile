include ../../.config
include $(LINUX_CONFIG)
GIT_COMMIT  := $(shell git rev-parse --verify HEAD)
GIT_DATE    := $(firstword $(shell git --no-pager show --date=iso-strict --format="%ad" --name-only))

EXEC = nv
#OBJS = main.o libnv.o rtk_crc32.o
OBJS = main.o libnv.o
########################################
## uboot-2015 and uboot-2018 is the same crc32
##############################################
ifeq ($(CONFIG_ARCH_CORTINA_VENUS),y)
USE_U2015_CRC32=y
endif
ifeq ($(CONFIG_ARCH_REALTEK_TAURUS),y)
USE_U2015_CRC32=y
endif

ifeq ($(CONFIG_ARM64),y)
USE_U2015_CRC32=y
endif

ifeq ($(USE_U2015_CRC32),y)
OBJS += uboot_2015_crc32.o
else
OBJS += rtk_crc32.o
CFLAGS += -I../include -fPIC -DHAVE_REDUND_ENV -DOTTO_ENV_SIZE
endif
# G3_ENV_SIZE need to match u-boot setting

$(info CONFIG_PRODUCT=$(CONFIG_PRODUCT))
ifeq ($(USE_U2015_CRC32),y)
ifeq (,$(wildcard ../../include/linux/autoconf.h))
$(error "linux/autoconf.h doesn't exist!")
endif
ifeq ($(CONFIG_ARCH_CORTINA_VENUS),y)
CFLAGS = -g -include $(ROOTDIR)/include/linux/autoconf.h  -fPIC -D__LITTLE_ENDIAN -DG3_ENV_SIZE=0x40000 -DHAVE_REDUND_ENV
else ifeq ($(CONFIG_ARCH_REALTEK_TAURUS),y)
CFLAGS = -g -include $(ROOTDIR)/include/linux/autoconf.h  -fPIC -D__LITTLE_ENDIAN -DG3_ENV_SIZE=0x40000 -DHAVE_REDUND_ENV
else
CFLAGS = -g -include $(ROOTDIR)/include/linux/autoconf.h  -fPIC -D__LITTLE_ENDIAN -DG3_ENV_SIZE=0x20000 -DHAVE_REDUND_ENV
endif
LDFLAGS =
$(info $(CFLAGS))
else
ifeq ($(CONFIG_PRODUCT),luna_ap_arm)  ##98f 
include $(BOOTLOADER_PATH)/u-boot-2016.07/include/config/auto.conf
ifdef CONFIG_LUNA_MULTI_UBOOT_ENV
UBOOT-ENV-OPT= -DHAVE_REDUND_ENV
endif
$(info UBOOT-ENV-OPT = $(UBOOT-ENV-OPT))
ifeq ($(CONFIG_MTD_SPI_NAND), y)
CFLAGS += -I../include -fPIC -D__LITTLE_ENDIAN -DG3_ENV_SIZE=0x40000 $(UBOOT-ENV-OPT)
else # 98F nor flash
CFLAGS += -I../include -fPIC -D__LITTLE_ENDIAN -DG3_ENV_SIZE=0x10000 $(UBOOT-ENV-OPT)
endif
endif
endif

CFLAGS += -DGIT_COMMIT=\"$(GIT_COMMIT)\" -DGIT_DATE=\"$(GIT_DATE)\"
$(info $(CFLAGS))

all: clean $(EXEC)


%.o: %.c clean
	$(CC) $(CFLAGS) -c -o $@ $<

$(EXEC): clean $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $(EXEC)

romfs:
	$(ROMFSINST) /bin/$(EXEC)

clean:
	-rm -f $(EXEC) *.elf *.o

rcX:


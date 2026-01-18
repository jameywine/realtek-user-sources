EXEC = monitord
OBJS = monitord.o

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(CFLAGS) $(LDLIBS) $(LIBMIB) $(LIBVOIP)

romfs:
	$(ROMFSINST) /bin/$(EXEC)
ifdef CONFIG_CMCC
	$(ROMFSINST) -a "::respawn:"/bin/$(EXEC) /etc/inittab
endif
ifdef CONFIG_CU_BASEON_CMCC
	$(ROMFSINST) -a "::respawn:"/bin/$(EXEC) /etc/inittab
endif

clean:
	-rm -f $(EXEC) *.o

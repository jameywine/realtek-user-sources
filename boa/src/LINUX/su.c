#include <stdio.h>
#include <sys/signal.h>

#include <rtk/options.h>
#include <rtk/mib.h>
#include <rtk/sysconfig.h>
#include <rtk/utility.h>

#include <unistd.h>
#include <stdlib.h>
#include <string.h>

static void sigexit(int dummy)
{
	exit(0);
}

int main(int argc, char *argv[])
{
	int flag, login=0;
	char *gotpwd;

	char suusr[MAX_NAME_LEN]={0};
	char supass[MAX_NAME_LEN]={0};
	char telnetpass[MAX_NAME_LEN]={0};

	signal(SIGINT, SIG_IGN);
	signal(SIGCHLD, SIG_IGN);
	signal(SIGTERM, sigexit);
	signal(SIGHUP, sigexit);

	while ((flag = getopt(argc, argv, "l:")) != EOF) {
		switch (flag) {
			case 'l':
				login = 1;
				break;
			default:
				break;
		}
	}
	/* Be care that mib_get will call open_queue, you should have previlige to use it. Otherwise you won't login from su. */
#ifdef CONFIG_YUEME
	mib_get_s(MIB_HW_E8BDUSER_NAME, (void*)suusr, sizeof(suusr));
	if(suusr[0] == '\0')
	{
		mib_get_s(MIB_E8BDUSER_NAME, (void*)suusr, sizeof(suusr));
		mib_get_s(MIB_E8BDUSER_PASSWORD, (void*)supass, sizeof(supass));
	}
	else
		mib_get_s(MIB_HW_E8BDUSER_PASSWORD, (void*)supass, sizeof(supass));
	//Customer su only need to check password
	mib_get_s(MIB_HW_TELNET_PASSWD, (void*)telnetpass, sizeof(telnetpass));
#else
	mib_get_s(MIB_SUSER_NAME, (void*)suusr, sizeof(suusr));
	mib_get_s(MIB_SUSER_PASSWORD, (void*)supass, sizeof(supass));
#endif
	
	while (1) {
		printf("\e[1;1H\e[2JPassword: ");
		gotpwd = getpass("Password: ");

		if(!strcmp(gotpwd, supass) || !(strcmp(gotpwd, telnetpass)))
		{
			printf("\e[1;1H\e[2J");
#ifdef CONFIG_YUEME
			setenv("PS1","#",1);
#endif
			//Give root privilege
			if (setgid(0) < 0)
				perror("setgid(0)");

			if (setuid(0) < 0)
				perror("setuid(0)");

			va_cmd("/bin/sh", 0, 1);
			return 0;
		}else{
			printf("\e[1;1H\e[2J");
			printf("Error!\n\n");
			return 0;
		}
	}	

	return 0;
}

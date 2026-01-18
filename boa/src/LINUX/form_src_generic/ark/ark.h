#ifndef _GTARKTEST_H_
#define _GTARKTEST_H_

#include "../../../globals.h"

int isArkOn(int eid, request *wp, int argc, char **argv);
int arkStatusGet(int eid, request *wp, int argc, char **argv);
int arkVersionGet(int eid, request *wp, int argc, char **argv);
int arkStatsGet(int eid, request *wp, int argc, char **argv);
int arkSetMode(int eid, request *wp, int argc, char **argv);

#endif

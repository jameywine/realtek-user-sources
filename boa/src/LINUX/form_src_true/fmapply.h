#ifndef _FM_APPLY_H
#define _FM_APPLY_H

int fm_check_enable_apply(void);
int fm_restartWAN(int configAll, void *pNewEntry, void *pOldEntry);
int fm_configWLAN(int action_type, int ssid_index);
int fm_restartWAN_check(void *pEntry);
int init_fm_apply_thread(void);

#endif
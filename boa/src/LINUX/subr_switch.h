#ifndef SUBR_SWITCH_H
#define SUBR_SWITCH_H

typedef struct rtk_extsw_port_phy_ability_s
{
    unsigned int    AutoNegotiation;
    unsigned int    Half_10;
    unsigned int    Full_10;
    unsigned int    Half_100;
    unsigned int    Full_100;
	unsigned int    Half_1000;
    unsigned int    Full_1000;
	unsigned int    Full_10000;
    unsigned int    FC;
    unsigned int    AsyFC;
} rtk_extsw_port_phy_ability_t;

int rtk_switch_port_phyAutoNegoAbility_get(unsigned int port, rtk_extsw_port_phy_ability_t* ability);
int rtk_switch_port_phyAutoNegoAbility_set(unsigned int port, rtk_extsw_port_phy_ability_t* ability);

int rtk_switch_l2_limitLearningCnt_set(unsigned int port, int cnt);

#endif

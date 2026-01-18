/*
 * Copyright (C) 2018 Realtek Semiconductor Corp.
 * All Rights Reserved.
 *
 * This program is the proprietary software of Realtek Semiconductor
 * Corporation and/or its licensors, and only be used, duplicated,
 * modified or distributed under the authorized license from Realtek.
 *
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER
 * THIS LICENSE OR COPYRIGHT LAW IS PROHIBITED.
 *
 */
#ifndef _UXFASTIC_H
#define _UXFASTIC_H

#include <rtkbosa_utils.h>

int is_uxfastic_ux3360();
int ux3320_is_working();
int ux3360_is_working();

int ux3320_info();
void ux3320_init(const char *filename);
void ux3320_backup(const char *filename);

void ux3320_lut_generate_bias_current(void);
void ux3320_lut_generate_mod_dac(void);
void ux3320_ddmi_k_temperature(double temp);
void ux3320_ddmi_k_tx_power(double power);
void ux3320_ddmi_k_rx_power(double power);
void ux3320_checksum_caculate(void);

int ux3360_info();
void ux3360_init(const char *filename);
void ux3360_backup(const char *filename);

#endif	/* _UXFASTIC_H */


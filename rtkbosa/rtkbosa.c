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
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <getopt.h>

#include <realtek.h>
#include <semtech.h>
#include <uxfastic.h>

static void usage(char *cmd) {
	printf("Usage: %s [-c|--config] <filename>:		Config Laser Driver with <filename>\n", cmd);
	printf("       %s [-b|--backup] <filename>:		Backup Laser Driver config in <filename>\n", cmd);
	printf("       %s [-B|--lut_generate_bias_current]:	Generate bias current lut, A2 Table 4, 0x80~ 0xe8\n", cmd);
	printf("       %s [-M|--lut_generate_mod_dac]:		Generate mod dac lut, A2 Table 5, 0x80~ 0xe8\n", cmd);
	printf("       %s [-P|--ddmi_k_temp] <temperature (C)>:	Calibrate BOB temperature DDMI <temperature (C)>\n", cmd);
	printf("       %s [-T|--ddmi_k_tx_power] <power (dbm)>:	Calibrate BOB Tx-Power DDMI <power (dbm)>\n", cmd);
	printf("       %s [-R|--ddmi_k_rx_power] <power (dbm)>:	Calibrate BOB Rx-Power DDMI <power (dbm)>\n", cmd);
	printf("       %s [-V|--rx_vapd]:			Calibrate RX VAPD\n", cmd);
	printf("       %s [-S|--checksum_caculate]:		Caculate checksum\n", cmd);
	printf("       %s [-i|--info]:				Get bosa information\n", cmd);
	//exit(0);
}

int main(int argc, char *argv[])
{
	int rv = 0, opt, bosa, withEEPROM = 0;

	static const char *shortopts = "c:b:BMP:T:RVSi";
	struct option longopts[] = {
		{"config", required_argument, NULL, 'c'},
		{"backup", required_argument, NULL, 'b'},
		{"lut_generate_bias_current", no_argument, NULL, 'B'},
		{"lut_generate_mod_dac", no_argument, NULL, 'M'},
		{"ddmi_k_temp", required_argument, NULL, 'P'},
		{"ddmi_k_tx_power", required_argument, NULL, 'T'},
		{"ddmi_k_rx_power", optional_argument, NULL, 'R'},
		{"rx_vapd", no_argument, NULL, 'V'},
		{"checksum_caculate", no_argument, NULL, 'S'},
		{"info", no_argument, NULL, 'i'},
		{0, 0, 0, 0},
	};

	RTKBOSA_INFO("Version %d.%d (%s - %s)", RTKBOSA_MAJOR_VERSION, RTKBOSA_MINOR_VERSION, __DATE__, __TIME__);
	rtkbosa_i2c_init();

/******************************************************************************
 * Realtek RTL8290B
 ******************************************************************************/
	rv = is_realtek_rtl8290b();
	if (rv == 1) {
		RTKBOSA_INFO("RTL8290B is Found.");
		bosa = RTKBOSA_REALTEK_RTL8290B;
	}

/******************************************************************************
 * Uxfastic UX3360
 ******************************************************************************/
	else {
		rv = is_uxfastic_ux3360();
		if (rv < 0)	/* I2C access failed */
			return rv;
		else if (rv == 1) {
			RTKBOSA_INFO("UXFASTIC UX3360 is Found.");
			bosa = RTKBOSA_UXFASTIC_UX3360;

			rv = ux3360_is_working();
			if (rv < 0)	/* I2C access failed */
				return rv;
			else if (rv == 1) {
				RTKBOSA_MSG("EEPROM exists, bosa should be working.");
				withEEPROM = 1;
			}
		}

/******************************************************************************
 * Semtech GN2xL9x
 ******************************************************************************/
		else {
			rv = is_semtech_gn2xl9x();
			if (rv < 0)	/* I2C access failed */
				return rv;
			else if (rv > 1) {
				bosa = rv;
				if (bosa == RTKBOSA_SEMTECH_GN25L95)
					RTKBOSA_INFO("SEMTECH GN25L95 is Found");
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					RTKBOSA_INFO("SEMTECH GN28L95 is Found");
				else if (bosa == RTKBOSA_SEMTECH_GN28L96)
					RTKBOSA_INFO("SEMTECH GN28L96 is Found");
				else if (bosa == RTKBOSA_SEMTECH_GN28L97)
					RTKBOSA_INFO("SEMTECH GN28L97 is Found");
				else {
					RTKBOSA_ERROR("Unsupported Semtech bosa: %d", bosa);
					return 0;
				}

				/* Check EEPROM */
				rv = Semtech_check_EEPROM_present(bosa);
				if (rv < 0)	/* I2C access failed */
					return rv;
				else if (rv == 0)
					RTKBOSA_INFO("none EEPROM exists.");
				else if (rv == 1) {
					RTKBOSA_MSG("EEPROM exists, bosa should be working.");
					withEEPROM = 1;
				}
			}

/******************************************************************************
 * Uxfastic UX3320 (Default)
 ******************************************************************************/
			else {
				RTKBOSA_INFO("NOT RTL8290B/GN2xL9x/UX3360, do for UXFASTIC UX3320");
				bosa = RTKBOSA_UXFASTIC_UX3320;

				rv = ux3320_is_working();
				if (rv < 0)	/* I2C access failed */
					return rv;
				else if (rv == 0)
					RTKBOSA_INFO("none EEPROM exists.");
				else if (rv == 1) {
					RTKBOSA_MSG("EEPROM exists, bosa should be working.");
					withEEPROM = 1;
				}
			}
		}
	}

	if (argc < 2){
		RTKBOSA_ERROR("Command error!");
		usage(argv[0]);
		return rv;
	}

	if ((opt = getopt_long(argc, argv, shortopts, longopts, NULL)) != -1) {
		switch(opt) {
			case 'c':
				if (bosa == RTKBOSA_REALTEK_RTL8290B) {
					if (insert_rtl8290b() == 0)
						RTKBOSA_ERROR("Insert RTL8290B Fail !!!");
					return rv;
				}

				if (withEEPROM)		return rv;

				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_init(argv[2]);
				else if (bosa == RTKBOSA_UXFASTIC_UX3360)
					ux3360_init(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN25L95)
					gn25l95_init(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_init(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN28L96)
					gn28l96_init(argv[2]);
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);

				rtkbosa_vendor_info(bosa);
				break;
			case 'b':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_backup(argv[2]);
				else if (bosa == RTKBOSA_UXFASTIC_UX3360)
					ux3360_backup(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN25L95)
					gn25l95_backup(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_backup(argv[2]);
				else if (bosa == RTKBOSA_SEMTECH_GN28L96)
					gn28l96_backup(argv[2]);
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'B':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_lut_generate_bias_current();
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'M':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_lut_generate_mod_dac();
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'P':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_ddmi_k_temperature(atof(argv[2]));
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_ddmi_k_temperature(atof(argv[2]));
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'T':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_ddmi_k_tx_power(atof(argv[2]));
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_ddmi_k_tx_power(atof(argv[2]));
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'R':
				if (bosa == RTKBOSA_UXFASTIC_UX3320) {
					if (argv[2] == NULL)	RTKBOSA_ERROR("Please input rx power (dbm) !!!");
					else			ux3320_ddmi_k_rx_power(atof(argv[2]));
				}
#if defined(CONFIG_LUNA_G3_SERIES)
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_ddmi_k_rx_power();
#endif
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'V':
				if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_rx_vapd_calibration();
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'S':
				if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_checksum_caculate();
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;
			case 'i':
				if (bosa == RTKBOSA_REALTEK_RTL8290B)
					rtl8290b_info();
				else if (bosa == RTKBOSA_UXFASTIC_UX3320)
					ux3320_info();
				else if (bosa == RTKBOSA_UXFASTIC_UX3360)
					ux3360_info();
				else if (bosa == RTKBOSA_SEMTECH_GN25L95)
					gn25l95_info();
				else if (bosa == RTKBOSA_SEMTECH_GN28L95)
					gn28l95_info();
				else if (bosa == RTKBOSA_SEMTECH_GN28L96)
					gn28l96_info();
				else	RTKBOSA_ERROR("Unsupported bosa (%d) !!!", bosa);
				break;

			default:
				RTKBOSA_ERROR("Command error!");
				usage(argv[0]);
				return 1;
		}
	}

	printf("\n");
	RTKBOSA_INFO("done");
	return rv;
}


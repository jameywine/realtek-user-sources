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
/*
 * Include Files
 */
#include <stdio.h>
#include <common/rt_error.h>
#include <rtk/i2c.h>
#include <rtkbosa_utils.h>
#if defined(CONFIG_LUNA_G3_SERIES)
#include <gsl/gsl_multifit.h>
#endif

#define RTKBOSA_RT_ERR_PRINT(err_num) \
	do { \
            RTKBOSA_MSG("Error (0x%x): %s", err_num, rt_error_numToStr(err_num)); \
   	   } while (0)

#define LD_ADDR_MAX		(255)
#define I2C_WIDTH_8bit		(0)

#if (defined CONFIG_OE_MODULE_I2C_PORT_0)
	#define I2CPORT 0
#elif (defined CONFIG_OE_MODULE_I2C_PORT_1)
	#define I2CPORT 1
#else
	#error "I2C Port No. for Laser Driver is NOT defined !!!"
#endif

int32 rtkbosa_i2c_init() {
	int ret = RT_ERR_OK;

	if((ret = rtk_i2c_init(I2CPORT)) != RT_ERR_OK)
		RTKBOSA_RT_ERR_PRINT(ret);
	return ret;
}

int32 rtkbosa_byte_read(uint32 devID, uint32 addr, uint8 *data)
{
	int ret = RT_ERR_OK;
	uint32 value;

	if(addr > LD_ADDR_MAX)
		return -1;

	if(NULL == data)
		return -1;

#ifndef CONFIG_LUNA_G3_SERIES
	/* Configure I2C 8 bits data */
	if((ret = rtk_i2c_dataWidth_set(I2CPORT, I2C_WIDTH_8bit)) != RT_ERR_OK) {
		RTKBOSA_RT_ERR_PRINT(ret);
		return ret;
	}
#endif

	/* Configure I2C dev ID
	 * The access to different page is through different device ID
	 */
	//rtk_i2c_read(I2CPORT, (addr >= 256) ? 0x51 : 0x50, addr % 256, &value);
	if((ret = rtk_i2c_read(I2CPORT, devID, addr, &value)) != RT_ERR_OK) {
		RTKBOSA_RT_ERR_PRINT(ret);
		return ret;
	}
	*data = (uint8) value;

	return ret;
}

int32 rtkbosa_byte_write(uint32 devID, uint32 addr, uint8 data)
{
	int ret = RT_ERR_OK;
	uint32 value;

	if(addr > LD_ADDR_MAX)
		return -1;

#ifndef CONFIG_LUNA_G3_SERIES
	/* Configure I2C 8 bits data */
	if((ret = rtk_i2c_dataWidth_set(I2CPORT, I2C_WIDTH_8bit)) != RT_ERR_OK) {
		RTKBOSA_RT_ERR_PRINT(ret);
		return ret;
	}
#endif

	/* Configure I2C dev ID
	 * The access to different page is through different device ID
	 */
	value = (uint32) data;
	//rtk_i2c_write(I2CPORT, (addr >= 256) ? 0x51 : 0x50, addr % 256, value);
	if((ret = rtk_i2c_write(I2CPORT, devID, addr, value)) != RT_ERR_OK) {
		RTKBOSA_RT_ERR_PRINT(ret);
		return ret;
	}

	return ret;
}

#define A0_VENDER_NAME_PN_FIELDS_SIZE	(16)
uint32 rtkbosa_vendor_info(int bosa) {
	unsigned char vender_name[A0_VENDER_NAME_PN_FIELDS_SIZE + 1] = {0};
	unsigned char vender_pn[A0_VENDER_NAME_PN_FIELDS_SIZE + 1] = {0};
	unsigned int i = 0, isFF = 1;
	uint8 regData;

	unsigned char* str_realtek = "Realtek";
	unsigned char* str_rtl8290b = "RTL8290B";

	unsigned char* str_semtech = "Semtech";
	unsigned char* str_gn25l95 = "GN25L95";
	unsigned char* str_gn28l95 = "GN28L95";
	unsigned char* str_gn28l96 = "GN28L96";
	unsigned char* str_gn28l97 = "GN28L97";

	unsigned char* str_uxfastic = "Uxfastic";
	unsigned char* str_ux3320 = "UX3320";
	unsigned char* str_ux3360 = "UX3360";

	unsigned char* str_unknown = "Unknown";

	/* Check the Vendor name or PN is set or not */
	for(i = 0 ; i < A0_VENDER_NAME_PN_FIELDS_SIZE ; i++){
		rtkbosa_byte_read(TRANSCEIVER_A0, 0x14 + i, &regData);
		isFF &= (regData == 0xFF);
		rtkbosa_byte_read(TRANSCEIVER_A0, 0x28 + i, &regData);
		isFF &= (regData == 0xFF);
	}
	if (!isFF) {
		RTKBOSA_INFO("The Vendor name or PN is not empty, do NOT set it.");
		return 0;
	}

	/* Clear Data */
	for(i = 0 ; i < A0_VENDER_NAME_PN_FIELDS_SIZE ; i++){
		rtkbosa_byte_write(TRANSCEIVER_A0, 0x14 + i, 0);
		rtkbosa_byte_write(TRANSCEIVER_A0, 0x28 + i, 0);
	}

	switch(bosa) {
	case RTKBOSA_REALTEK_RTL8290B:
		strncpy(vender_name, str_uxfastic, strlen(str_realtek));
		strncpy(vender_pn, str_ux3320, strlen(str_rtl8290b));
		break;
	case RTKBOSA_SEMTECH_GN25L95:
		strncpy(vender_name, str_uxfastic, strlen(str_semtech));
		strncpy(vender_pn, str_ux3320, strlen(str_gn25l95));
		break;
	case RTKBOSA_SEMTECH_GN28L95:
		strncpy(vender_name, str_uxfastic, strlen(str_semtech));
		strncpy(vender_pn, str_ux3320, strlen(str_gn28l95));
		break;
	case RTKBOSA_SEMTECH_GN28L96:
		strncpy(vender_name, str_uxfastic, strlen(str_semtech));
		strncpy(vender_pn, str_ux3320, strlen(str_gn28l96));
		break;
	case RTKBOSA_SEMTECH_GN28L97:
		strncpy(vender_name, str_uxfastic, strlen(str_semtech));
		strncpy(vender_pn, str_ux3320, strlen(str_gn28l97));
		break;
	case RTKBOSA_UXFASTIC_UX3320:
		strncpy(vender_name, str_uxfastic, strlen(str_uxfastic));
		strncpy(vender_pn, str_ux3320, strlen(str_ux3320));
		break;
	case RTKBOSA_UXFASTIC_UX3360:
		strncpy(vender_name, str_uxfastic, strlen(str_uxfastic));
		strncpy(vender_pn, str_ux3320, strlen(str_ux3360));
		break;
	default:
		strncpy(vender_name, str_unknown, strlen(str_unknown));
		strncpy(vender_pn, str_unknown, strlen(str_unknown));
		break;
	}

	RTKBOSA_MSG("Set Vender Name: %s (len = %d)", vender_name, strlen(vender_name));
	RTKBOSA_MSG("Set Vender PN: %s (len = %d)", vender_pn, strlen(vender_pn));

	for(i = 0 ; i < (strlen(vender_name)) && (i <= A0_VENDER_NAME_PN_FIELDS_SIZE) ; i++) {
		if(rtkbosa_byte_write(TRANSCEIVER_A0, 0x14 + i, vender_name[i]) != RT_ERR_OK)
			RTKBOSA_ERROR("rtkbosa_byte_write FAIL !!!");
	}

	for(i = 0 ; i < (strlen(vender_pn)) && (i <= A0_VENDER_NAME_PN_FIELDS_SIZE) ; i++) {
		if(rtkbosa_byte_write(TRANSCEIVER_A0, 0x28 + i, vender_pn[i]) != RT_ERR_OK)
			RTKBOSA_ERROR("rtkbosa_byte_write FAIL !!!");
	}

	return 0;
}

uint32 rtkbosa_checksum(uint8 *addr, int32 len)
{
	/* Compute Internet Checksum for "count" bytes
	 *         beginning at location "addr".
	 */
	//register int32 sum = 0;
	uint32 sum = 0;
	uint8 *source = (uint8 *) addr;

	while (len > 0) {
		/*  This is the inner loop */
		sum += *source++;
		len -= 1;
	}

	/*  Fold 32-bit sum to 16 bits */
	//while (sum >> 16)
	//	sum = (sum & 0xffff) + (sum >> 16);

	//sum = ~sum;
	//sum &= 0xFF;

	return sum;
}

#if defined(CONFIG_LUNA_G3_SERIES)
uint32 polynomialfit(int obs, int degree, double *dx, double *dy, double *store) /* n, p */
{
	gsl_multifit_linear_workspace *ws;
	gsl_matrix *cov, *X;
	gsl_vector *y, *c;
	double chisq;

	int i, j;

	X = gsl_matrix_alloc(obs, degree);
	y = gsl_vector_alloc(obs);
	c = gsl_vector_alloc(degree);
	cov = gsl_matrix_alloc(degree, degree);

	for(i=0; i < obs; i++) {
		for(j=0; j < degree; j++) {
			gsl_matrix_set(X, i, j, pow(dx[i], j));
		}
		gsl_vector_set(y, i, dy[i]);
	}

	ws = gsl_multifit_linear_alloc(obs, degree);
	gsl_multifit_linear(X, y, c, cov, &chisq, ws);

	/* store result ... */
	for(i=0; i < degree; i++)
	{
		store[i] = gsl_vector_get(c, i);
	}

	gsl_multifit_linear_free(ws);
	gsl_matrix_free(X);
	gsl_matrix_free(cov);
	gsl_vector_free(y);
	gsl_vector_free(c);

	/* we do not "analyse" the result (cov matrix mainly) to know if the fit is "good" */
	return 0;
}
#endif


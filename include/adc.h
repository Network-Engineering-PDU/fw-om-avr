/**
 * @file adc.h
 *
 * @brief ADC header
 *
 * Module for use the ADC peripheral.
 *
 * @version v0.0.0
 *
 */

#ifndef __ADC_H
#define __ADC_H

#include "app_utils.h"

enum {
	ADC_MODE_SINGLE_ENDED = 0,
	ADC_MODE_DIFFERENTIAL = 1,
};

typedef struct adc_config_t {
	uint8_t mode;
	uint8_t pinp;
	uint8_t pinn;
} adc_config_t;

/**
 * @brief Initialize the ADC module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t adc_init();

/**
 * @brief Configure the ADC module
 *
 * @param[in] config Pointer to ADC configuration.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t adc_config(adc_config_t* config);

/**
 * @brief Trigger an ADC sample.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t adc_trigger();

#endif // __ADC_H

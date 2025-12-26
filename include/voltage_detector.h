/**
 * @file voltage_detector.h
 *
 * @brief Voltage detector header
 *
 * @version v0.0.0
 *
 */

#ifndef __VOLTAGE_DETECTOR_H
#define __VOLTAGE_DETECTOR_H

#include <stdbool.h>
#include "app_utils.h"

/**
 * @brief Initialize the voltage detector module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t voltage_detector_init();

/**
 * @brief Return if voltage is detected
 *
 * @retval True if a zero-cross was detected in the last LAST_OPTO_TH ms
 * @retval False
 * otherwise.
 */
bool voltage_detector_get();

/**
 * @brief Update last_opto value with current millis
 */
void voltage_detector_opto_int();

#endif // __VOLTAGE_DETECTOR_H
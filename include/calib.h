/**
 * @file caliv.h
 *
 * @brief Calibration header
 *
 * @version v0.0.0
 *
 */

#ifndef __CALIB_H
#define __CALIB_H

#include "app_utils.h"

/**
 * @brief Initialize the calibration module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t calib_init();

/**
 * @brief Return the calibration value 
 *
 */
float calib_get();

/**
 * @brief Set the calibration value 
 *
 * @param[in] calib_current Calibration current to be set (A / 10)
 *
 * @param[in] avg Measured average current in LSB
 */
void calib_set(uint8_t calib_current, uint16_t avg);

/**
 * @brief Set the calibration constant 
 *
 * @param[in] k Calibration constnt to be stored
 */
void calib_set_k(float k);

#endif // __CALIB_H

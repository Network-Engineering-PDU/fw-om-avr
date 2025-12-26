/**
 * @file current.h
 *
 * @brief Current header
 *
 * @version v0.0.0
 *
 */

#ifndef __CURRENT_H
#define __CURRENT_H

#include "app_utils.h"

typedef struct current_metrics_t {
	uint16_t sync_counter;
	uint16_t rms;
	uint16_t phase;
} current_metrics_t;

/**
 * @brief Initialize the current module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t current_init();

/**
 * @brief Execute a current proccess 
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t current_fire();

/**
 * @brief Return the maximum current value in A
 *
 * @retval Maximum current value in A.
 */
uint16_t current_get_max();

/**
 * @brief Return the minimum current value in A
 *
 * @retval Minimum current value in A.
 */
uint16_t current_get_min();

/**
 * @brief Return the pkpk current value in A
 *
 * @retval Pkpk current value in A.
 */
uint16_t current_get_pk_pk();

/**
 * @brief Return the average current value in A
 *
 * @retval Average current value in A.
 */
uint16_t current_get_avg();

/**
 * @brief Return the RMS current value in A x 100
 *
 * @retval RMS current value in A x 100.
 */
uint16_t current_get_rms();
/**
 * @brief Return the frequency value in Hertzs
 *
 * @retval Frequency value in Hertzs.
 */
uint16_t current_get_freq();

/**
 * @brief Return the phase value in degrees x 100
 *
 * @retval Phase value in degrees x 100.
 */
uint16_t current_get_phase();

/**
 * @brief Return the current and phase values. Usefull for get this values at
 * the same moment
 * 
 * @param[out] metrics Measured current (x100) and phase (x100).
 *
 */
void current_get_metrics(current_metrics_t* metrics);

/**
 * @brief Enables sync
 */
void current_enable_sync();

/**
 * @brief Disables sync, usefull for debug
 */
void current_disable_sync();

/**
 * @brief Set sync flag
 */
void current_set_sync();

/**
 * @brief Start calibration process
 * 
 * @param calib_current Calibration current in dA
 */
void current_set_calib_pending(uint8_t calib_current);

#endif // __CURRENT_H

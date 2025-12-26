/**
 * @file timer.h
 *
 * @brief Timer header
 *
 * @version v0.0.0
 *
 */

#ifndef __TIMER_H
#define __TIMER_H

#include "app_utils.h"

typedef void(*timer_cb_t)();

/**
 * @brief Initialize the timer TCB0 module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb0_init();

/**
 * @brief Start the timer TCB0
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb0_start();

/**
 * @brief Stop the timer TCB0
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb0_stop();

/**
 * @brief Initialize the timer TCB1 module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb1_init();

/**
 * @brief Start the timer TCB1
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb1_start();

/**
 * @brief Stop the timer TCB1
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t timer_tcb1_stop();

/**
 * @brief Return the number of milliseconds since program start
 *
 * @retval Milliseconds since program start
 */
uint32_t millis();

#endif // __TIMER_H
/**
 * @file relay.h
 *
 * @brief Relay header
 *
 * @version v0.0.0
 *
 */

#ifndef __RELAY_H
#define __RELAY_H

#include "app_utils.h"

/**
 * @brief Initialize the relay module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t relay_init();

/**
 * @brief Set the relay
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t relay_set();

/**
 * @brief Clear the relay
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t relay_reset();

/**
 * @brief Return the relay status
 *
 * @retval 1 relay is set.
 * @retval 0 relay is clear.
 */
uint8_t relay_get();

#endif // __RELAY_H

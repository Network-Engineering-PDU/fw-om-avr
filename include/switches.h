/**
 * @file switches.h
 *
 * @brief Switches header
 *
 * @version v0.0.0
 *
 */

#ifndef __SWITCHES_H
#define __SWITCHES_H

#include "app_utils.h"

/**
 * @brief Initialize the switches module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t switches_init();

/**
 * @brief Read the switches status and saves it in a global variable
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t switches_read();

/**
 * @brief Return the fuse status
 *
 * @retval Fuse status.
 */
uint8_t switches_get_fuse();

/**
 * @brief Return the conector type
 *
 * @retval Connector type.
 */
uint8_t switches_get_connector();

/**
 * @brief Return the I2C address
 *
 * @retval I2C address.
 */
uint8_t switches_get_addr();

#endif // __SWITCHES_H

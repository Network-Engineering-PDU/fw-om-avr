/**
 * @file i2c.h
 *
 * @brief I2C header
 *
 * @version v0.0.0
 *
 */

#ifndef __I2C_H
#define __I2C_H

#include "app_utils.h"

typedef err_t (*i2c_stop_cb_t)(void);
typedef err_t (*i2c_data_cb_t)(uint8_t* data_out, uint8_t data_in, uint8_t read);

/**
 * @brief Initialize the I2C module
 *
 * @param[in] addr I2C address to be configured.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t i2c_init(uint8_t addr);

/**
 * @brief Condifure the I2C module with calbacks
 *
 * @param[in] l_stop_cb Callback for I2C stop event.
 *
 * @param[in] l_data_cb Callback for I2C data event.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t i2c_config(i2c_stop_cb_t l_stop_cb, i2c_data_cb_t l_data_cb);

/**
 * @brief Returns the real I2C address based on switches position
 *
 * @param[in] om_id switches position 
 *
 * @retval Real I2C address.
 */
uint8_t i2c_get_real_addr(uint8_t om_id);

#endif // __I2C_H
#ifndef I2C_COMMANDS_H__
#define I2C_COMMANDS_H__

#include "app_utils.h"

/**
 * @brief Initialize the I2C commands module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t i2c_commands_init();

/**
 * @brief Execute pending I2C operation 
 *
 */
void i2c_fire();

#endif /* I2C_COMMANDS_H__ */

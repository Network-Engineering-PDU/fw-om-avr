/**
 * @file gpio.h
 *
 * @brief GPIO header
 *
 * @version v0.0.0
 *
 */

#ifndef __GPIO_H
#define __GPIO_H

#include "app_utils.h"

#define PA  0x00
#define PA0 0x00
#define PA1 0x01
#define PA2 0x02
#define PA3 0x03
#define PA4 0x04
#define PA5 0x05
#define PA6 0x06
#define PA7 0x07

#define PC  0x02
#define PC0 0x20
#define PC1 0x21
#define PC2 0x22
#define PC3 0x23

#define PD  0x03
#define PD0 0x30
#define PD1 0x31
#define PD2 0x32
#define PD3 0x33
#define PD4 0x34
#define PD5 0x35
#define PD6 0x36
#define PD7 0x37

#define PF  0x05
#define PF0 0x50
#define PF1 0x51
#define PF2 0x52
#define PF3 0x53
#define PF4 0x54
#define PF5 0x55
#define PF6 0x56
#define PF7 0x57

typedef enum {
	GPIO_INPUT  = 0,
	GPIO_OUTPUT = 1,
} gpio_mode_t;

/**
 * @brief Initialize the GPIO module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t gpio_init();

/**
 * @brief Configure a GPIO pin
 *
 * @param[in] pin Pin identifier.
 * @param[in] mode Mode to be configured.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t gpio_config(uint8_t pin, gpio_mode_t mode);

/**
 * @brief Set a GPIO pin
 *
 * @param[in] pin Pin identifier.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t gpio_set(uint8_t pin);

/**
 * @brief Clear a GPIO pin
 *
 * @param[in] pin Pin identifier.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t gpio_clear(uint8_t pin);

/**
 * @brief Toggle a GPIO pin
 *
 * @param[in] pin Pin identifier.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t gpio_toggle(uint8_t pin);

/**
 * @brief Return the current value of a GPIO
 *
 * @param[in] pin Pin identifier.
 *
 * @retval Pin value.
 */
uint8_t gpio_read(uint8_t pin);

#endif // __GPIO_H

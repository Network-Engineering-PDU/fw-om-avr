/**
 * @file uart.h
 *
 * @brief UART header
 *
 * @version v0.0.0
 *
 */

#ifndef __UART_H
#define __UART_H

#include "app_utils.h"

/**
 * @brief Initialize the UART module
 *
 * @param[in] baud Baudrate to bi configured.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t uart_init(uint32_t baud);

/**
 * @brief Tranmit a byte by UART
 *
 * @param[in] txd Byte to be transmited.
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t uart_tx(uint8_t txd);

#endif // __UART_H

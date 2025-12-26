/**
 * @file uart_io.h
 *
 * @brief UPART IO header
 *
 * @version v0.0.0
 *
 */

#ifndef __UART_IO_H
#define __UART_IO_H

#include "app_utils.h"

/**
 * @brief Initialize the UART IO module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t uart_io_init();

#endif // __UART_IO_H

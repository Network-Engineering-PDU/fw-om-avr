/**
 * @file storage.h
 *
 * @brief Storage module header
 *
 * Module that writes and reads storage data in flash.
 *
 * @version v0.0.0
 *
 */

#ifndef __STORAGE_H
#define __STORAGE_H

#include <stdbool.h>
#include "app_utils.h"

/**
 * @brief Storage data type
 */
typedef struct {
	uint32_t magic_number;
	uint8_t  relay_status;
	float    calib;
} storage_data_t;

/**
 * @brief Initialize storage module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t storage_init();

/**
 * @brief Reads storage data from storage address
 *
 * @param[in] data Pointer to storage data type
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t storage_read(storage_data_t* data);

/**
 * @brief Writes storage data in storage address
 *
 * @param[in] data Pointer to storage data type
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t storage_write(storage_data_t* data);

#endif // __STORAGE_H

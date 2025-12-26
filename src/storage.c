#include "storage.h"
#include "config.h"

#include <string.h>
#include <avr/eeprom.h>

#define STORAGE_ADDR   0
#define STORAGE_MAGICN 0xABADCAFE

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

static storage_data_t storage_data;

/** Function prototypes *******************************************************/

static void _storage_read(storage_data_t* data);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static void _storage_read(storage_data_t* data)
{
	eeprom_busy_wait();
	eeprom_read_block((uint8_t*)data, (uint8_t*)STORAGE_ADDR,
			sizeof(storage_data_t));
	if (data->magic_number != STORAGE_MAGICN) {
		data->magic_number = STORAGE_MAGICN;
		data->relay_status = 0;
		data->calib = 0;
	}
}

/** Public functions **********************************************************/

err_t storage_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	_storage_read(&storage_data);

	return SUCCESS;
}

err_t storage_read(storage_data_t* data)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	memcpy(data, &storage_data, sizeof(storage_data_t));

	return SUCCESS;
}

err_t storage_write(storage_data_t* data)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	eeprom_busy_wait();
	eeprom_write_block((uint8_t*)data, (uint8_t*)STORAGE_ADDR,
			sizeof(storage_data_t));

	memcpy(&storage_data, data, sizeof(storage_data_t));

	return SUCCESS;
}

#include "config.h"

#include <util/delay.h>

#include "relay.h"
#include "gpio.h"
#include "storage.h"

#ifndef PIN_RELAY_SET
#define PIN_RELAY_SET PA5
#endif
#ifndef PIN_RELAY_RESET
#define PIN_RELAY_RESET PA6
#endif

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t relay_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	gpio_config(PIN_RELAY_SET, GPIO_OUTPUT);
	gpio_config(PIN_RELAY_RESET, GPIO_OUTPUT);

	return SUCCESS;
}

err_t relay_set()
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	gpio_set(PIN_RELAY_SET);
	_delay_ms(10);
	gpio_clear(PIN_RELAY_SET);

	storage_data_t data;
	storage_read(&data);
	data.relay_status = 1;
	storage_write(&data);

	return SUCCESS;
}

err_t relay_reset()
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	gpio_set(PIN_RELAY_RESET);
	_delay_ms(10);
	gpio_clear(PIN_RELAY_RESET);

	storage_data_t data;
	storage_read(&data);
	data.relay_status = 0;
	storage_write(&data);

	return SUCCESS;
}

uint8_t relay_get()
{
	storage_data_t data;
	storage_read(&data);

	return data.relay_status;
}

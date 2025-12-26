#include "config.h"

#include <util/delay.h>

#include "switches.h"
#include "gpio.h"
#include "boards.h"
#include "log.h"

#ifndef SW0

#define SW0             PA0
#define SW1             PA1
#define SW2             PA2

#define SW3             PA3
#define SW4             PA4
#define SW5             PA7
#define SW6             PA6

#define SW_INPUT_NUMBER  3
#define SW_INPUT_LIST    {SW0, SW1, SW2}
#define SW_OUTPUT_NUMBER 4
#define SW_OUTPUT_LIST   {SW3, SW4, SW5, SW6}
#define SW_ACTIVE_STATE  0

#endif

#define SW_ADDR         0    // 0
#define SW_ADDR_bm      63   // 0x3F
#define SW_FUSE         6    // 0x06
#define SW_FUSE_bm      64   // 0x40
#define SW_CONN         7    // 0c07
#define SW_CONN_bm      3840 // 0xF00

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static uint16_t switches_status = 0;
static const uint8_t sw_input_list[] = SW_INPUT_LIST;
static const uint8_t sw_output_list[] = SW_OUTPUT_LIST;

/** Function prototypes *******************************************************/

/**
 * @brief Clear a specific GPIO taking into account its active status.
 *
 * @param[in] pin Pin identifier.
 *
 * @retval SUCCESS on success, an error code otherwise.
 */
static void sw_gpio_clear(uint8_t pin);

/**
 * @brief Set a specific GPIO taking into account its active status.
 *
 * @param[in] pin Pin identifier.
 *
 * @retval SUCCESS on success, an error code otherwise.
 */
static void sw_gpio_set(uint8_t pin);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static void sw_gpio_clear(uint8_t pin) {
	gpio_clear(pin);
}
static void sw_gpio_set(uint8_t pin) {
	gpio_set(pin);
}

/** Public functions **********************************************************/

err_t switches_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	for (int i = 0; i < SW_INPUT_NUMBER; i++) {
		gpio_config(sw_input_list[i], GPIO_INPUT);
	}
	for (int i = 0; i < SW_OUTPUT_NUMBER; i++) {
		gpio_config(sw_output_list[i], GPIO_OUTPUT);
		sw_gpio_set(sw_output_list[i]);
	}

	return SUCCESS;
}

err_t switches_read()
{
	switches_status = 0;

	for (int i = 0; i < SW_OUTPUT_NUMBER; i++) {
		for (int j = 0; j < SW_OUTPUT_NUMBER; j++) {
			sw_gpio_set(sw_output_list[j]);
		}
		sw_gpio_clear(sw_output_list[i]);
		for (int j = 0; j < SW_INPUT_NUMBER; j++) {
			uint8_t v = gpio_read(sw_input_list[j]);
			if (v == 0) {
				switches_status |= (1 << (j * SW_OUTPUT_NUMBER + i));
			}
		}
	}

	return SUCCESS;
}
uint8_t switches_get_addr()
{
	return (switches_status & SW_ADDR_bm);
}

uint8_t switches_get_fuse()
{
	return (switches_status & SW_FUSE_bm) >> 6;
}

uint8_t switches_get_connector()
{
	return (switches_status & SW_CONN_bm) >> 8;
}


#include <avr/io.h>
#include <avr/interrupt.h>

#include "log.h"
#include "gpio.h"
#include "current.h"
#include "voltage_detector.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/

/**
 * @brief Callback for GPIO PORTC interrupt
 */
ISR(PORTC_PORT_vect)
{
	if (PORTC.INTFLAGS & (PIN3_bm)) {
		PORTC.INTFLAGS = PIN3_bm; // Clear interrupt flags
		current_set_sync();
	}
	if (PORTC.INTFLAGS & (PIN2_bm)) {
		PORTC.INTFLAGS = PIN2_bm; // Clear interrupt flags
		voltage_detector_opto_int();
	}
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t gpio_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	return SUCCESS;
}

// DIRSET Y DIRCLR pone la dirección sin tener que hacer un
// read-modify-write, a diferencia de DIR
// PORTx_DIRSET = 1 (en el bit que corresponda) OUTPUT
// PORTx_DIRCLR = 1 (en el bit que corresponda) INPUT
err_t gpio_config(uint8_t pin, gpio_mode_t mode)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (PA):
		if (mode) {
			PORTA.DIRSET |= (1 << n);
		} else {
			PORTA.DIRCLR |= (1 << n);
		}
		break;
	case (PC):
		if (mode) {
			PORTC.DIRSET |= (1 << n);
		} else {
			PORTC.DIRCLR |= (1 << n);
		}
		break;
	case (PD):
		if (mode) {
			PORTD.DIRSET |= (1 << n);
		} else {
			PORTD.DIRCLR |= (1 << n);
		}
		break;
	case (PF):
		if (mode) {
			PORTF.DIRSET |= (1 << n);
		} else {
			PORTF.DIRCLR |= (1 << n);
		}
		break;
	default:
		// LOG("Unexpected port selected")
		break;
	}

	return SUCCESS;
}

// OUTSET y OUTCLR pone el valor sin tener que hacer un
// read-modify-write, a diferencia de OUT
// PORTx_OUTSET = 1 (en el bit que corresponda) HIGH
// PORTx_OUTCLR = 1 (en el bit que corresponda) LOW
// PORTx_OUTTGL = 1 (en el bit que corresponda) TOGGLE
err_t gpio_set(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (PA):
		PORTA.OUTSET = (1 << n);
		break;
	case (PC):
		PORTC.OUTSET = (1 << n);
		break;
	case (PD):
		PORTD.OUTSET = (1 << n);
		break;
	case (PF):
		PORTF.OUTSET = (1 << n);
		break;
	default:
		// LOG("Unexpected port selected")
		break;
	}

	return SUCCESS;
}

err_t gpio_clear(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (PA):
		PORTA.OUTCLR = (1 << n);
		break;
	case (PC):
		PORTC.OUTCLR = (1 << n);
		break;
	case (PD):
		PORTD.OUTCLR = (1 << n);
		break;
	case (PF):
		PORTF.OUTCLR = (1 << n);
		break;
	default:
		// LOG("Unexpected port selected")
		break;
	}

	return SUCCESS;
}

err_t gpio_toggle(uint8_t pin)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;

	switch (port) {
	case (PA):
		PORTA.OUTTGL |= (1 << n);
		break;
	case (PC):
		PORTC.OUTTGL |= (1 << n);
		break;
	case (PD):
		PORTD.OUTTGL |= (1 << n);
		break;
	case (PF):
		PORTF.OUTTGL |= (1 << n);
		break;
	default:
		// LOG("Unexpected port selected")
		break;
	}

	return SUCCESS;
}

	// PORTA_IN = 0 LOW; PORTA_IN = 1 HIGH

uint8_t gpio_read(uint8_t pin)
{
	uint8_t n = pin & 0x0F;
	uint8_t port = (pin >> 4) & 0x0F;
	uint8_t value = 0;

	switch (port) {
	case (PA):
		value = (PORTA.IN >> n) & 0x01;
		break;
	case (PC):
		value = (PORTC.IN >> n) & 0x01;
		break;
	case (PD):
		value = (PORTD.IN >> n) & 0x01;
		break;
	case (PF):
		value = (PORTF.IN >> n) & 0x01;
		break;
	default:
		// LOG("Unexpected port selected")
		break;
	}

	return value;
}
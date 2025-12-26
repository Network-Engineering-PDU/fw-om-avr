#include <avr/interrupt.h>

#include "voltage_detector.h"
#include "timer.h"
#include "boards.h"
#include "gpio.h"
#include "log.h"

#define LAST_OPTO_TH 250UL // 250 ms

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
volatile static uint32_t last_opto = 0;

/** Callback definitions ******************************************************/
/** Public functions **********************************************************/

err_t voltage_detector_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	cli();
	// PC2 is harcoded, voltage detector in om_boardv1
	PORTC.PIN2CTRL |= (1 << PORT_PULLUPEN_bp);
	PORTC.PIN2CTRL |= (PORT_ISC_RISING_gc << PORT_ISC_gp);
	sei();

	return SUCCESS;
}

bool voltage_detector_get()
{
	return ((millis() - last_opto) < LAST_OPTO_TH);
}

void voltage_detector_opto_int()
{
	// LOG_DEBUG("last_opto: %ld", (millis() - last_opto));
	last_opto = millis();
}

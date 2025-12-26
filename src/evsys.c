#include <avr/io.h>

#include "evsys.h"
#include "log.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t evsys_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	return SUCCESS;
}

err_t evsys_tcb1_adc0()
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	EVSYS.CHANNEL0 |= EVSYS_CHANNEL0_TCB1_CAPT_gc;
	EVSYS.USERADC0START |= EVSYS_USER_CHANNEL0_gc;

	return SUCCESS;
}
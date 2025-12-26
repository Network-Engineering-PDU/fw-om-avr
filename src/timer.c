#include <avr/interrupt.h>

#include "config.h"
#include "timer.h"
#include "log.h"

/** Global variables **********************************************************/

static uint8_t flag_init_tcb0 = 0;
static uint8_t flag_init_tcb1 = 0;

volatile static uint32_t timer_tcb0_counter = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/

/**
 * @brief Callback for timer TCB0 interrupt
 */
ISR(TCB0_INT_vect)
{
	if (TCB0.INTFLAGS & TCB_CAPT_bm) {
		TCB0.INTFLAGS |= TCB_CAPT_bm; // Clear interrupt flags
		timer_tcb0_counter++;
	}
}

/**
 * @brief Callback for timer TCB1 interrupt
 */
ISR(TCB1_INT_vect)
{
	if (TCB1.INTFLAGS & TCB_CAPT_bm) {
		TCB1.INTFLAGS |= TCB_CAPT_bm; // Clear interrupt flags
		LOG_INFO("TCB1 CAPT evt");
	}
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t timer_tcb0_init()
{
	if (flag_init_tcb0) {
		return ERR_INVALID_STATE;
	}
	flag_init_tcb0 = 1;

	cli();
	TCB0.CCMP = (uint16_t)(F_CPU/1000 - 1); // Compare value (F_CPU/1000 = 1 ms)
	TCB0.CTRLB |= (TCB_CNTMODE_INT_gc);     // Periodic interrupt mode
	TCB0.EVCTRL |= (1 << TCB_CAPTEI_bp);    // Capture Event Input Enable
	TCB0.INTCTRL |= (1 << TCB_CAPT_bp);     // Enable capture
	TCB0.CTRLA |= (TCB_CLKSEL_DIV1_gc);     // Clk source is CLK_PER
	sei();

	return SUCCESS;
}

err_t timer_tcb0_start()
{
	if (!flag_init_tcb0) {
		return ERR_INVALID_STATE;
	}

	TCB0.CTRLA |= (1 << TCB_ENABLE_bp); // Enable timer
	return SUCCESS;
}

err_t timer_tcb0_stop()
{
	if (!flag_init_tcb0) {
		return ERR_INVALID_STATE;
	}

	TCB0.CTRLA &= ~(1 << TCB_ENABLE_bp); // Enable timer

	return SUCCESS;
}

err_t timer_tcb1_init()
{
	if (flag_init_tcb1) {
		return ERR_INVALID_STATE;
	}
	flag_init_tcb1 = 1;

	cli();
	TCB1.CCMP = (uint16_t)(F_CPU/4000 - 1); // Compare value (16M / 16k = 1 ms)
	TCB1.CTRLB |= (TCB_CNTMODE_INT_gc);     // Periodic interrupt mode
	TCB1.CTRLA |= (TCB_CLKSEL_DIV2_gc);     // Clk source is CLK_PER
	sei();

	return SUCCESS;
}

err_t timer_tcb1_start()
{
	if (!flag_init_tcb1) {
		return ERR_INVALID_STATE;
	}

	TCB1.CNTL = 0;
	TCB1.CNTH = 0;
	TCB1.CTRLA |= (1 << TCB_ENABLE_bp); // Enable timer

	return SUCCESS;
}

err_t timer_tcb1_stop()
{
	if (!flag_init_tcb1) {
		return ERR_INVALID_STATE;
	}

	TCB1.CTRLA &= ~(1 << TCB_ENABLE_bp); // Enable timer
	return SUCCESS;
}

uint32_t millis()
{
	return timer_tcb0_counter;
}
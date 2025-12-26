#include <avr/interrupt.h>

#include "adc.h"
#include "gpio.h"
#include "log.h"
#include "timer.h"

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/

/**
 * @brief Return the analogic input for MUXPOS and MUXNEG registers from a pin
 *
 * @param[in] pin Pin identifier.
 *
 * @retval Analogic pin identifier.
 */
static uint8_t get_ain_from_pin(uint8_t pin);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static uint8_t get_ain_from_pin(uint8_t pin)
{
	switch (pin) {
	case PD1:
		return ADC_MUXPOS_AIN1_gc;
	case PD2:
		return ADC_MUXPOS_AIN2_gc;
	case PD3:
		return ADC_MUXPOS_AIN3_gc;
	case PD4:
		return ADC_MUXPOS_AIN4_gc;
	case PD5:
		return ADC_MUXPOS_AIN5_gc;
	case PD6:
		return ADC_MUXPOS_AIN6_gc;
	case PD7:
		return ADC_MUXPOS_AIN7_gc;
	case PF0:
		return ADC_MUXPOS_AIN16_gc;
	case PF1:
		return ADC_MUXPOS_AIN17_gc;
	case PF2:
		return ADC_MUXPOS_AIN18_gc;
	case PF3:
		return ADC_MUXPOS_AIN19_gc;
	case PF4:
		return ADC_MUXPOS_AIN20_gc;
	case PF5:
		return ADC_MUXPOS_AIN21_gc;
	case PA2:
		return ADC_MUXPOS_AIN22_gc;
	case PA3:
		return ADC_MUXPOS_AIN23_gc;
	case PA4:
		return ADC_MUXPOS_AIN24_gc;
	case PA5:
		return ADC_MUXPOS_AIN25_gc;
	case PA6:
		return ADC_MUXPOS_AIN26_gc;
	case PA7:
		return ADC_MUXPOS_AIN27_gc;
	case PC0:
		return ADC_MUXPOS_AIN28_gc;
	case PC1:
		return ADC_MUXPOS_AIN29_gc;
	case PC2:
		return ADC_MUXPOS_AIN30_gc;
	case PC3:
		return ADC_MUXPOS_AIN31_gc;
	default:
		return 0;
	}
}

/** Public functions **********************************************************/

err_t adc_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	return SUCCESS;
}

err_t adc_config(adc_config_t* config)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	cli();
	VREF.ADC0REF |= VREF_REFSEL_VDD_gc; // Reference voltage level for ADC0. // 3v3 volts
	VREF.ADC0REF |= VREF_ALWAYSON_bm;

	//TODO: el reloj del micro no es 24M, es 16M
	ADC0.CTRLC |= ADC_PRESC_DIV2_gc;     // Prescaler: 24M/2 = 12MHz 

	if (config->mode == ADC_MODE_SINGLE_ENDED) {
		ADC0.CTRLA |= ADC_CONVMODE_SINGLEENDED_gc;     // Single-ended mode
	} else if (config->mode == ADC_MODE_DIFFERENTIAL) {
		ADC0.CTRLA |= ADC_CONVMODE_DIFF_gc;            // Differential mode
		ADC0.MUXNEG |= get_ain_from_pin(config->pinn); // Select - input
	}
	ADC0.MUXPOS |= get_ain_from_pin(config->pinp);     // Select + input

	ADC0.CTRLA |= ADC_RESSEL_12BIT_gc;    // Select 12 bit resolution

	ADC0.INTCTRL |= (1 << ADC_RESRDY_bp); // Result Ready Interrupt Enable
	ADC0.EVCTRL |= (1 << ADC_STARTEI_bp); // Conversion is triggered by an event

	ADC0.CTRLA |= (1 << ADC_ENABLE_bp);   // Enable ADC
	sei();

	return SUCCESS;
}

err_t adc_trigger()
{
	ADC0.COMMAND |= (1 << ADC_STCONV_bp); // Start conversion
	return SUCCESS;
}

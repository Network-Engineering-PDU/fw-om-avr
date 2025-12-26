#include "config.h"

#include <avr/io.h>
#include <avr/cpufunc.h>
#include <util/delay.h>
#include <stdio.h>

#include "main.h"
#include "version.h"
#include "app_utils.h"
#include "gpio.h"
#include "uart.h"
#include "uart_io.h"
#include "log.h"
#include "storage.h"
#include "relay.h"
#include "switches.h"
#include "timer.h"
#include "voltage_detector.h"
#include "i2c.h"
#include "i2c_commands.h"
#include "adc.h"
#include "evsys.h"
#include "current.h"

#ifndef PIN_MLX
#define PIN_MLX PA7
#endif
#ifndef PIN_REF
#define PIN_REF PD7
#endif

#define SYNC_MS      5000
#define SYNC_TIMEOUT 3000

/* Global variables ***********************************************************/

uint8_t reset_flag = 0;

/* Function prototypes ********************************************************/

/**
 * @brief Configure the clock with the 24MHz external xtal.
 *
 * @retval SUCCESS on success, an error code otherwise.
 */
static err_t clock_init();

/* Callbacks ******************************************************************/
/* Function definitions *******************************************************/

static err_t clock_init()
{
	uint8_t xoschfctrla = 0;
	xoschfctrla |= CLKCTRL_FRQRANGE_24M_gc; // Max 24 MHz xtal frequency
	xoschfctrla |= CLKCTRL_SELHF_XTAL_gc;   // External xtal on the XTALHFx pins
	xoschfctrla |= CLKCTRL_ENABLE_bm;       // External clock enabled
	xoschfctrla |= CLKCTRL_RUNSTBY_bm;      // Osc will always run
	xoschfctrla |= CLKCTRL_CSUTHF_4K_gc;    // start-up time 4K XOSCHF cycles
	ccp_write_io((uint8_t*)(&CLKCTRL_XOSCHFCTRLA), xoschfctrla);

	// Wait until clock source stable
	while (!(CLKCTRL.MCLKSTATUS & CLKCTRL_EXTS_bm));

	uint8_t mclkctrla = 0;
	mclkctrla |= CLKCTRL_CLKSEL_EXTCLK_gc;  // Select external 24MHz HF xtal
	ccp_write_io((uint8_t*)(&CLKCTRL_MCLKCTRLA), mclkctrla);

	// Wait until clock selection done
	while (CLKCTRL.MCLKSTATUS & CLKCTRL_SOSC_bm);

	return SUCCESS;
}

/* Main function **************************************************************/

int main(void)
{
	ERROR_CHECK(clock_init());
	ERROR_CHECK(gpio_init());
	ERROR_CHECK(uart_init(UART_BAUDRATE));
	ERROR_CHECK(uart_io_init());
	_delay_ms(100);
	LOG_INFO(VERSION_INFO);
	ERROR_CHECK(storage_init());
	ERROR_CHECK(relay_init());
	ERROR_CHECK(switches_init());
	ERROR_CHECK(voltage_detector_init());
	ERROR_CHECK(adc_init());
	ERROR_CHECK(timer_tcb0_init());
	ERROR_CHECK(timer_tcb1_init());
	ERROR_CHECK(evsys_init());
	ERROR_CHECK(current_init());

	ERROR_CHECK(evsys_tcb1_adc0());

	adc_config_t adc_conf;
	adc_conf.mode = ADC_MODE_SINGLE_ENDED;
	adc_conf.pinp = PIN_MLX;
	adc_conf.pinn = PIN_REF;
	ERROR_CHECK(adc_config(&adc_conf));

	_delay_ms(100);

	ERROR_CHECK(switches_read());
	LOG_INFO("Fuse status: %d", switches_get_fuse());
	LOG_INFO("Connector type: %d", switches_get_connector());
	uint8_t om_id = switches_get_addr();
	uint8_t i2c_addr = i2c_get_real_addr(om_id);
	LOG_INFO("OM ID: %d (0x%x)", om_id, om_id);
	LOG_INFO("I2C address: %d (0x%x)", i2c_addr, i2c_addr);

	ERROR_CHECK(i2c_init(i2c_addr));
	ERROR_CHECK(i2c_commands_init());

	ERROR_CHECK(timer_tcb0_start());

	while (1) {
		if (reset_flag) {
			_delay_ms(100);
			// Software reset is protected
			ccp_write_io((uint8_t*)(&RSTCTRL_SWRR), 1);
		}

		current_fire();
		i2c_fire();
	}

	return 0;
}
#include "uart.h"
#include "gpio.h"
#include "boards.h"
#include "config.h"

#include <avr/io.h>

#include <stdbool.h>
#include <stdio.h>

#define BRG_BAUD(freq, baud) ((64 * (freq)) / (16 * (baud)))

/** Global variables **********************************************************/

static uint8_t flag_init = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t uart_init(uint32_t baud)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	// gpio_config(PIN_RX, GPIO_INPUT);
	gpio_config(PIN_TX, GPIO_OUTPUT);

	// CTRLC register (default values): 8N1
	// CMODE(mode) = asynchronous;
	// PMODE(parity) = disabled;
	// SBMODE(stopbits) = 1;
	// CHSIZE(char size) = 8bit;

	// Set baudrate
	// Mode asynchronous, conditions: f <= f_clk / S
	// Baud rate, f_baud = (64 * f_clk) / (S * baud)
	// USART.BAUD Register Value, BAUD = (64 * f_clk) / (S * f_baud)
	// S (n_samples per bit) = 16 (async), 8 (async, double speed), 2 (sync)
	// BAUD = (64 * F_CPU) / (16 * 115200) = 833,33 = 833

	uint16_t brg = BRG_BAUD(F_CPU, baud);

#if PIN_TX == PD4 // CNANO_BOARD
	// [ALT3] PD4:Tx, PD5:Rx, PD6:XCK, PD7:XDIR
	PORTMUX.USARTROUTEA &= ~(PORTMUX_USART0_gm);
	PORTMUX.USARTROUTEA |= PORTMUX_USART0_ALT3_gc;
	USART0.CTRLB &= ~USART_TXEN_bm; // Stop TX
	USART0_BAUD = brg;
	USART0.CTRLB |= USART_TXEN_bm; // start TX
#elif PIN_TX == PD6 // OM_BOARD
	// [ALT2] PD6:Tx, PD7:Rx
	PORTMUX.USARTROUTEA &= ~(PORTMUX_USART1_gm);
	PORTMUX.USARTROUTEA |= PORTMUX_USART1_ALT2_gc;
	USART1.CTRLB &= ~USART_TXEN_bm; // Stop TX
	USART1_BAUD = brg;
	USART1.CTRLB |= USART_TXEN_bm; // start TX
#endif

	return SUCCESS;
}

err_t uart_tx(uint8_t txd)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	// Wait until output buffer is empty
#if PIN_TX == PD4 // CNANO_BOARD
	while (!(USART0.STATUS & USART_DREIF_bm));
	USART0.STATUS |= USART_TXCIF_bm;
	USART0.TXDATAL = txd;
#elif PIN_TX == PD6 // OM_BOARD
	while (!(USART1.STATUS & USART_DREIF_bm));
	USART1.STATUS |= USART_TXCIF_bm;
	USART1.TXDATAL = txd;
#endif

	return SUCCESS;
}
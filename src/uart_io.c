#include <stdio.h>

#include "uart_io.h"
#include "uart.h"

/** Function prototypes *******************************************************/

static int uart_putchar(char c, FILE *stream);

/** Global variables **********************************************************/

static FILE mystdout = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/

static int uart_putchar(char c, FILE *stream)
{
	uart_tx(c);

	return 0;
}

/** Public functions **********************************************************/

err_t uart_io_init()
{
	stdout = &mystdout;
	
	return SUCCESS;
}
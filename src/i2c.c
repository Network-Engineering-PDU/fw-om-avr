#include <avr/interrupt.h>
#include <stdbool.h>

#include "i2c.h"
#include "log.h"

#define SEND_ACK() TWI0.SCTRLB = TWI_ACKACT_ACK_gc | TWI_SCMD_RESPONSE_gc
#define SEND_NACK() TWI0.SCTRLB = TWI_ACKACT_NACK_gc | TWI_SCMD_RESPONSE_gc

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static uint8_t addr = 0;

static i2c_stop_cb_t stop_cb;
static i2c_data_cb_t data_cb;

/** Function prototypes *******************************************************/
/** Signal handlers ***********************************************************/
/** Callback definitions ******************************************************/

ISR(TWI0_TWIS_vect)
{
	uint8_t twi_status = TWI0.SSTATUS;

#if 0
	LOG_INFO("TWI0.SSTATUS=%x (DIF=%x, APIF=%x, COLL=%x, BUSERR=%x, DIR=%x, AP=%x)",
			twi_status,
			(twi_status & TWI_DIF_bm) ? 1 : 0,
			(twi_status & TWI_APIF_bm) ? 1 : 0,
			(twi_status & TWI_COLL_bm) ? 1 : 0,
			(twi_status & TWI_BUSERR_bm) ? 1 : 0,
			(twi_status & TWI_DIR_bm) ? 1 : 0,
			(twi_status & TWI_AP_bm) ? 1 : 0);
#endif

	if (twi_status & TWI_APIF_bm) { // Address or stopbit interrupt
		if (twi_status & TWI_AP_bm) { // Address
			if (twi_status & TWI_DIR_bm) { // Master read
				addr = 1;
			}
		} else {
			if (stop_cb != NULL) {
				stop_cb();
			}
		}
		SEND_ACK();
	}

	if (twi_status & TWI_DIF_bm) { // Data interrupt
		uint8_t err;
		if (twi_status & TWI_DIR_bm) { // Master read
			if (addr || !(twi_status & TWI_RXACK_bm)) {
				addr = 0;
				if (data_cb != NULL) {
					uint8_t data_out;
					err = data_cb(&data_out, TWI0.SDATA, 1);
					if (err != SUCCESS) {
						SEND_NACK();
					} else {
						TWI0.SDATA = data_out;
						SEND_ACK();
					}
				} else {
					SEND_NACK();
				}
			} else {
				SEND_ACK();
			}
		} else { // Master write
			if (data_cb != NULL) {
				err = data_cb(NULL, TWI0.SDATA, 0);
				if (err == SUCCESS) {
					SEND_ACK();
				} else {
					SEND_NACK();
				}
			} else {
				SEND_ACK();
			}
		}
	}

	if (twi_status & TWI_COLL_bm) {
		twi_status = TWI_COLL_bm; // Clear interrupt flags
		LOG_ERROR("TWI_COLL");
	}
	if (twi_status & TWI_BUSERR_bm) {
		twi_status = TWI_BUSERR_bm; // Clear interrupt flags
		LOG_ERROR("TWI_BUSERR");
	}
}

/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t i2c_init(uint8_t addr)
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	cli();
	TWI0.CTRLA |= TWI_SDASETUP_4CYC_gc;          // SDA setup
	TWI0.SADDR = addr << 1;                      // I2C slave address setup [7:1]
	// TWI0.SADDR |= 1;                             // I2C general call enabled
	TWI0.SADDRMASK |= TWI_ADDREN_bm;             // Address Mask Enable
	TWI0.SADDRMASK |= (0x0E << TWI_ADDRMASK_gp); // Address Mask Enable
	TWI0.SCTRLA |= (1 << TWI_DIEN_bp);           // Data Interrupt Enable
	TWI0.SCTRLA |= (1 << TWI_APIEN_bp);          // Address or Stop Interrupt Enable
	TWI0.SCTRLA |= (1 << TWI_PIEN_bp);           // Stop Interrupt Enable
	TWI0.SCTRLA |= (1 << TWI_ENABLE_bp);         // Enable TWI Client
	sei();

	return SUCCESS;
}

err_t i2c_config(i2c_stop_cb_t l_stop_cb, i2c_data_cb_t l_data_cb)
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	stop_cb = l_stop_cb;
	data_cb = l_data_cb;

	return SUCCESS;
}

uint8_t i2c_get_real_addr(uint8_t om_id)
{
	return om_id + 16;
}

#include <avr/io.h>
#include <avr/cpufunc.h>

#include "i2c.h"
#include "i2c_commands.h"
#include "i2c_opcodes.h"
#include "log.h"

#include "relay.h"
#include "switches.h"
#include "calib.h"
#include "current.h"
#include "version.h"

#define I2C_ERROR 0xFF
#define I2C_WHO   0x31

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static uint8_t opcode = 0;

enum {
	I2C_STATE_IDLE = 0,
	I2C_STATE_ACTIVE = 1,
};
static uint8_t state = I2C_STATE_IDLE;

static uint8_t pending_op = 0;
static uint8_t pending_data = 0;
static err_t set_data_rc = 0;

static current_metrics_t metrics;

extern uint8_t reset_flag;

typedef union {
	float value;
	uint8_t bytes[4];
} calib_val_t;

static calib_val_t calib_val;

/** Function prototypes *******************************************************/

/**
 * @brief Callback for I2C stop event
 *
 * @retval SUCCESS on success.
 * @retval ERR_INVALID_STATE if state not idle or active.
 */
static err_t stop_cb();

/**
 * @brief Callback for I2C data event
 *
 * @param[out] data_out Data to be sent.
 *
 * @param[in] data_in Data received from master/host.
 *
 * @param[in] read 1 if master read operation, 0 if master write operation.
 *
 * @retval SUCCESS on success.
 * @retval ERR_INVALID_STATE if state not idle or active.
 * @retval ERR_INTERNAL if i2C error.
 */
static err_t data_cb(uint8_t* data_out, uint8_t data_in, uint8_t read);

/**
 * @brief Save the data received via I2C
 *
 * @param[in] op Opcode / address where data is stored.
 *
 * @param[in] data Data to be stored.
 *
 * @retval SUCCESS on success, an error code otherwise.
 */
static err_t set_data(uint8_t op, uint8_t data);

/**
 * @brief Return the data corresponding to the input opcode
 *
 * @param[in] op Opcode received. 
 *
 * @param[out] data Data corresponding to the opcode. 
 *
 * @retval SUCCESS on success, an error code otherwise.
 * @retval ERR_INVALD_DATA if the opcode doesn't exist.
 */
static err_t get_data(uint8_t op, uint8_t* data);

/** Callback definitions ******************************************************/

static err_t stop_cb()
{
	err_t err = SUCCESS;

	switch (state) {
	case I2C_STATE_IDLE:
		err = ERR_INVALID_STATE;
		LOG_ERROR("I2C invalid state");
		break;
	case I2C_STATE_ACTIVE:
		state = I2C_STATE_IDLE;
		break;
	default:
		err = ERR_INVALID_STATE;
	}

	return err;
}

static err_t data_cb(uint8_t* data_out, uint8_t data_in, uint8_t read)
{
	err_t err = SUCCESS;

	switch (state) {
	case I2C_STATE_IDLE:
		if (read) {
			err = ERR_INTERNAL;
		} else {
			state = I2C_STATE_ACTIVE;
			opcode = data_in;
		}
		break;
	case I2C_STATE_ACTIVE:
		if (read) {
			err = get_data(opcode++, data_out);
		} else {
			if (pending_op == 0) {
				pending_op = opcode++;
				pending_data = data_in;
			} else {
				err = ERR_INVALID_STATE;
			}
		}
		break;
	default:
		err = ERR_INVALID_STATE;
	}

	return err;
}

/** Function definitions ******************************************************/

static err_t set_data(uint8_t op, uint8_t data)
{
	LOG_INFO("I2C set. op: %d (0x%x), data: %d (0x%x)", op, op, data, data);

	switch (op) {
	case I2C_OP_RELAY:
		if (data) {
			relay_set();
		} else {
			relay_reset();
		}
		break;
	case (I2C_OP_RESET):
		if (data) {
			reset_flag = 1;
		}
		break;
	case (I2C_OP_CALIB_XMSB):
		calib_val.bytes[3] = data;
		break;
	case (I2C_OP_CALIB_MSB):
		calib_val.bytes[2] = data;
		break;
	case (I2C_OP_CALIB_LSB):
		calib_val.bytes[1] = data;
		break;
	case (I2C_OP_CALIB_XLSB):
		calib_val.bytes[0] = data;
		calib_set_k(calib_val.value);
		break;
	case I2C_OP_CALIB_SET:
		// data is actual current in A*10 (max is 25,5 A)
		current_set_calib_pending(data);
		break;
	case I2C_OP_SW_READ:
		switches_read();
		break;
	case (I2C_OP_EN_MEASURE):
		if (data) {
			current_enable_sync();
		} else {
			current_disable_sync();
		}
		break;

	default:
		LOG_ERROR("I2C_INVALID_OPCODE (0x%x)", op);
		break;
	}

	return SUCCESS;
}

static err_t get_data(uint8_t op, uint8_t* data)
{
	// LOG_INFO("I2C get. op: %d (0x%x)", op, op);
	err_t err = SUCCESS;

	switch (op) {
	case I2C_OP_FW_VER_MAJOR:
		*data = VERSION_MAJOR;
		break;
	case I2C_OP_FW_VER_MINOR:
		*data = VERSION_MINOR;
		break;
	case I2C_OP_FW_VER_FIX:
		*data = VERSION_FIX;
		break;
	case I2C_OP_WHO_AM_I:
		*data = I2C_WHO;
		break;
	case I2C_OP_STATE:
		*data = 0;
		// TODO: define OM status. 0 = SUCCESS
		// Possible status: 0: SUCCESS, 1: NO_DATA, 2: NO_CURR, 3: OVR_CURR, 4: CURR_ERR, 5: PHASE_ERR
		break;
	case (I2C_OP_CONN):
		*data = switches_get_connector();
		break;
	case (I2C_OP_FUSE):
		*data = switches_get_fuse();
		break;
	case (I2C_OP_CURRENT_MSB):
		current_get_metrics(&metrics);
		*data = (metrics.rms >> 8) & 0xFF;
		break;
	case (I2C_OP_CURRENT_LSB):
		*data = metrics.rms & 0xFF;
		break;
	case (I2C_OP_PHASE_MSB):
		*data = (metrics.phase >> 8) & 0xFF;
		break;
	case (I2C_OP_PHASE_LSB):
		*data = metrics.phase & 0xFF;
		break;
	case (I2C_OP_RELAY):
		*data = relay_get();
		break;
	case (I2C_OP_CALIB_XMSB):
		calib_val.value = calib_get();
	case (I2C_OP_CALIB_MSB):
	case (I2C_OP_CALIB_LSB):
	case (I2C_OP_CALIB_XLSB):
		*data = calib_val.bytes[3 - (op - I2C_OP_CALIB_XMSB)];
		break;
	case (I2C_OP_SYNC_C_MSB):
		*data = (metrics.sync_counter >> 8) & 0xFF;
		break;
	case (I2C_OP_SYNC_C_LSB):
		*data = metrics.sync_counter & 0xFF;
		break;
	default:
		// LOG_ERROR("I2C_INVALID_OPCODE (0x%x)", op);
		err = ERR_INVALD_DATA;
		*data = I2C_ERROR;
		break;
	}

	return err;
}

/** Public functions **********************************************************/

err_t i2c_commands_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	RETURN_ON_ERROR(i2c_config(stop_cb, data_cb));

	return SUCCESS;
}

void i2c_fire()
{
	if (pending_op != 0) {
		set_data_rc = set_data(pending_op, pending_data);
		pending_op = 0;
	}
}

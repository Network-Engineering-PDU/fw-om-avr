/**
 * @file i2c_opcpdes.h
 *
 * @brief Definition of the I2C opcodes
 *
 * @version v0.0.0
 *
 */

#ifndef I2C_OPCODES_H__
#define I2C_OPCODES_H__

#include <stdint.h>

/** i2c opcodes. */
typedef enum {
	/** Opcode for firmware version major */
	I2C_OP_FW_VER_MAJOR = 0x06,
	/** Opcode for firmware version minor */
	I2C_OP_FW_VER_MINOR = 0x07,
	/** Opcode for firmware version fix */
	I2C_OP_FW_VER_FIX   = 0x08,
	/** Opcode for who am I */
	I2C_OP_WHO_AM_I     = 0x09,
	// A, B, C, D, E, F
	/** Opcode for system state */
	I2C_OP_STATE        = 0x10,
	/** Opcode for system output */
	I2C_OP_CONN         = 0x11,
	/** Opcode for fuse status */
	I2C_OP_FUSE         = 0x12,
	/** Opcode for RMS current (MSB) */
	I2C_OP_CURRENT_MSB  = 0x13,
	/** Opcode for RMS current (LSB) */
	I2C_OP_CURRENT_LSB  = 0x14,
	/** Opcode for phase (MSB) */
	I2C_OP_PHASE_MSB    = 0x15,
	/** Opcode for phase (LSB) */
	I2C_OP_PHASE_LSB    = 0x16,
	/** Opcode for relay (set/get) */
	I2C_OP_RELAY        = 0x17,
	/** Opcode for reset the device */
	I2C_OP_RESET        = 0x18,
	/** Opcode for get current calibration (XMSB) */
	I2C_OP_CALIB_XMSB   = 0x19,
	/** Opcode for get current calibration (MSB) */
	I2C_OP_CALIB_MSB    = 0x1a,
	/** Opcode for get current calibration (LSB) */
	I2C_OP_CALIB_LSB    = 0x1b,
	/** Opcode for get current calibration (XLSB) */
	I2C_OP_CALIB_XLSB   = 0x1c,
	/** Opcode for set current calibration */
	I2C_OP_CALIB_SET    = 0x1d,
	/** Opcode for enable/disable measurements */
	I2C_OP_EN_MEASURE   = 0x1e,
	/** Opcode for read OM switches */
	I2C_OP_SW_READ      = 0x1f,
	/** Opcode for get SYNC counter MSB */
	I2C_OP_SYNC_C_MSB   = 0x20,
	/** Opcode for get SYNC counter LSB */
	I2C_OP_SYNC_C_LSB   = 0x21,
} i2c_op_t;

#endif /* I2C_OPCODES_H__ */
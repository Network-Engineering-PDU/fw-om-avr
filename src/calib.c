#include <math.h>

#include "calib.h"

#include "current.h"
#include "storage.h"
#include "log.h"

#define DEFAULT_CALIB 0.04

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static uint16_t zero_current = 0;

/** Function prototypes *******************************************************/
/** Callback definitions ******************************************************/
/** Function definitions ******************************************************/
/** Public functions **********************************************************/

err_t calib_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	LOG_INFO("Calibration value (x100): %d", (int)(calib_get() * 100));

	return SUCCESS;
}

float calib_get()
{
	storage_data_t data;
	storage_read(&data);

	if (data.calib == 0) {
		return DEFAULT_CALIB;
	}

	return data.calib;
}

void calib_set(uint8_t calib_current, uint16_t avg)
{
	if (calib_current == 0) {
		zero_current = avg;
		return;
	}
	if (zero_current == 0) {
		LOG_ERROR("Calibration zero value not set");
		return;
	}
	
	// Get calibration factor (/10.0 to get value in A)
	float cal_factor = (calib_current / 10.0) / ((float)(avg) - zero_current);
	cal_factor = fabs(cal_factor);
	LOG_INFO("OM calibrated -> avg: %d, zero: %d, calib: %d, cal_factor (x1000): %d", avg, zero_current, calib_current,
		(int)(cal_factor * 1000));
	zero_current = 0;
	// Store calibration factor
	storage_data_t data;
	storage_read(&data);
	data.calib = cal_factor;
	storage_write(&data);
}

void calib_set_k(float k)
{
	if (k == 0) {
		LOG_ERROR("Calibration constant can not be zero");
		return;
	}
	LOG_INFO("Calibtation value set: (x1000): %d", (int)(k * 1000));
	
	// Store calibration factor
	storage_data_t data;
	storage_read(&data);
	data.calib = k;
	storage_write(&data);
}
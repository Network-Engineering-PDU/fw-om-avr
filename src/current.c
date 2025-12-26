#include <avr/interrupt.h>

#include <math.h>

#include "log.h"
#include "current.h"
#include "timer.h"
#include "calib.h"
#include "filter.h"

#define N_SAMPLES    256
#define FS           2000  // in Hz // TODO: review
#define MEASURE_TIME 500   // in ms

#define N_CROSS 16
#define HYST    5

#define CURRENT_THRESHOLD 0.25 // A
#define FILTER_ENABLED 1

typedef enum {
	STATE_UP,
	STATE_UP_WAIT,
	STATE_DOWN,
	STATE_DOWN_WAIT,
} state_t;

/** Global variables **********************************************************/

static uint8_t flag_init = 0;
static uint8_t flag_done = 0;
static uint8_t flag_sync_wait = 0;
static uint8_t flag_calib_pending = 0;

static uint32_t time_init = 0;

static uint8_t sync_enabled = 1;

static uint16_t max = 0;
static uint16_t min = 0;
static uint16_t pk_pk = 0;
static uint16_t avg = 0;
static float rms = 0;
static float phase = 0;
static float freq  = 0;

static uint16_t samples[N_SAMPLES];
static uint16_t n_sample = 0;

static int n_cross;
static state_t state;

static float calib_val;
static uint8_t calib_current;

#if FILTER_ENABLED
static filter_t filter;
static uint16_t f_samples[N_SAMPLES];
#endif

static uint16_t sync_counter = 0;

/** Function prototypes *******************************************************/

/**
 * @brief Calculate the zero cross point between two samples. Assumes that the
 * two points are joined by a straight line.
 *
 * @param[in] x1 First sample.
 *
 * @param[in] x2 Second sample.
 *
 * @retval Result of the calculation (float).
 */
static float calc_avg_cross(uint16_t x1, uint16_t x2);

/**
 * @brief Calculates the frequency and total phase of a given signal.
 *
 * @param[in] in     Pointer to an array with the samples.
 *
 * @param[in] in_len Input samples buffer length.
 *
 * @param[out] freq  Pointer to the frequency value.
 *	
 * @param[out] phase Pointer to the total phase value.
 *
 * @param[in] avg    Average value of the signal.
 *
 * @retval           SUCCESS on success, an error code otherwise.
 */
static err_t calc_freq_phase(const uint16_t* in, uint16_t in_len, float* freq,
		float* phase, uint16_t avg);

/** Callback definitions ******************************************************/

/**
 * @brief Callback for ADC interrupt
 */
ISR(ADC0_RESRDY_vect)
{
	if (ADC0.INTFLAGS & ADC_RESRDY_bm) {
		ADC0.INTFLAGS = ADC_RESRDY_bm; // Clear interrupt flags
		uint16_t res = ADC0.RES;
		samples[n_sample++] = res;
		if (n_sample == N_SAMPLES) {
			timer_tcb1_stop();
			flag_done = 1;
			n_sample = 0;
			// LOG_DEBUG("Samples readed in %p", samples);
		}

	}
}

/** Function definitions ******************************************************/

static float calc_avg_cross(uint16_t x1, uint16_t x2)
{
	return (float)x1 / (float)(x1 - x2);
}

static err_t calc_freq_phase(const uint16_t* in, uint16_t in_len, float* freq,
		float* phase, uint16_t avg)
{
	float crosses[N_CROSS];
	for (int i = 0; i < N_CROSS; i++) {
		crosses[i] = 0;
	}
	n_cross = 0;

	state = STATE_DOWN_WAIT;
	for (int i = 0; i < in_len - 1; i++) {
		int16_t x1 = (int16_t)in[i] - avg;
		int16_t x2 = (int16_t)in[i + 1] - avg;

		if (n_cross >= N_CROSS) {
			break;
		}

		if (state == STATE_UP) {
			if (x2 < 0) {
				crosses[n_cross++] = (i + calc_avg_cross(x1, x2)) / FS;
				state = STATE_DOWN_WAIT;
			}
		} else if (state == STATE_UP_WAIT) {
			if (x1 > HYST) {
				state = STATE_UP;
			}
		} else if (state == STATE_DOWN) {
			if (x2 > 0) {
				crosses[n_cross++] = (i + calc_avg_cross(x1, x2)) / FS;
				state = STATE_UP_WAIT;
			}
		} else if (state == STATE_DOWN_WAIT) {
			if (x1 < -HYST) {
				state = STATE_DOWN;
			}
		}
	}

	if (n_cross % 2 == 0) { // n_cross even
		n_cross--;
	}

	if (n_cross < 3) {
		*phase = 0;
		return ERR_INVALD_DATA;
	}

	float sum = 0;
	for (int i = 0; i < n_cross - 1; i++) {
		sum += crosses[i + 1] - crosses[i];
	}

	float period = 2 * sum / (n_cross - 1);
	*freq = 1 / period;
	sum = 0;
	for (int i = 0; i < n_cross; i++) {
		sum += crosses[i] - (i * period / 2);
	}

	*phase = sum / n_cross / period * 360; // 0 - 360

	return SUCCESS;
}

/** Public functions **********************************************************/

err_t current_init()
{
	if (flag_init) {
		return ERR_INVALID_STATE;
	}
	flag_init = 1;

	cli();
	// PC3 is harcoded, sync in om_boardv1
	PORTC.PIN3CTRL |= (1 << PORT_PULLUPEN_bp);
	PORTC.PIN3CTRL |= (PORT_ISC_RISING_gc << PORT_ISC_gp);
	sei();

	// Configure TCB1

	calib_init();
	calib_val = calib_get();

	return SUCCESS;
}

err_t current_fire()
{
	if (!flag_init) {
		return ERR_INVALID_STATE;
	}

	// FSM cannot start measure if last measure was less than 3 secs ago
	if (time_init + MEASURE_TIME < millis()) {
		flag_sync_wait = 1;
		time_init = millis();
	}

	if (flag_done) {
		flag_done = 0;
		int c_len;
		uint16_t* c_samples;
#if FILTER_ENABLED
		filter_init(&filter);
		int f_len = 0;
		for (int i = 0; i < N_SAMPLES; i++) {
			int16_t sample = samples[i];
			err_t err = filter_new_sample(&filter, &sample);
			if (err == SUCCESS) {
				f_samples[f_len++] = sample;
			}
		}
		c_samples = f_samples;
		c_len = f_len;
#else
		c_samples = samples;
		c_len = N_SAMPLES;
#endif

		max = c_samples[0];
		min = c_samples[0];

		for (int i = 0; i < c_len; i++) {
			if (c_samples[i] > max) {
				max = c_samples[i];
			}
			if (c_samples[i] < min) {
				min = c_samples[i];
			}
		}

		pk_pk = max - min;

		float sum = 0;
		for (int i = 0; i < c_len; i++) {
			sum += c_samples[i];
		}
		avg = sum / c_len;

		float sum_square = 0;
		for (int i = 0; i < c_len; i++) {
			int aux = c_samples[i] - avg;
			sum_square += powf(aux, 2);
		}
		rms = sqrtf(sum_square / c_len);
		rms *= calib_val;

		calc_freq_phase(c_samples, c_len, &freq, &phase, avg);

		// Measured current lower than a threshold is ignored
		if (rms < CURRENT_THRESHOLD) {
			LOG_WARN("Current to low (rmsX100=%d), sending zeros", (int)(rms*100));
			rms = 0;
			freq = 0;
			phase = 0;
		}

		if (flag_calib_pending) {
			flag_calib_pending = 0;
			calib_set(calib_current, avg);
			calib_val = calib_get();
		}

		sync_counter++;
		LOG_DEBUG("SYNC counter: %d", sync_counter);

#if 0
		printf("######### SYNC counter = %d\r\n", sync_counter);
		for (int i = 0; i < c_len; i++) {
			printf("%d,%d\r\n", samples[i], c_samples[i]);
		}
		printf("********* SYNC counter = %d\r\n", sync_counter);
#endif

		LOG_DEBUG("Max: %u, min: %u, pkpk: %u, avg: %u", current_get_max(),
				current_get_min(), current_get_pk_pk(), current_get_avg());
		LOG_INFO("RMS (x100): %u, freq (x100): %u, phase (x100): %u",
				current_get_rms(), current_get_freq(), current_get_phase());
		printf("\r\n");
	}

	return SUCCESS;
}

uint16_t current_get_max()
{
	return max;
}

uint16_t current_get_min()
{
	return min;
}

uint16_t current_get_pk_pk()
{
	return pk_pk;
}
uint16_t current_get_avg()
{
	return avg;
}

uint16_t current_get_rms()
{
	return (uint16_t)(rms * 100);
}

uint16_t current_get_freq()
{
	return (uint16_t)(freq * 100);
}

uint16_t current_get_phase()
{
	return (uint16_t)(phase * 100);
}

void current_get_metrics(current_metrics_t* metrics)
{
	metrics->sync_counter = sync_counter;
	metrics->rms = current_get_rms();
	metrics->phase = current_get_phase();
}

void current_enable_sync()
{
	sync_enabled = 1;
}

void current_disable_sync()
{
	sync_enabled = 0;
}

void current_set_sync()
{
	if (sync_enabled) {
		if (flag_sync_wait) {
			flag_sync_wait = 0;
			timer_tcb1_start();
		}
	}
}

void current_set_calib_pending(uint8_t l_calib_current)
{
	current_set_sync();
	calib_current = l_calib_current;
	flag_calib_pending = 1;
}
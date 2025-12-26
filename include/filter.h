#ifndef FILTER_H__
#define FILTER_H__

#include "app_utils.h"

#define MEDIAN_SIZE 7

#define FILTER_LEN (MEDIAN_SIZE)

typedef struct filter_t {
	int16_t filter_mem_median[MEDIAN_SIZE];
	uint16_t counter;
} filter_t;

#define filter_reset filter_init

err_t filter_init(filter_t* self);

err_t filter_new_sample(filter_t* self, int16_t* sample);

#endif /* FILTER_H__ */

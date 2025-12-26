#include <string.h>
#include <math.h>

#include "filter.h"

#define WIRTH_MEDIAN(a,n) kth_smallest(a,n,(((n)&1)?((n)/2):(((n)/2)-1)))
#define ELEM_SWAP(a,b) { register int16_t t=(a);(a)=(b);(b)=t; }

/* Global variables ***********************************************************/
/* Function prototypes ********************************************************/

/**
 * @brief Returns the kth smallest element of the input array
 *
 * @param[in] a Input array
 *
 * @param[in] n Input array length
 *
 * @param[in] k Index of the smallest element of the input array
 *
 * @retval Kth smallest element of the input array (int16_t).
 */
static int16_t kth_smallest(int16_t* a, uint16_t n, uint16_t k);

/* Callbacks ******************************************************************/
/* Function definitions *******************************************************/

static int16_t kth_smallest(int16_t* a, uint16_t n, uint16_t k)
{
	uint64_t i, j;
	int16_t x;
	uint64_t l = 0;
	uint64_t m = n - 1;

	while (l < m) {
		x = a[k];
		i = l;
		j = m;
		do {
			while (a[i] < x) {
				i++;
			}
			while (x < a[j]) {
				j--;
			}
			if (i <= j) {
				ELEM_SWAP(a[i], a[j]);
				i++;
				j--;
			}
		} while (i <= j);
		if (j < k) {
			l = i;
		}
		if (k < i) {
			m = j ;
		}
	}
	return a[k];
}

/* Public functions ***********************************************************/

err_t filter_init(filter_t* self)
{
	self->counter = 0;

	return SUCCESS;
}

err_t filter_new_sample(filter_t* self, int16_t* sample)
{
	self->filter_mem_median[self->counter % MEDIAN_SIZE] = *sample;
	self->counter++;

	if (self->counter < MEDIAN_SIZE) {
		return ERR_INVALID_STATE;
	}

	int16_t a[MEDIAN_SIZE];
	memcpy(a, self->filter_mem_median, MEDIAN_SIZE * 2);

	int16_t sample_aux = WIRTH_MEDIAN(a, MEDIAN_SIZE);

	*sample = sample_aux;

	return SUCCESS;
}
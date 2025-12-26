#ifndef __EVSYS_H
#define __EVSYS_H

#include "app_utils.h"

/**
 * @brief Initialize the EVSYS module
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module alredy init.
 */
err_t evsys_init();

/**
 * @brief Connects timer TCB1 event with an ADC0 trigger
 *
 * @retval SUCCESS on success.
 * @retval INVALID_STATE if module is not init.
 */
err_t evsys_tcb1_adc0();

#endif // __EVSYS_H

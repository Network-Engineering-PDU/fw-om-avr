/**
 * @file config.h
 *
 * @brief Config header
 *
 * @version v0.0.0
 *
 */

#ifndef __CONFIG_H
#define __CONFIG_H

#include "boards.h"

#if defined (EXT_CLK_24M)
// #define F_CPU (4000000UL)
#define F_CPU (24000000UL)
#elif defined (EXT_CLK_16M)
#define F_CPU (16000000UL)
#else
#error "Clock source not defined"
#endif

#define UART_BAUDRATE 115200

// Necessary for avr/eeprom.h
#define NVM_STATUS NVMCTRL_STATUS
#define NVM_NVMBUSY_bp NVMCTRL_EEBUSY_bp

#endif // __CONFIG_H
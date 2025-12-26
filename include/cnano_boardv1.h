/**
 * @file cnano_boardv1.h
 *
 * @brief Board definition for Microchip Curiosity Nano Evaluation Kit v1
 *
 * @version v0.0.0
 */

#ifndef __CNANO_BOARD1_H
#define __CNANO_BOARD1_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gpio.h"

#define BOARD_ID   1

/** GENERIC **/
#define PIN_SDA  PA2
#define PIN_SCL  PA3

/** UART **/
#define PIN_TX   PD4
#define PIN_RX   PD6

/** BUTTONS **/
#define BUTTONS_NUMBER        1
#define BTN_0                 PF6
#define BUTTONS_LIST          {BTN_0}
#define BUTTONS_ACTIVE_STATE  0

/** LEDS **/
#define LEDS_NUMBER           1
#define LED_0                 PF5
#define LEDS_LIST             {LED_0}
#define LEDS_ACTIVE_STATE     0

// TODO: F_CPU depends on clock
/** Clock **/
#define EXT_CLK_24M

#ifdef __cplusplus
}
#endif

#endif // __CNANO_BOARD1_H

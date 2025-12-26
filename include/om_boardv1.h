/**
 * @file cnano_boardv1.h
 *
 * @brief Board definition for Microchip Curiosity Nano Evaluation Kit v1
 *
 * @version v0.0.0
 */

#ifndef __OM_BOARD1_H
#define __OM_BOARD1_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gpio.h"

#define BOARD_ID   2

/** GENERIC **/
#define PIN_SDA  PA2
#define PIN_SCL  PA3

/** UART **/
#define PIN_TX   PD6
#define PIN_RX   PD7

/** BUTTONS **/
#define BUTTONS_NUMBER        1
#define BTN_0                 PF6
#define BUTTONS_LIST          {BTN_0}
#define BUTTONS_ACTIVE_STATE  0

/** SWITCHES **/
#define SW0             PA6
#define SW1             PA5
#define SW2             PA4

#define SW3             PD1
#define SW4             PD2
#define SW5             PD3
#define SW6             PD4

#define SW_INPUT_NUMBER  3
#define SW_INPUT_LIST    {SW0, SW1, SW2}
#define SW_OUTPUT_NUMBER 4
#define SW_OUTPUT_LIST   {SW3, SW4, SW5, SW6}
#define SW_ACTIVE_STATE  1

/** SWITCHES **/
#define PIN_MLX             PA7
#define PIN_VOLTAGE_OUT     PC2
#define PIN_SYNC            PC3
#define PIN_REF             PD7

/** RELAY **/
#define PIN_RELAY_SET       PC1
#define PIN_RELAY_RESET     PC0

/** LEDS **/
#define LEDS_NUMBER           2
#define LED_R                 PD6
#define LED_G                 PD5
#define LEDS_LIST             {LED_R, LED_G}
#define LEDS_ACTIVE_STATE     0

// TODO: F_CPU depends on clock
/** Clock **/
#define EXT_CLK_16M

#ifdef __cplusplus
}
#endif

#endif // __OM_BOARD1_H

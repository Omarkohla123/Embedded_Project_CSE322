/******************************************************************************
 * File: led.h
 * Module: Red and blue LEDs
 ******************************************************************************/

#ifndef LED_H_
#define LED_H_

#include <stdint.h>
#include "dio.h"

/* ---------- PIN CONFIGURATION ---------- */
#define LED_RED_PORT        PORTE
#define LED_RED_PIN         PIN4            /* PE4 */
#define LED_BLUE_PORT       PORTE
#define LED_BLUE_PIN        PIN5            /* PE5 */
#define LED_ACTIVE_LEVEL    HIGH            /* pin -> 330 ohm -> LED -> GND */

#define LED_RED             0
#define LED_BLUE            1

void Led_Init(void);                        /* both LEDs OFF */
void Led_Set(uint8_t led, uint8_t on);      /* on = 1 / 0    */
void Led_Toggle(uint8_t led);

#endif /* LED_H_ */

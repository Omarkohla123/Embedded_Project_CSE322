/******************************************************************************
 * File: led.c
 * Module: Red and blue LEDs
 ******************************************************************************/

#include "led.h"

static uint8_t Port(uint8_t led) { return (led == LED_RED) ? LED_RED_PORT : LED_BLUE_PORT; }
static uint8_t Pin(uint8_t led)  { return (led == LED_RED) ? LED_RED_PIN  : LED_BLUE_PIN;  }

void Led_Init(void)
{
    DIO_Init(LED_RED_PORT, LED_RED_PIN, OUTPUT);
    DIO_Init(LED_BLUE_PORT, LED_BLUE_PIN, OUTPUT);
    Led_Set(LED_RED, 0);
    Led_Set(LED_BLUE, 0);
}

void Led_Set(uint8_t led, uint8_t on)
{
    DIO_WritePin(Port(led), Pin(led), on ? LED_ACTIVE_LEVEL : !LED_ACTIVE_LEVEL);
}

void Led_Toggle(uint8_t led)
{
    DIO_TogglePin(Port(led), Pin(led));
}

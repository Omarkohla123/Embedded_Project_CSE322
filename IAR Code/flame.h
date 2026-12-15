/******************************************************************************
 * File: flame.h
 * Module: IR flame sensor (digital output DO)
 ******************************************************************************/

#ifndef FLAME_H_
#define FLAME_H_

#include <stdint.h>
#include "dio.h"

/* ---------- PIN CONFIGURATION ---------- */
#define FLAME_PORT          PORTA
#define FLAME_PIN           PIN5            /* PA5 <- DO (VCC 3.3 V, GND) */

/* ---------- SENSOR CONFIGURATION ---------- */
#define FLAME_ACTIVE_LEVEL  LOW             /* most LM393 modules: LOW = flame */
#define FLAME_CONFIRM_MS    50U             /* ignore shorter glitches         */

void Flame_Init(void);

/* Returns 1 when the sensor has seen flame for FLAME_CONFIRM_MS */
uint8_t Flame_Update(uint32_t nowMs);

#endif /* FLAME_H_ */

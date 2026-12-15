/******************************************************************************
 * File: buzzer.h
 * Module: Buzzer (active or passive)
 ******************************************************************************/

#ifndef BUZZER_H_
#define BUZZER_H_

#include <stdint.h>
#include "dio.h"

/* ---------- PIN CONFIGURATION ---------- */
#define BUZZER_PORT         PORTB
#define BUZZER_PIN          PIN4            /* PB4 (also M0PWM2) */

/* ---------- BUZZER CONFIGURATION ---------- */
#define BUZZER_TYPE_ACTIVE  0               /* beeps when powered          */
#define BUZZER_TYPE_PASSIVE 1               /* needs a tone: PWM on PB4    */
#define BUZZER_TYPE         BUZZER_TYPE_ACTIVE

#define BUZZER_ACTIVE_LEVEL HIGH            /* active type: LOW for low-trigger modules */
#define BUZZER_STEP_MS      250U            /* beep / siren step           */
#define BUZZER_HIGH_LOAD    8000U           /* passive: 16 MHz / 2 kHz     */
#define BUZZER_LOW_LOAD     16000U          /* passive: 16 MHz / 1 kHz     */

void Buzzer_Init(void);
void Buzzer_Start(uint32_t nowMs);
void Buzzer_Update(uint32_t nowMs);         /* call often while sounding */
void Buzzer_Stop(void);

#endif /* BUZZER_H_ */

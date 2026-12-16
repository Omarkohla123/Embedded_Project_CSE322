/******************************************************************************
 * File: ldr.h
 * Module: LDR HAL (light sensor module, analog output AO)
 * Description: AO on PE2 (AIN1). Uses ADC0 sequencer 2, so it does not
 *              disturb the LM35 on sequencer 3 (adc.c is not changed).
 ******************************************************************************/

#ifndef LDR_H_
#define LDR_H_

#include <stdint.h>

/* ---------- PIN CONFIGURATION ---------- */
#define LDR_PIN_BIT         (1U << 2)       /* PE2 */
#define LDR_ADC_CHANNEL     1U              /* PE2 = AIN1 */
#define LDR_SAMPLES         16U             /* readings averaged */

/* ---------- THRESHOLDS (replace with your test results) ---------- */
#define LDR_DARK_IS_HIGH    1      /* 1: voltage RISES in the dark, 0: it FALLS */
#define LDR_DARK_RAW        2500    /* at this level it becomes "dark"  (0..4095) */
#define LDR_LIGHT_RAW       2000    /* at this level it becomes "light" (0..4095) */
/* DARK_IS_HIGH = 1 needs DARK_RAW > LIGHT_RAW.  DARK_IS_HIGH = 0 needs DARK_RAW < LIGHT_RAW. */

#if LDR_DARK_IS_HIGH && (LDR_DARK_RAW <= LDR_LIGHT_RAW)
#error "LDR: with DARK_IS_HIGH = 1, LDR_DARK_RAW must be larger than LDR_LIGHT_RAW"
#endif
#if !LDR_DARK_IS_HIGH && (LDR_DARK_RAW >= LDR_LIGHT_RAW)
#error "LDR: with DARK_IS_HIGH = 0, LDR_DARK_RAW must be smaller than LDR_LIGHT_RAW"
#endif

void LDR_Init(void);

/* Averaged reading, 0..4095 */
uint16_t LDR_ReadRaw(void);

/* 1 = dark, 0 = light. Two thresholds, so it does not flicker in between */
uint8_t LDR_IsDark(void);

#endif /* LDR_H_ */

/******************************************************************************
 * File: fire.h
 * Module: Fire alarm logic
 ******************************************************************************/

#ifndef FIRE_H_
#define FIRE_H_

#include <stdint.h>

#define FIRE_BLINK_MS       250U        /* red LED toggle period                  */
#define FIRE_REARM_MS       10000U      /* quiet time after "Evacuated". If the
                                           flame is still there, alarm again      */

void Fire_Init(void);                   /* normal state: blue ON */

/* Call every loop. Returns 1 only at the moment a new alarm starts */
uint8_t Fire_Update(uint32_t nowMs);

/* "Evacuated" pressed: red and buzzer OFF, blue ON */
void Fire_Evacuate(uint32_t nowMs);

uint8_t Fire_IsActive(void);

#endif /* FIRE_H_ */

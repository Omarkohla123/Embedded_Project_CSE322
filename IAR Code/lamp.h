/******************************************************************************
 * File: lamp.h
 * Module: Lamp modes (OFF / ON / AUTO)
 * Description: AUTO follows the LDR: dark -> lamp ON, light -> lamp OFF.
 *              Modes come from PuTTY keys or from the phone (LAMP:1, LAMP:0,
 *              LAMP:AUTO).
 ******************************************************************************/

#ifndef LAMP_H_
#define LAMP_H_

#include <stdint.h>

#define LAMP_MODE_OFF       0
#define LAMP_MODE_ON        1
#define LAMP_MODE_AUTO      2

void Lamp_Init(void);                       /* lamp OFF, mode OFF */
void Lamp_SetMode(uint8_t mode);
uint8_t Lamp_GetMode(void);
const char *Lamp_ModeName(void);            /* "OFF", "ON" or "AUTO" */

/* Call once per second: in AUTO mode it switches the lamp from the LDR */
void Lamp_Update(void);

/* Handles "LAMP:1", "LAMP:0", "LAMP:AUTO". Returns 1 if the line was one of them */
uint8_t Lamp_HandleLine(const char *line);

#endif /* LAMP_H_ */

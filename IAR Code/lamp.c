/******************************************************************************
 * File: lamp.c
 * Module: Lamp modes (OFF / ON / AUTO)
 ******************************************************************************/

#include "lamp.h"
#include "relay.h"
#include "ldr.h"
#include <string.h>

static uint8_t mode = LAMP_MODE_OFF;

void Lamp_Init(void)
{
    mode = LAMP_MODE_OFF;
    Relay_Set(RELAY_LAMP, RELAY_OFF);
}

void Lamp_Update(void)
{
    uint8_t wanted;

    if (mode != LAMP_MODE_AUTO)
    {
        return;
    }
    wanted = LDR_IsDark() ? RELAY_ON : RELAY_OFF;
    if (wanted != Relay_Get(RELAY_LAMP))
    {
        Relay_Set(RELAY_LAMP, wanted);
    }
}

void Lamp_SetMode(uint8_t newMode)
{
    mode = newMode;
    if (mode == LAMP_MODE_ON)
    {
        Relay_Set(RELAY_LAMP, RELAY_ON);
    }
    else if (mode == LAMP_MODE_OFF)
    {
        Relay_Set(RELAY_LAMP, RELAY_OFF);
    }
    else
    {
        Lamp_Update();                      /* AUTO: decide right away */
    }
}

uint8_t Lamp_GetMode(void)
{
    return mode;
}

const char *Lamp_ModeName(void)
{
    if (mode == LAMP_MODE_ON)  return "ON";
    if (mode == LAMP_MODE_OFF) return "OFF";
    return "AUTO";
}

uint8_t Lamp_HandleLine(const char *line)
{
    if (strcmp(line, "LAMP:1") == 0)         Lamp_SetMode(LAMP_MODE_ON);
    else if (strcmp(line, "LAMP:0") == 0)    Lamp_SetMode(LAMP_MODE_OFF);
    else if (strcmp(line, "LAMP:AUTO") == 0) Lamp_SetMode(LAMP_MODE_AUTO);
    else                                     return 0;
    return 1;
}

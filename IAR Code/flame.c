/******************************************************************************
 * File: flame.c
 * Module: IR flame sensor
 ******************************************************************************/

#include "flame.h"

static uint32_t sinceMs;
static uint8_t seen = 0;

void Flame_Init(void)
{
    DIO_Init(FLAME_PORT, FLAME_PIN, INPUT);
    /* Pull towards "no flame" so a loose wire does not raise the alarm */
    if (FLAME_ACTIVE_LEVEL == LOW)
    {
        DIO_SetPUR(FLAME_PORT, FLAME_PIN, ENABLE);
    }
    else
    {
        DIO_SetPDR(FLAME_PORT, FLAME_PIN, ENABLE);
    }
    seen = 0;
}

uint8_t Flame_Update(uint32_t nowMs)
{
    if (DIO_ReadPin(FLAME_PORT, FLAME_PIN) != FLAME_ACTIVE_LEVEL)
    {
        seen = 0;
        return 0;
    }
    if (!seen)
    {
        seen = 1;
        sinceMs = nowMs;
    }
    return ((nowMs - sinceMs) >= FLAME_CONFIRM_MS) ? 1 : 0;
}

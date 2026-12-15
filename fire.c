/******************************************************************************
 * File: fire.c
 * Module: Fire alarm logic (latched until Evacuated)
 ******************************************************************************/

#include "fire.h"
#include "flame.h"
#include "led.h"
#include "buzzer.h"

static uint8_t active;
static uint8_t holding;                 /* 1 = inside the re-arm delay */
static uint32_t blinkMs;
static uint32_t evacuatedMs;

void Fire_Init(void)
{
    active = 0;
    holding = 0;
    Led_Set(LED_RED, 0);
    Led_Set(LED_BLUE, 1);
    Buzzer_Stop();
}

uint8_t Fire_Update(uint32_t nowMs)
{
    uint8_t flame = Flame_Update(nowMs);

    if (active)                         /* stays on even if the flame goes */
    {
        if ((nowMs - blinkMs) >= FIRE_BLINK_MS)
        {
            blinkMs = nowMs;
            Led_Toggle(LED_RED);
        }
        Buzzer_Update(nowMs);
        return 0;
    }

    if (holding && (nowMs - evacuatedMs) < FIRE_REARM_MS)
    {
        return 0;
    }
    holding = 0;

    if (!flame)
    {
        return 0;
    }

    active = 1;
    blinkMs = nowMs;
    Led_Set(LED_BLUE, 0);
    Led_Set(LED_RED, 1);
    Buzzer_Start(nowMs);
    return 1;
}

void Fire_Evacuate(uint32_t nowMs)
{
    if (active)
    {
        Fire_Init();
        holding = 1;
        evacuatedMs = nowMs;
    }
}

uint8_t Fire_IsActive(void)
{
    return active;
}

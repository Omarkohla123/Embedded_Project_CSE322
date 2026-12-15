/******************************************************************************
 * File: buzzer.c
 * Module: Buzzer (active: beeps, passive: two-tone siren)
 ******************************************************************************/

#include "buzzer.h"
#include "tm4c123gh6pm.h"

static uint32_t startMs;
static uint8_t sounding = 0;
static uint8_t phase;

#if BUZZER_TYPE == BUZZER_TYPE_PASSIVE

/* M0PWM2 = PWM module 0, generator 1, output A, on PB4 */
static void Output(uint8_t step)
{
    uint32_t load = (step == 0) ? BUZZER_HIGH_LOAD : BUZZER_LOW_LOAD;
    PWM0_1_LOAD_R = load - 1;
    PWM0_1_CMPA_R = load / 2;               /* 50 % duty */
    PWM0_ENABLE_R |= 0x04;
}

static void Silence(void)
{
    PWM0_ENABLE_R &= ~0x04;
}

void Buzzer_Init(void)
{
    SYSCTL_RCGCPWM_R  |= 0x01;
    SYSCTL_RCGCGPIO_R |= 0x02;
    while ((SYSCTL_PRPWM_R & 0x01) == 0);
    while ((SYSCTL_PRGPIO_R & 0x02) == 0);

    GPIO_PORTB_AFSEL_R |= (1U << BUZZER_PIN);
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & ~0x000F0000U) | 0x00040000U;
    GPIO_PORTB_DEN_R |= (1U << BUZZER_PIN);

    PWM0_1_CTL_R = 0;
    PWM0_1_GENA_R = 0x8C;                   /* high at load, low at CMPA */
    PWM0_1_CTL_R = 1;
    Silence();
}

#else   /* active buzzer */

static void Output(uint8_t step)
{
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN,
                 (step == 0) ? BUZZER_ACTIVE_LEVEL : !BUZZER_ACTIVE_LEVEL);
}

static void Silence(void)
{
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, !BUZZER_ACTIVE_LEVEL);
}

void Buzzer_Init(void)
{
    DIO_Init(BUZZER_PORT, BUZZER_PIN, OUTPUT);
    Silence();
}

#endif

void Buzzer_Start(uint32_t nowMs)
{
    startMs = nowMs;
    sounding = 1;
    phase = 0;
    Output(phase);
}

void Buzzer_Update(uint32_t nowMs)
{
    uint8_t step = (uint8_t)(((nowMs - startMs) / BUZZER_STEP_MS) & 1U);

    if (sounding && step != phase)
    {
        phase = step;
        Output(phase);
    }
}

void Buzzer_Stop(void)
{
    sounding = 0;
    Silence();
}

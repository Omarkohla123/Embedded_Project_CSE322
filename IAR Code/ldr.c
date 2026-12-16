/******************************************************************************
 * File: ldr.c
 * Module: LDR HAL
 ******************************************************************************/

#include "ldr.h"
#include "tm4c123gh6pm.h"

static uint8_t dark = 0;

void LDR_Init(void)
{
    volatile uint32_t delay;

    SYSCTL_RCGCADC_R  |= 0x01;                  /* ADC0 clock   */
    SYSCTL_RCGCGPIO_R |= 0x10;                  /* PORTE clock  */
    delay = SYSCTL_RCGCGPIO_R;
    (void)delay;

    GPIO_PORTE_DIR_R   &= ~LDR_PIN_BIT;         /* PE2 analog input */
    GPIO_PORTE_AFSEL_R |= LDR_PIN_BIT;
    GPIO_PORTE_DEN_R   &= ~LDR_PIN_BIT;
    GPIO_PORTE_AMSEL_R |= LDR_PIN_BIT;

    ADC0_ACTSS_R  &= ~0x04;                     /* sequencer 2 off during setup */
    ADC0_EMUX_R   &= ~0x0F00;                   /* software trigger for SS2 */
    ADC0_SSMUX2_R  = LDR_ADC_CHANNEL;
    ADC0_SSCTL2_R  = 0x06;                      /* END0 and IE0 */
    ADC0_ACTSS_R  |= 0x04;
}

uint16_t LDR_ReadRaw(void)
{
    uint32_t sum = 0;
    uint8_t i;

    for (i = 0; i < LDR_SAMPLES; i++)
    {
        ADC0_PSSI_R = 0x04;                     /* start SS2 */
        while ((ADC0_RIS_R & 0x04) == 0);
        sum += ADC0_SSFIFO2_R & 0xFFF;
        ADC0_ISC_R = 0x04;
    }
    return (uint16_t)(sum / LDR_SAMPLES);
}

uint8_t LDR_IsDark(void)
{
    uint16_t raw = LDR_ReadRaw();

#if LDR_DARK_IS_HIGH
    if (raw >= LDR_DARK_RAW)        dark = 1;
    else if (raw <= LDR_LIGHT_RAW)  dark = 0;
#else
    if (raw <= LDR_DARK_RAW)        dark = 1;
    else if (raw >= LDR_LIGHT_RAW)  dark = 0;
#endif
    return dark;
}

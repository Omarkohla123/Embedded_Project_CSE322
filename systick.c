#include "systick.h"
#include "tm4c123gh6pm.h"

static volatile uint32_t msTicks = 0;      /* counts milliseconds          */
static volatile uint8_t secondFlag = 0;    /* set by the ISR every 1000 ms */

void SysTick_Init(void)
{
    NVIC_ST_CTRL_R = 0;                         /* Disable during setup */
    NVIC_ST_RELOAD_R = SYSTICK_RELOAD_1MS - 1;  /* 1 ms period          */
    NVIC_ST_CURRENT_R = 0;                      /* Clear current value  */
    NVIC_ST_CTRL_R = 0x07;                      /* Enable + interrupt   */
}

void SystickHandler(void)
{
    msTicks++;
    if ((msTicks % 1000) == 0)
    {
        secondFlag = 1;
    }
}

uint32_t Millis(void)
{
    return msTicks;
}

uint8_t SysTick_SecondElapsed(void)
{
    if (secondFlag)
    {
        secondFlag = 0;
        return 1;
    }
    return 0;
}
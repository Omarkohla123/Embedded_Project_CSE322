/******************************************************************************
 * File: uart0.c
 * Module: UART0 debug port
 ******************************************************************************/

#include "uart0.h"
#include "tm4c123gh6pm.h"

void UART0_Init(void)
{
    volatile uint32_t delay;

    SYSCTL_RCGCUART_R |= 0x01;                  /* UART0 clock  */
    SYSCTL_RCGCGPIO_R |= 0x01;                  /* PORTA clock  */
    delay = SYSCTL_RCGCGPIO_R;
    (void)delay;

    UART0_CTL_R &= ~0x01;                       /* disable during setup */
    UART0_IBRD_R = UART0_IBRD;
    UART0_FBRD_R = UART0_FBRD;
    UART0_LCRH_R = 0x70;                        /* 8 bits, no parity, 1 stop, FIFO */
    UART0_CTL_R  = 0x301;                       /* UART, Tx and Rx enabled */

    GPIO_PORTA_AFSEL_R |= (UART0_RX_BIT | UART0_TX_BIT);
    GPIO_PORTA_PCTL_R   = (GPIO_PORTA_PCTL_R & ~UART0_PCTL_MASK) | UART0_PCTL_VALUE;
    GPIO_PORTA_DEN_R   |= (UART0_RX_BIT | UART0_TX_BIT);
}

void UART0_SendChar(char c)
{
    while ((UART0_FR_R & 0x20) != 0);           /* wait while Tx FIFO is full */
    UART0_DR_R = (uint32_t)c;
}

void UART0_SendString(const char *text)
{
    while (*text != '\0')
    {
        UART0_SendChar(*text++);
    }
}

uint8_t UART0_ReadChar(char *c)
{
    if ((UART0_FR_R & 0x10) != 0)               /* Rx FIFO empty */
    {
        return 0;
    }
    *c = (char)(UART0_DR_R & 0xFF);
    return 1;
}
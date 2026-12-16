/******************************************************************************
 * File: uart0.h
 * Module: UART0 debug port (LaunchPad USB virtual COM port)
 * Description: Prints debug text to PuTTY through the USB cable.
 ******************************************************************************/

#ifndef UART0_H_
#define UART0_H_

#include <stdint.h>

/* ---------- PIN CONFIGURATION (fixed by the UART0 hardware) ---------- */
#define UART0_RX_BIT        (1U << 0)       /* PA0 = U0Rx */
#define UART0_TX_BIT        (1U << 1)       /* PA1 = U0Tx */
#define UART0_PCTL_MASK     0x000000FFU
#define UART0_PCTL_VALUE    0x00000011U     /* function 1 = UART0 */

/* ---------- BAUD RATE: 115200, 8N1, 16 MHz clock ---------- */
#define UART0_IBRD          8U              /* 16 MHz / (16 * 115200) = 8.68 */
#define UART0_FBRD          44U             /* 0.68 * 64 + 0.5 */

void UART0_Init(void);
void UART0_SendChar(char c);
void UART0_SendString(const char *text);

/* Non-blocking read: returns 1 and stores the key if one was typed in PuTTY */
uint8_t UART0_ReadChar(char *c);

#endif /* UART0_H_ */
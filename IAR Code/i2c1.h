/******************************************************************************
 * File: i2c1.h
 * Module: I2C1 master (PA6 = SCL, PA7 = SDA)
 ******************************************************************************/

#ifndef I2C1_H_
#define I2C1_H_

#include <stdint.h>

/* ---------- PIN CONFIGURATION (I2C1 is only available on PA6/PA7) ---------- */
#define I2C1_SCL_BIT        (1U << 6)       /* PA6 */
#define I2C1_SDA_BIT        (1U << 7)       /* PA7 */
#define I2C1_PCTL_MASK      0xFF000000U     /* PMC6 and PMC7 */
#define I2C1_PCTL_VALUE     0x33000000U     /* function 3 = I2C1 */

/* ---------- BUS CONFIGURATION ---------- */
#define I2C1_TPR_100KHZ     7U              /* 16 MHz / (20 * 100 kHz) - 1 */
#define I2C1_TIMEOUT        20000U          /* polls before giving up      */

void I2C1_Init(void);

/* Writes one byte to a 7-bit address. Returns 1 on success, 0 on NACK/timeout */
uint8_t I2C1_WriteByte(uint8_t address, uint8_t data);

#endif /* I2C1_H_ */

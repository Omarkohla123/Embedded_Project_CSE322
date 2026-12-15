/******************************************************************************
 * File: i2c1.c
 * Module: I2C1 master
 ******************************************************************************/

#include "i2c1.h"
#include "tm4c123gh6pm.h"

#define MCS_BUSY            0x01U
#define MCS_ERROR           0x02U
#define MCS_START_RUN_STOP  0x07U

void I2C1_Init(void)
{
    SYSCTL_RCGCI2C_R  |= 0x02;                  /* I2C1 clock   */
    SYSCTL_RCGCGPIO_R |= 0x01;                  /* PORTA clock  */
    while ((SYSCTL_PRI2C_R & 0x02) == 0);
    while ((SYSCTL_PRGPIO_R & 0x01) == 0);

    GPIO_PORTA_AFSEL_R |= (I2C1_SCL_BIT | I2C1_SDA_BIT);
    GPIO_PORTA_ODR_R   |= I2C1_SDA_BIT;         /* only SDA is open drain */
    GPIO_PORTA_DEN_R   |= (I2C1_SCL_BIT | I2C1_SDA_BIT);
    GPIO_PORTA_PCTL_R   = (GPIO_PORTA_PCTL_R & ~I2C1_PCTL_MASK) | I2C1_PCTL_VALUE;

    I2C1_MCR_R  = 0x10;                         /* master mode */
    I2C1_MTPR_R = I2C1_TPR_100KHZ;
}

uint8_t I2C1_WriteByte(uint8_t address, uint8_t data)
{
    volatile uint32_t settle;
    uint32_t timeout = I2C1_TIMEOUT;

    I2C1_MSA_R = (uint32_t)address << 1;        /* R/W = 0 (write) */
    I2C1_MDR_R = data;
    I2C1_MCS_R = MCS_START_RUN_STOP;

    for (settle = 0; settle < 4; settle++);     /* BUSY needs a few cycles */
    while ((I2C1_MCS_R & MCS_BUSY) != 0)
    {
        if (--timeout == 0)                     /* never hang the fire alarm */
        {
            return 0;
        }
    }
    return ((I2C1_MCS_R & MCS_ERROR) == 0) ? 1 : 0;
}

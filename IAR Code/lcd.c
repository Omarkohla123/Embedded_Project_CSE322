/******************************************************************************
 * File: lcd.c
 * Module: 16x2 LCD, 4-bit mode over I2C
 ******************************************************************************/

#include "lcd.h"

static uint8_t address = LCD_I2C_ADDR;
static uint8_t present = 0;             /* 0 = no LCD answered: skip writes */

/* Busy-wait at 16 MHz; running slightly long is harmless */
static void DelayMs(uint32_t ms)
{
    volatile uint32_t i;
    while (ms--)
    {
        for (i = 0; i < 4000; i++);
    }
}

static void Expander(uint8_t data)
{
    if (present && !I2C1_WriteByte(address, (uint8_t)(data | LCD_BACKLIGHT)))
    {
        present = 0;
    }
}

/* Puts the upper 4 bits on D4..D7 and pulses E */
static void Nibble(uint8_t value, uint8_t rs)
{
    uint8_t data = (uint8_t)((value & 0xF0) | rs);
    Expander((uint8_t)(data | LCD_ENABLE_BIT));
    Expander(data);
}

static void Byte(uint8_t value, uint8_t rs)
{
    Nibble(value, rs);
    Nibble((uint8_t)(value << 4), rs);
}

void LCD_Init(void)
{
    uint8_t i;

    I2C1_Init();
    DelayMs(50);                        /* LCD power-up time */

    address = LCD_I2C_ADDR;
    present = I2C1_WriteByte(address, LCD_BACKLIGHT);
    if (!present)
    {
        address = LCD_I2C_ADDR_ALT;
        present = I2C1_WriteByte(address, LCD_BACKLIGHT);
    }

    for (i = 0; i < 3; i++)                     /* HD44780 reset sequence */
    {
        Nibble(0x30, 0);
        DelayMs(5);
    }
    Nibble(0x20, 0);                            /* 4-bit mode          */
    Byte(0x28, 0);                              /* 2 lines, 5x8 font   */
    Byte(0x0C, 0);                              /* display on          */
    Byte(0x06, 0);                              /* cursor moves right  */
    Byte(0x01, 0);                              /* clear               */
    DelayMs(2);
}

void LCD_PrintLine(uint8_t row, const char *text)
{
    uint8_t i;

    Byte((row == 0) ? 0x80 : 0xC0, 0);          /* start of the row */
    for (i = 0; i < LCD_COLUMNS; i++)
    {
        Byte((uint8_t)((*text != '\0') ? *text++ : ' '), LCD_RS);
    }
}

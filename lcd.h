/******************************************************************************
 * File: lcd.h
 * Module: 16x2 LCD with PCF8574 I2C backpack
 ******************************************************************************/

#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>
#include "i2c1.h"           /* wiring: SCL -> PA6, SDA -> PA7 */

/* ---------- LCD CONFIGURATION ---------- */
#define LCD_I2C_ADDR        0x27U   /* common PCF8574 address          */
#define LCD_I2C_ADDR_ALT    0x3FU   /* PCF8574A boards, tried second   */
#define LCD_COLUMNS         16U

/* PCF8574 bit -> LCD signal */
#define LCD_RS              0x01U
#define LCD_ENABLE_BIT      0x04U
#define LCD_BACKLIGHT       0x08U   /* D4..D7 are bits 4..7 */

/* Call once at startup */
void LCD_Init(void);

/* Writes text on row 0 or 1 and fills the rest of the row with spaces */
void LCD_PrintLine(uint8_t row, const char *text);

#endif /* LCD_H_ */

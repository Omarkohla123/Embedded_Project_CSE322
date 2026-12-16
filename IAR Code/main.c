/******************************************************************************
 * File: main.c
 * Project: Home Appliances Control (CSE322 Fall 2026)
 * Description: Bluetooth-controlled lamp (OFF / ON / AUTO from the LDR) and
 *              plug, door status, room temperature with limit alarm, flame
 *              alarm and LCD.
 *              Interrupts collect the events, the main loop handles them:
 *                UART1_Handler     -> received bytes into a ring buffer
 *                GPIOPortA_Handler -> the door moved (edge on PA4)
 *                SystickHandler    -> 1 ms tick, "one second passed" flag
 * Author: Ahmedhh
 * Date: December 3, 2026
 *
 * Pin map:
 *   PA2 -> Lamp relay IN        PA3 -> Plug relay IN
 *   PA4 <- Door reed switch (other wire to GND, internal pull-up)
 *   PE3 <- LM35 OUT (AIN0)      PE2 <- LDR module AO (AIN1)
 *   PB0 <- HC-05 TXD (U1Rx)     PB1 -> HC-05 RXD (U1Tx)
 *   PA6 -> LCD SCL (I2C1)       PA7 <> LCD SDA (I2C1)
 *   PE4 -> Red LED              PE5 -> Blue LED
 *   PB4 -> Buzzer               PA5 <- Flame sensor DO
 *
 * Phone app protocol: ASCII lines ending in '\n', 9600 baud (HC-05)
 *   App -> Board : LAMP:1 (on)  LAMP:0 (off)  LAMP:AUTO (follows the LDR)
 *                  PLUG:1/0  LIMIT:n  STATUS?  EVACUATED
 *   Board -> App : TEMP:27.5  DOOR:OPEN/CLOSED  ALARM:1/0  ACK:<command>
 *                  Flame detected  (repeated every second until EVACUATED)
 ******************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "systick.h"
#include "relay.h"
#include "door.h"
#include "lm35.h"
#include "bluetooth.h"
#include "app.h"
#include "led.h"
#include "buzzer.h"
#include "flame.h"
#include "lcd.h"
#include "fire.h"
#include "ldr.h"
#include "lamp.h"

/* Line 1: temperature in whole degrees, line 2: door state */
static void ShowLcd(int16_t t)
{
    char text[24];
    sprintf(text, "Temperature:%d C", (t + 5) / 10);
    LCD_PrintLine(0, text);
    LCD_PrintLine(1, Door_GetState() == DOOR_OPEN ? "Door: Open" : "Door: Closed");
}

int main(void)
{
    char line[BT_LINE_MAX];
    char ack[BT_LINE_MAX + 8];

    /* 1. Initialize drivers */
    SysTick_Init();
    Relay_Init();
    Door_Init();
    LM35_Init();
    BT_Init();
    Led_Init();
    Buzzer_Init();
    Flame_Init();
    LCD_Init();
    Fire_Init();                        /* blue LED ON */
    LDR_Init();
    Lamp_Init();                        /* lamp OFF */
    __asm("  CPSIE I");                 /* Global interrupt enable */

    /* 2. Initialize the application and tell the phone the door state */
    App_Init(Door_GetState());
    App_OnDoorChange(Door_GetState());

    /* 3. Handle the events the interrupts collected */
    while (1)
    {
        /* A command line arrived from the phone? (bytes stored by UART1_Handler) */
        if (BT_ReadLine(line))
        {
            if (strcmp(line, "EVACUATED") == 0)
            {
                Fire_Evacuate(Millis());
                BT_SendLine("ACK:EVACUATED");
            }
            else if (Lamp_HandleLine(line))     /* LAMP:1, LAMP:0, LAMP:AUTO */
            {
                sprintf(ack, "ACK:%s", line);
                BT_SendLine(ack);
            }
            else
            {
                App_HandleLine(line);           /* PLUG, LIMIT, STATUS? */
            }
        }

        /* Flame sensor, red LED blink, buzzer */
        if (Fire_Update(Millis()))
        {
            BT_SendLine("Flame detected");
        }

        /* The door moved? (edge seen by GPIOPortA_Handler) */
        if (Door_Update(Millis()))
        {
            App_OnDoorChange(Door_GetState());
        }

        /* One second passed? (flag set by SystickHandler) */
        if (SysTick_SecondElapsed())
        {
            int16_t temp = LM35_ReadTenths();
            App_OnTemperature(temp);
            ShowLcd(temp);
            Lamp_Update();                      /* AUTO mode follows the LDR */
            if (Fire_IsActive())
            {
                BT_SendLine("Flame detected");
            }
        }

        /* Sleep until the next interrupt (at most 1 ms) */
        __asm("  WFI");
    }
}
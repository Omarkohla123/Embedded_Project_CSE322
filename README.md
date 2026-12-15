# Embedded_Project_CSE322
# Home Appliances Control

Bluetooth-controlled lamp and plug, door and temperature monitoring on a 16x2 I2C LCD, and a flame alarm with an **Evacuated** button. It runs on a TI Tiva C LaunchPad (TM4C123GH6PM) and is built with IAR Embedded Workbench for ARM.

See [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) for the full wiring tables and behaviour.

## Pin map

| Pin | Connection |
|---|---|
| PA2, PA3 | Lamp relay, plug relay |
| PA4 | Door reed switch |
| PA5 | IR flame sensor DO (VCC 3.3 V) |
| PA6, PA7 | LCD SCL, SDA (I2C1) |
| PB0, PB1 | HC-05 TXD, RXD |
| PB4 | Buzzer |
| PE3 | LM35 OUT |
| PE4, PE5 | Red LED, blue LED |

## Project layout

```
APP/    main, app, protocol, fire
HAL/    led, buzzer, flame, lcd, relay, door, lm35, bluetooth
MCAL/   dio, adc, uart1, systick, i2c1, startup_ewarm.c
```

## Build

1. Create an IAR project for the TM4C123GH6PM and add every `.c` file.
2. Add the folders (or the single project folder) to **Options > C/C++ Compiler > Preprocessor > Additional include directories**.
3. Make sure `tm4c123gh6pm.h` from TivaWare is available to the compiler.
4. **Project > Rebuild All**, then download to the board.

## Configuration

Each driver has its pins and levels at the top of its `.h` file:

| Setting | File |
|---|---|
| `FLAME_ACTIVE_LEVEL` (LOW or HIGH) | `flame.h` |
| `BUZZER_TYPE` (active or passive), `BUZZER_ACTIVE_LEVEL` | `buzzer.h` |
| `LCD_I2C_ADDR`, `LCD_I2C_ADDR_ALT` | `lcd.h` |
| `LED_ACTIVE_LEVEL` | `led.h` |
| `RELAY_ACTIVE_LEVEL` | `relay.h` |
| `FIRE_REARM_MS`, `FIRE_BLINK_MS` | `fire.h` |
| `APP_DEFAULT_LIMIT` (temperature limit, 30 C) | `app.h` |

## Troubleshooting

| Problem | Check |
|---|---|
| LCD backlight on, no text | Contrast screw on the backpack; address 0x27 or 0x3F |
| Alarm works backwards | Change `FLAME_ACTIVE_LEVEL` |
| Buzzer silent or always on | `BUZZER_TYPE` and `BUZZER_ACTIVE_LEVEL` |
| Relays inverted | `RELAY_ACTIVE_LEVEL` |

## Bluetooth protocol

App to board: `LAMP:1/0`, `PLUG:1/0`, `LIMIT:n`, `STATUS?`, `EVACUATED`
Board to app: `TEMP:27.5`, `DOOR:OPEN/CLOSED`, `ALARM:1/0`, `ACK:<command>`, `Flame detected`

# Embedded_Project_CSE322

Home Appliances Control: a Bluetooth-controlled lamp (OFF, ON or AUTO from a light sensor) and plug, door and temperature monitoring on a 16x2 I2C LCD, and a flame alarm with an **Evacuated** button. It runs on a TI Tiva C LaunchPad (TM4C123GH6PM) and is built with IAR Embedded Workbench for ARM.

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
| PE2 | LDR module AO (VCC 3.3 V) |
| PE3 | LM35 OUT |
| PE4, PE5 | Red LED, blue LED |

## Project layout

```
APP/    main, app, protocol, fire, lamp
HAL/    led, buzzer, flame, lcd, ldr, relay, door, lm35, bluetooth
MCAL/   dio, adc, uart1, systick, i2c1, startup_ewarm.c
```

The files can also sit in one folder; the layers describe the design.

## Build

1. Create an IAR project for the TM4C123GH6PM and add every `.c` file.
2. Add the folders (or the single project folder) to **Options > C/C++ Compiler > Preprocessor > Additional include directories**.
3. Make sure `tm4c123gh6pm.h` from TivaWare is available to the compiler.
4. **Project > Rebuild All**, then download to the board.

## Lamp modes

| Command | Mode |
|---|---|
| `LAMP:0` | OFF |
| `LAMP:1` | ON |
| `LAMP:AUTO` | AUTO: dark turns the lamp on, light turns it off |

The board starts in OFF mode. Before relying on AUTO, set the LDR thresholds for your module in `ldr.h`:

| Setting | Meaning |
|---|---|
| `LDR_DARK_IS_HIGH` | 1 if the voltage rises in the dark, 0 if it falls |
| `LDR_DARK_RAW` | Raw value (0 to 4095) at which the lamp turns on |
| `LDR_LIGHT_RAW` | Raw value at which the lamp turns off |

## Configuration

Each driver has its pins and levels at the top of its `.h` file:

| Setting | File |
|---|---|
| `FLAME_ACTIVE_LEVEL` (LOW or HIGH) | `flame.h` |
| `BUZZER_TYPE` (active or passive), `BUZZER_ACTIVE_LEVEL` | `buzzer.h` |
| `LCD_I2C_ADDR`, `LCD_I2C_ADDR_ALT` | `lcd.h` |
| `LED_ACTIVE_LEVEL` | `led.h` |
| `RELAY_ACTIVE_LEVEL` | `relay.h` |
| `LDR_DARK_IS_HIGH`, `LDR_DARK_RAW`, `LDR_LIGHT_RAW` | `ldr.h` |
| `FIRE_REARM_MS`, `FIRE_BLINK_MS` | `fire.h` |
| `APP_DEFAULT_LIMIT` (temperature limit, 30 C) | `app.h` |

## Troubleshooting

| Problem | Check |
|---|---|
| LCD backlight on, no text | Contrast screw on the backpack; address 0x27 or 0x3F |
| Alarm works backwards | Change `FLAME_ACTIVE_LEVEL` |
| Buzzer silent or always on | `BUZZER_TYPE` and `BUZZER_ACTIVE_LEVEL` |
| Relays inverted | `RELAY_ACTIVE_LEVEL` |
| AUTO mode does the opposite | Change `LDR_DARK_IS_HIGH`, then check the two thresholds |
| AUTO mode flickers | Move the LDR away from the lamp, or widen the gap between the two thresholds |

## Bluetooth protocol

App to board: `LAMP:1`, `LAMP:0`, `LAMP:AUTO`, `PLUG:1/0`, `LIMIT:n`, `STATUS?`, `EVACUATED`
Board to app: `TEMP:27.5`, `DOOR:OPEN/CLOSED`, `ALARM:1/0`, `ACK:<command>`, `Flame detected`

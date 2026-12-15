# Home Appliances Control: Project Summary

**Board:** TI Tiva C LaunchPad (TM4C123GH6PM, 16 MHz) **Toolchain:** IAR Embedded Workbench for ARM **Language:** C

## 1. Description

A Bluetooth-controlled home controller with a fire alarm.

| Feature | Behaviour |
|---|---|
| Lamp and plug | Two relays, switched from the phone (`LAMP:1/0`, `PLUG:1/0`). |
| Door status | Magnetic reed switch on an interrupt, debounced. The phone gets `DOOR:OPEN` or `DOOR:CLOSED`. |
| Temperature | LM35 read every second. The phone gets `TEMP:27.5`. |
| Temperature alarm | `ALARM:1` is sent when the temperature is above the limit (default 30 C, set with `LIMIT:n`). |
| LCD (16x2, I2C) | Line 1: `Temperature:27 C`. Line 2: `Door: Open` or `Door: Closed`. Updated every second. |
| Flame alarm | See section 4. |

## 2. Wiring

### Original connections

| Device | Tiva pin | Notes |
|---|---|---|
| Lamp relay IN | PA2 | Relay module is active-LOW (`RELAY_ACTIVE_LEVEL`) |
| Plug relay IN | PA3 | Same |
| Door reed switch | PA4 | Other wire to GND, internal pull-up |
| LM35 OUT | PE3 (AIN0) | Analog input |
| HC-05 TXD | PB0 (U1Rx) | 9600 baud, 8N1 |
| HC-05 RXD | PB1 (U1Tx) | 9600 baud, 8N1 |

### Added connections

| Device | Tiva pin | Notes |
|---|---|---|
| LCD SCL | PA6 (I2C1 SCL) | 16x2 LCD with I2C backpack |
| LCD SDA | PA7 (I2C1 SDA) | Address 0x27, then 0x3F is tried |
| Red LED | PE4 | Through a 330 ohm resistor to GND |
| Blue LED | PE5 | Through a 330 ohm resistor to GND |
| Buzzer | PB4 | Active, active-HIGH by default |
| IR flame sensor DO | PA5 | VCC to 3.3 V, GND to GND. DO is LOW on flame |

Power the LCD backpack from 5 V and connect a common GND. Don't drive a bare high-current buzzer straight from PB4; use a module or a transistor.

## 3. Software structure

| Layer | Files |
|---|---|
| APP | `main.c`, `app.c/.h`, `protocol.c/.h`, `fire.c/.h` |
| HAL | `led`, `buzzer`, `flame`, `lcd`, `relay`, `door`, `lm35`, `bluetooth` (`.c/.h`) |
| MCAL | `dio`, `adc`, `uart1`, `systick`, `i2c1` (`.c/.h`), `startup_ewarm.c` |

Every pin and level is a `#define` at the top of the matching `.h` file.

## 4. Flame alarm behaviour

| State | Blue LED | Red LED | Buzzer | Phone |
|---|---|---|---|---|
| Normal | ON | OFF | OFF | |
| Flame detected | OFF | Toggles every 250 ms | Sounds | `Flame detected` (repeated every second) |
| After **Evacuated** | ON | OFF | OFF | `ACK:EVACUATED` |

- The alarm stays on until the app sends `EVACUATED`, even if the flame goes away.
- After **Evacuated** the alarm is quiet for 10 seconds (`FIRE_REARM_MS`). If flame is still detected then, it starts again.
- The sensor must see flame for 50 ms before the alarm starts.

## 5. Bluetooth protocol

ASCII lines ending in `\n`, 9600 baud.

| Direction | Messages |
|---|---|
| App to board | `LAMP:1/0`, `PLUG:1/0`, `LIMIT:n`, `STATUS?`, `EVACUATED` |
| Board to app | `TEMP:27.5`, `DOOR:OPEN/CLOSED`, `ALARM:1/0`, `ACK:<command>`, `Flame detected` |

The mobile app must show a warning when it receives `Flame detected`, with an **Evacuated** button that sends `EVACUATED`.

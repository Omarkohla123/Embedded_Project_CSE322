# Home Appliances Control: Project Summary

**Board:** TI Tiva C LaunchPad (TM4C123GH6PM, 16 MHz) **Toolchain:** IAR Embedded Workbench for ARM **Language:** C

## 1. Description

A Bluetooth-controlled home controller with a light-sensing lamp and a fire alarm.

| Feature | Behaviour |
|---|---|
| Lamp | Three modes: **OFF**, **ON** and **AUTO**, set from the phone (`LAMP:0`, `LAMP:1`, `LAMP:AUTO`). |
| Lamp AUTO mode | The LDR light sensor decides. Dark turns the lamp on and light turns it off, with two thresholds so it doesn't flicker. |
| Plug | Relay switched from the phone (`PLUG:1/0`). |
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
| LDR module AO | PE2 (AIN1) | VCC to **3.3 V**, GND to GND. DO is left unconnected |

Power the LCD backpack from 5 V and connect a common GND. Don't drive a bare high-current buzzer straight from PB4; use a module or a transistor. The LDR module must be powered from 3.3 V, because the ADC pins must never see more than 3.3 V.

## 3. Software structure

| Layer | Files |
|---|---|
| APP | `main.c`, `app.c/.h`, `protocol.c/.h`, `fire.c/.h`, `lamp.c/.h` |
| HAL | `led`, `buzzer`, `flame`, `lcd`, `ldr`, `relay`, `door`, `lm35`, `bluetooth` (`.c/.h`) |
| MCAL | `dio`, `adc`, `uart1`, `systick`, `i2c1` (`.c/.h`), `startup_ewarm.c` |

Every pin and level is a `#define` at the top of the matching `.h` file.

## 4. Behaviour

### Lamp modes

| Mode | Command | Lamp |
|---|---|---|
| OFF | `LAMP:0` | Always off |
| ON | `LAMP:1` | Always on |
| AUTO | `LAMP:AUTO` | Follows the LDR, checked once per second |

- The board starts in OFF mode.
- A `LAMP:1` or `LAMP:0` command leaves AUTO mode, so the LDR cannot override it a second later.
- The LDR reads ADC0 sequencer 2 on PE2, so it doesn't interfere with the LM35 on sequencer 3.

### LDR thresholds (`ldr.h`)

| Setting | Meaning |
|---|---|
| `LDR_DARK_IS_HIGH` | 1 if the module's voltage rises in the dark, 0 if it falls |
| `LDR_DARK_RAW` | Raw ADC value (0 to 4095) at which it becomes "dark", so the lamp turns on |
| `LDR_LIGHT_RAW` | Raw ADC value at which it becomes "light", so the lamp turns off |

The two thresholds form a hysteresis band. The build stops with an error if they are the wrong way round for the chosen direction. Measure your own values with the sensor covered, in room light, and with the lamp's light falling on it. The lamp's own light must not make the sensor read "light".

### Flame alarm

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
| App to board | `LAMP:1`, `LAMP:0`, `LAMP:AUTO`, `PLUG:1/0`, `LIMIT:n`, `STATUS?`, `EVACUATED` |
| Board to app | `TEMP:27.5`, `DOOR:OPEN/CLOSED`, `ALARM:1/0`, `ACK:<command>`, `Flame detected` |

The mobile app needs three lamp buttons (ON, OFF, AUTO), a warning when it receives `Flame detected`, and an **Evacuated** button that sends `EVACUATED`.

# STM32 Smart Digital Safe Locker

**A password-controlled embedded-systems prototype built with STM32F103C8T6, Embedded C and STM32 HAL.**

A compact electronic locker that accepts a PIN through five physical push buttons, displays prompts on an I2C LCD, and operates a servo-based locking mechanism when the correct password is entered.

## Overview

The STM32 reads the user's button inputs, processes the entered password, updates the LCD and status indicators, and controls the servo actuator.

**Core demonstration:** enter the correct four-digit PIN using the buttons and the servo rotates to unlock the mechanism. An incorrect entry is indicated through the status LEDs.

## Features

- Five-button physical password interface.
- Four-digit password entry (demonstration PIN: `1234`).
- 16×2 I2C LCD for prompts and user feedback.
- Servo-based lock actuation using timer PWM.
- LED status indication for access feedback.
- Embedded C firmware using STM32 HAL.
- Peripheral configuration through STM32CubeMX.

## Hardware

| Component | Role |
|---|---|
| STM32F103C8T6 Blue Pill | Main microcontroller |
| 16×2 I2C LCD | User interface |
| Five individual push buttons | PIN entry and confirmation |
| Servo motor | Physical lock/unlock mechanism |
| Green LED | Access-granted indication |
| Red LED | Access-denied indication |

## Pin configuration

| Component | STM32 pin | Configuration |
|---|---|---|
| Button 1 | PB0 | GPIO input, pull-up |
| Button 2 | PB1 | GPIO input, pull-up |
| Button 3 | PB5 | GPIO input, pull-up |
| Button 4 | PB3 | GPIO input, pull-up |
| Enter button | PB4 | GPIO input, pull-up |
| Green LED | PA2 | GPIO output |
| Red LED | PA4 | GPIO output |
| Servo signal | PA7 | TIM3_CH2 PWM |
| LCD SCL | PB6 | I2C1 SCL |
| LCD SDA | PB7 | I2C1 SDA |

The input is five individual push buttons, not a matrix keypad.

## How it works

1. The LCD displays the locker prompt.
2. The user enters four digits with buttons 1–4.
3. Button 5 confirms the entered PIN.
4. The firmware checks the entered password.
5. On a correct PIN, the access-granted indication is activated and the servo rotates to unlock the mechanism.
6. On an incorrect PIN, the access-denied indication is activated.

The demonstration password in the firmware material is `1234`.

## Source code

The reconstructed firmware source is included in the repository:

- [Application firmware](Core/Src/main.c)
- [Application header and pin definitions](Core/Inc/main.h)
- [I2C LCD driver](Core/Src/lcd_i2c.c)
- [I2C LCD driver header](Core/Inc/lcd_i2c.h)
- [STM32CubeIDE setup guide](STM32CubeIDE-Import.md)

The source was recreated from the recorded pin map and project handover notes after the original laptop files became unavailable. It is a source reconstruction, not a recovered copy of the original project, and has not been compiled against the exact CubeIDE/HAL installation or re-tested on the hardware.

## Firmware and peripheral configuration

**Development environment:** STM32CubeIDE, STM32CubeMX, Embedded C and STM32 HAL.

**I2C LCD**
- I2C1 peripheral: SCL PB6, SDA PB7.
- LCD driver: `lcd_i2c.h` and `lcd_i2c.c`.
- Communication through `HAL_I2C_Master_Transmit()`.
- Address configured in the latest driver: `0x27`.

**Servo PWM**
- Timer: TIM3, channel: CH2, output: PA7.
- Prescaler: 71; counter period: 19999.
- PWM mode 1, high polarity; initial pulse: 1500.
- At a 72 MHz timer clock, these settings correspond to a 1 µs timer tick and a 20 ms PWM period.

## Firmware organisation

The password-control logic is kept in `main.c`, with the LCD driver separated into its own files:

```text
Core/
├── Inc/
│   ├── main.h
│   └── lcd_i2c.h
└── Src/
    ├── main.c
    └── lcd_i2c.c
```

The LCD driver provides initialisation, command/data transmission, string display, cursor positioning and clear-screen functions. The main application handles button input, password storage/validation and the access-control sequence.

## Project work

- Configured GPIO inputs and outputs in STM32CubeMX.
- Interfaced a character LCD over I2C.
- Read active-LOW push buttons with internal pull-ups.
- Implemented password-entry logic in Embedded C.
- Configured timer-based PWM for servo control.
- Integrated firmware with a physical locking mechanism.
- Recorded hardware development and testing.

## Technologies

`STM32F103C8T6` · `Embedded C` · `STM32 HAL` · `STM32CubeIDE` · `STM32CubeMX` · `GPIO` · `I2C` · `PWM` · `Servo Control`

## Author

**Aruthra B**

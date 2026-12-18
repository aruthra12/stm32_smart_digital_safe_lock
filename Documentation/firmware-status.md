# Project Status — STM32 Smart Digital Safe Locker

**Portfolio entry: completed prototype / archived project**

This repository preserves the Smart Digital Safe Locker design, firmware organisation, hardware configuration and project work.

## Core system

- STM32F103C8T6 Blue Pill.
- Five individual push buttons for four-digit PIN entry and confirmation.
- 16×2 I2C LCD interface.
- Servo actuator controlled through TIM3_CH2 PWM on PA7.
- Green and red LED access indications.
- Embedded C firmware using STM32 HAL.

## Demonstrated interaction

1. User enters a four-digit PIN through the physical buttons.
2. User confirms the PIN.
3. The firmware checks the password.
4. Correct password: access-granted indication and servo rotation to unlock.
5. Incorrect password: access-denied indication.

The example PIN in the retained firmware material is `1234`.

## Implementation notes

- LCD driver: `lcd_i2c.h` and `lcd_i2c.c`.
- Password and application logic: `main.c`.
- LCD communication: I2C1 using PB6/PB7.
- Button inputs: PB0, PB1, PB5, PB3 and PB4.
- Servo output: PA7 / TIM3_CH2 PWM.
- Status LEDs: PA2 and PA4.

## Development tools

STM32CubeIDE · STM32CubeMX · Embedded C · STM32 HAL

## Project archive

This page summarises the core prototype and its implementation for portfolio reference.

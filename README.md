# STM32 Smart Digital Safe Locker

**Project status: archived prototype / portfolio project**

A password-based electronic locker prototype built around the **STM32F103C8T6 Blue Pill**, programmed in Embedded C using STM32 HAL in STM32CubeIDE, with peripheral configuration through STM32CubeMX.

This repository documents the design, firmware approach, available implementation material, and hardware work completed during the project. The project is being presented as an archived prototype; no further development is required for this portfolio record.

## Project overview

The locker uses five individual push buttons to enter a four-digit password. The LCD provides user prompts, and a servo motor is intended to operate the physical locking mechanism after password validation. LEDs and a buzzer provide access/error feedback.

- Default demonstration password: `1234`
- Correct password: green LED indication and servo unlock command; the servo returns to the locked position after approximately three seconds in the described draft.
- Incorrect password: red LED and buzzer indication.
- Three incorrect attempts: lockout until the board is reset.
- No Bluetooth module is used in this version.
- ADC was discussed but was not incorporated into the locker functionality.

**Input clarification:** The interface is five separate push buttons, not a 4×4 matrix keypad.

## Hardware and pin configuration

The following is the final pin map recorded in the latest project handover.

| Component / function | STM32 pin | Configuration / purpose |
|---|---|---|
| Button 1 | PB0 | Input digit 1, pull-up |
| Button 2 | PB1 | Input digit 2, pull-up |
| Button 3 | PB5 | Input digit 3, pull-up |
| Button 4 | PB3 | Input digit 4, pull-up |
| Enter button | PB4 | Confirm password, pull-up |
| Green LED | PA2 | Access granted |
| Red LED | PA4 | Access denied |
| Buzzer | PA5 | Wrong-password alert |
| Servo signal | PA7 | TIM3_CH2 PWM |
| LCD SCL | PB6 | I2C1 clock |
| LCD SDA | PB7 | I2C1 data |

### Peripheral configuration recorded

**I2C1 LCD**
- I2C1 on PB6/PB7.
- 16×2 I2C LCD.
- Address used in the latest LCD driver: `0x27` (the driver shifts this address for HAL transmission).
- Confirm the backpack address if reproducing the circuit.

**TIM3 servo PWM**
- Timer: TIM3, channel 2, output PA7.
- PWM generation channel 2, PWM mode 1, high polarity.
- Prescaler: 71.
- Counter period: 19999.
- Pulse initially set to 1500.
- External Clock Mode 1 should be disabled.
- The documented 1 µs timer tick and 20 ms period assume a 72 MHz timer clock.

Approximate pulse mapping used in the project:
- 1000 µs: one end of travel.
- 1500 µs: centre.
- 2000 µs: opposite end of travel.

Actual servo positions depend on the motor and may require calibration.

## Firmware structure

The intended project kept password logic in `main.c` and used a separate LCD driver:

```text
Core/
├── Inc/
│   ├── main.h
│   └── lcd_i2c.h
└── Src/
    ├── main.c
    └── lcd_i2c.c
```

The LCD header declares:
- `lcd_init()`
- `lcd_send_cmd()`
- `lcd_send_data()`
- `lcd_send_string()`
- `lcd_put_cur()`
- `lcd_clear()`

The LCD implementation uses `HAL_I2C_Master_Transmit()` and a typical PCF8574 I2C backpack interface.

The password logic uses a password string, an entered-character buffer, an input index, and an incorrect-attempt counter. The code was assembled as a beginner-friendly implementation rather than a large multi-module architecture.

## User interaction

1. LCD initializes and displays the password prompt.
2. User enters four digits using buttons 1–4.
3. User presses button 5 (PB4) to submit.
4. Correct PIN: green LED indication and servo unlock command.
5. After approximately three seconds, the servo is commanded back to its locked position.
6. Incorrect PIN: red LED and buzzer indication; the attempt counter increments.
7. Three incorrect attempts: the draft enters a lockout condition until reset.

## Work completed and evidence status

The project handover records the following work:
- STM32F103C8T6 selected as the controller.
- CubeMX GPIO, I2C1, and TIM3 PWM configuration discussed and documented.
- LCD driver header and source files written.
- Password-entry logic and main-loop implementation provided.
- Servo PWM configuration corrections documented.
- LCD, button input, and LED peripheral testing reported during development.
- Hardware demonstrations and development recordings are available from the project work.

**Verification note:** The handover explicitly describes the assembled program as a basic first draft, not a fully verified final build. It identifies remaining checks for exact LCD address, servo PWM output/position, button debouncing and four-digit buffer validation. Therefore this repository presents the project as an archived working prototype and documents the available evidence without claiming every end-to-end test passed.

## Electrical notes

- Use a suitable external regulated supply for the servo; do not power it from an STM32 GPIO or the Blue Pill 3.3 V output.
- Connect the servo supply ground to STM32 GND.
- Use suitable current-limiting resistors for LEDs.
- Verify the LCD backpack voltage and I2C logic compatibility.
- Check wiring and supply voltages before reconnecting the hardware.

## Tools and technologies

- STM32F103C8T6 Blue Pill
- Embedded C
- STM32 HAL
- STM32CubeIDE
- STM32CubeMX
- GPIO and active-low push-button inputs
- I2C communication
- TIM3 PWM
- LCD interfacing
- Basic password validation and embedded control logic

## Author

Aruthra B

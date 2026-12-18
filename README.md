# STM32 Smart Digital Safe Locker

A password-protected electronic safe prototype built around an **STM32F103C8T6 Blue Pill**, STM32 HAL, an I2C LCD, five individual push buttons, status LEDs, a buzzer, a servo lock actuator, and a planned HC-05 Bluetooth interface.

## Project objective

The system is intended to:
- Accept a four-digit PIN through five individual push buttons.
- Display prompts and status on a 16×2 I2C LCD.
- Unlock the physical mechanism using a servo when the correct PIN is confirmed.
- Provide access feedback through green/red LEDs and a buzzer.
- Count incorrect PIN attempts and activate an alarm after three failures.
- Support wireless communication through an HC-05 Bluetooth module.

**Input clarification:** This project uses five individual push buttons, not a 4×4 matrix keypad.

## Hardware and pin configuration

The following is the latest pin configuration recorded in the project handover. Verify it against the actual CubeMX-generated configuration and physical wiring before treating it as a final schematic.

| Function | STM32F103C8T6 pin / interface | Configuration / notes |
|---|---|---|
| I2C LCD SCL | PB6 | I2C1 SCL |
| I2C LCD SDA | PB7 | I2C1 SDA |
| LCD address | `0x4E` | Address used in the LCD code; confirm on hardware |
| HC-05 RX connection | PA9 | USART1 TX from STM32 |
| HC-05 TX connection | PA10 | USART1 RX to STM32 |
| Green LED | PA2 | GPIO output |
| Red LED | PA3 | GPIO output |
| Buzzer | PA4 | GPIO output |
| Admin/reset button | PA0 | GPIO EXTI input |
| Button 1 | PB0 | GPIO input, pull-up |
| Button 2 | PB1 | GPIO input, pull-up |
| Button 3 | PB2 | GPIO input, pull-up |
| Button 4 | PB3 | GPIO input, pull-up |
| Button 5 | PB4 | GPIO input, pull-up |
| Servo | TIM3 PWM | Exact channel and physical pin must be verified in CubeMX |

The latest CubeMX notes also record PA9/PA10 as USART1 TX/RX, PA0 as GPIO_EXTI, PB0–PB4 as inputs, and PA2–PA4 as outputs. CubeMX's actual generated configuration is the final authority.

## Button interface and PIN

The five buttons are mapped as follows:

| Physical button | Function |
|---|---|
| 1 | Enter digit 1 |
| 2 | Enter digit 2 |
| 3 | Enter digit 3 |
| 4 | Enter digit 4 |
| 5 | Confirm the PIN |

The example demonstration PIN is `1234`.

The button inputs use internal pull-ups:
- Not pressed: `GPIO_PIN_SET`
- Pressed: `GPIO_PIN_RESET`

The keypad driver returns values 1–5; 0 indicates that no button is pressed.

## Intended operating sequence

1. Power on; LCD displays the home prompt (for example, `SMART SAFE` / `Press Btn 5`).
2. Enter four digits using buttons 1–4.
3. Press button 5 to confirm.
4. Correct PIN: indicate access granted, command the servo to unlock, and provide a confirmation beep.
5. Incorrect PIN: keep the servo locked, indicate the error, and increment the failed-attempt counter.
6. After three incorrect attempts: enter the alarm state; keep the safe locked and activate the red LED/buzzer. Bluetooth alerting is part of the intended design but remains unverified.
7. Automatic relocking after a chosen timeout is planned.

## Firmware architecture

Development environment:
- STM32CubeIDE / STM32CubeMX
- STM32F103C8T6
- STM32 HAL
- Embedded C

Planned modules:

| Module | Responsibility |
|---|---|
| `lcd.c/.h` | I2C LCD driver and display functions |
| `keypad.c/.h` | Five-button input |
| `led.c/.h` | Green/red LED control |
| `buzzer.c/.h` | Audio feedback |
| `motor.c/.h` | Servo PWM / lock control |
| `password.c/.h` | PIN validation |
| `bluetooth.c/.h` | HC-05 UART communication |
| `menu.c/.h` | Menu functions |
| `state_machine.c/.h` | Application states and transitions |
| `main.c/.h` | HAL initialisation and main application entry |

Header files contain declarations and shared definitions; source files contain implementations. Keep each function implemented in one source file only (for example, do not implement an LCD function in both `main.c` and `lcd.c`).

### State machine

The planned states are:
- `STATE_HOME`
- `STATE_ENTER_PIN`
- `STATE_UNLOCKED`
- `STATE_LOCKED`
- `STATE_ALARM`

The state machine tracks the current state, PIN buffer/index, and incorrect-attempt count.

## Development progress

### Reported tested
- [x] I2C LCD display
- [x] Five individual push buttons / PIN input
- [x] Green LED
- [x] Red LED

### Not yet confirmed / in progress
- [ ] Buzzer
- [ ] Servo PWM and physical lock movement
- [ ] HC-05 UART communication
- [ ] Admin button / EXTI
- [ ] Complete integrated PIN/state-machine behaviour
- [ ] Three-attempt alarm behaviour
- [ ] Automatic relocking
- [ ] Clean build of the latest integrated firmware

The LCD prompts observed in the demonstrations include `SMART SAFE`, `Enter PIN`, and `Press Btn 5`.

## Debugging notes

The development history includes mismatched declarations/implementations, missing header declarations, duplicate function definitions, an inaccessible `hi2c1` handle in the LCD driver, duplicate `main()` functions, missing module implementations, and an undeclared `pin_index`.

An earlier build reached zero errors, but a later state-machine revision introduced approximately 17 errors. The first check is that `current_state`, `pin_buffer`, `pin_index`, and `wrong_attempts` are declared at file scope in `state_machine.c`. The handover also identifies recursive state changes in the locked-state logic and blocking delays in the alarm logic as issues to revisit.

## Safety and electrical notes

- Power the servo from a suitable regulated external supply; do not power it from the Blue Pill 3.3 V output.
- Connect the servo supply ground to STM32 GND.
- Check HC-05 RX logic-level requirements; use suitable level shifting/division where required.
- Use appropriate current-limiting resistors for LEDs.
- Confirm LCD backpack voltage compatibility and avoid connecting supplies without checking voltage and grounding.

## Verification policy

This repository distinguishes:
- **Demonstrated:** visible in recorded hardware videos.
- **Reconstructed:** source code recreated from project notes and demonstrations.
- **Hardware-verified:** successfully built and tested on the physical board.

Do not label reconstructed code as the original historical source. Mark a feature hardware-verified only after its test is repeated successfully.

## Recommended next steps

1. Fix the latest `state_machine.c` compilation errors.
2. Check module declarations, implementations, and function names.
3. Obtain a clean STM32CubeIDE build.
4. Test buzzer, servo PWM, HC-05 UART, and admin EXTI independently.
5. Integrate PIN validation, wrong-attempt handling, alarm, and automatic relocking.
6. Run full correct-PIN and incorrect-PIN hardware tests.

## Author

Aruthra B

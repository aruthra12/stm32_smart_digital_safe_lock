# Firmware Status — STM32 Smart Digital Safe Locker

## Controller and development environment

- MCU: STM32F103C8T6 Blue Pill
- IDE/configuration: STM32CubeIDE and STM32CubeMX
- Firmware: STM32 HAL / Embedded C
- LCD: 16×2 I2C LCD, address recorded as `0x4E`
- Input: five individual push buttons
- Actuator: servo motor
- Wireless module: HC-05 planned

## Reported hardware tests

- LCD display: tested.
- Five-button input: tested.
- Green LED: tested.
- Red LED: tested.

The handover describes these as four successfully tested hardware components. Buzzer, servo PWM, HC-05, and admin-button/EXTI remain unconfirmed.

## Input behaviour

The five individual buttons are not a matrix keypad:
- Button 1 → digit 1
- Button 2 → digit 2
- Button 3 → digit 3
- Button 4 → digit 4
- Button 5 → confirm

Example PIN: `1234`.

With GPIO pull-ups, an unpressed button reads `GPIO_PIN_SET`, and a pressed button reads `GPIO_PIN_RESET`.

## Planned state machine

- `STATE_HOME`: waiting for user.
- `STATE_ENTER_PIN`: accepting the PIN.
- `STATE_UNLOCKED`: safe unlocked.
- `STATE_LOCKED`: safe locked.
- `STATE_ALARM`: three incorrect attempts.

The application should unlock the servo only after a correct PIN. Incorrect attempts should leave the safe locked; after three failures the alarm state should activate. Automatic relocking is planned.

## Current firmware debugging position

A later state-machine revision produced approximately 17 errors. The first item to inspect is whether these variables are declared at file scope in `state_machine.c`:

- `current_state`
- `pin_buffer[5]`
- `pin_index`
- `wrong_attempts`

Other issues encountered during development:
- Invalid include/preprocessor syntax.
- Mismatched function declarations and implementations.
- Missing LCD header declarations.
- Duplicate LCD function implementations.
- `hi2c1` not visible to the LCD driver.
- Duplicate `main()`.
- Missing implementations such as Bluetooth/menu functions.
- Incorrect enum/state-machine declarations.

An earlier build reached zero errors before the newer state-machine changes. The latest integrated application has not yet been confirmed to build cleanly.

The handover also flags recursive state changes in the locked-state handling and blocking delays in the alarm logic for later correction.

## Remaining work

1. Fix compilation errors in `state_machine.c`.
2. Verify all module function declarations and implementations.
3. Build successfully in STM32CubeIDE.
4. Test buzzer.
5. Configure and test servo PWM and physical movement.
6. Test HC-05 UART.
7. Test admin button / EXTI.
8. Integrate PIN validation and three-attempt alarm.
9. Implement automatic relocking.
10. Perform complete hardware testing.

## Reconstruction and verification policy

Any source code recreated from videos or notes must be labelled **reconstructed**, not original historical code. A feature is **hardware-verified** only after a successful build and repeatable test on the physical STM32 setup.

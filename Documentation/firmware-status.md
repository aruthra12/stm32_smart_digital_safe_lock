# Firmware Status

## Controller and environment

- MCU: STM32F103C8T6 Blue Pill
- Firmware approach: STM32 HAL / STM32CubeIDE
- LCD: I2C character LCD
- Input: five-button board
- Actuator: servo motor

## Reported working tests

- LCD messages were displayed, including `SMART SAFE`, `Enter PIN`, and `Press Btn 5`.
- Button/keypad input was tested.
- Two LEDs were reported working.

These are recorded as reported or demonstrated peripheral tests, not proof that the complete safe-lock application is finished.

## Intended application flow

The integrated application was planned around these states:

1. `HOME`
2. `ENTER_PIN`
3. `UNLOCKED`
4. `LOCKED`
5. `ALARM`

Correct password: command the servo to rotate and unlock the safe.

Incorrect password: keep the safe locked and show/provide an error indication.

## Known unfinished work

- State-machine integration was still being debugged; compile errors were reported.
- Complete PIN validation and state transitions need to be reconstructed and tested.
- Servo PWM setup and actual lock movement need hardware verification.
- Incorrect-password and alarm handling need verification.
- A clean STM32CubeIDE build has not yet been established from the recovered project notes.

## Code reconstruction policy

Do not present newly reconstructed source as the original historical source. Label it as reconstructed. Mark a feature as hardware-verified only after the source builds and the test is repeated on the physical board.

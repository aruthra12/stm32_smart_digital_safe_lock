# STM32 Smart Digital Safe Lock

A password-controlled safe-lock prototype built using an **STM32F103C8T6 Blue Pill** and STM32 HAL. The system accepts a PIN through a local button interface and uses a servo as the lock actuator.

## Project overview

The STM32 is the main controller. An I2C LCD displays prompts and status, a five-button input board is used for user input, and a servo is intended to rotate when the correct password is entered.

The project evolved through more than one wiring/design iteration. This README documents the **later simplified version**. Do not mix its pin plan with the earlier design notes.

## Hardware and simplified pin plan

| Component | Pin / interface | Purpose |
|---|---|---|
| STM32F103C8T6 Blue Pill | Main MCU | Runs the STM32 HAL firmware |
| I2C LCD | PB6 / PB7; address noted as `0x4E` | Displays prompts and status |
| Five-button input board | PB0, PB1, PB5, PB3, PB4 | Local button/PIN input |
| Servo | PB8, planned TIM3 PWM output | Lock/unlock actuator |
| Status LED 1 | PA2 | Status indication |
| Status LED 2 | PA4 | Status indication |
| Buzzer | PA5 | Audio indication |

**Wiring status:** These assignments are carried forward from the later simplified project notes. Verify them against the actual board and recordings before using this table as a final wiring guide. Earlier iterations used a different allocation of pins.

## Intended operation

1. Show the home screen / safe status on the LCD.
2. Prompt the user to enter a PIN.
3. Read the button input and validate the entered password.
4. If the password is correct, command the servo to rotate and unlock the safe.
5. If the password is incorrect, keep the safe locked and provide the appropriate status indication.

LCD prompts observed in the demonstrations include `SMART SAFE`, `Enter PIN`, and `Press Btn 5`.

## Firmware design

The later simplified firmware was being organised around the following states:

- `HOME`
- `ENTER_PIN`
- `UNLOCKED`
- `LOCKED`
- `ALARM`

The state-machine integration was still in progress and had compile errors during development. The repository will distinguish between working peripheral tests and the unfinished integrated application.

### Planned source layout

```text
Core/
  Inc/
    main.h
  Src/
    main.c
Drivers/
  lcd.c
  lcd.h
  button_input.c
  button_input.h
Documentation/
  circuit-connections.md
  firmware-status.md
Media/
```

The LCD code was previously being kept in `main.c`; separate driver files can be introduced as the reconstructed code is organised. Only include files that match the final implementation.

## Development progress

### Reported / demonstrated
- LCD output and interface prompts were demonstrated.
- The button/keypad input was tested.
- Two LEDs were reported working.
- The servo is the planned lock actuator; correct-password operation is the required behaviour.

### Still to complete or verify
- Complete PIN validation and state transitions.
- Integrate servo PWM and verify its movement on the safe mechanism.
- Complete incorrect-PIN and alarm behaviour.
- Reconcile the pin map with the original wiring/video.
- Resolve the compile errors from the state-machine integration.
- Build successfully in STM32CubeIDE and repeat the hardware tests.

## Design change: Bluetooth removed

An earlier version considered an HC-05 Bluetooth module. The later simplified version removed Bluetooth and focused on local button input, LCD feedback, LEDs, buzzer, and servo actuation. **HC-05 is not part of the current simplified design.**

## Verification checklist

- [x] Identify STM32F103C8T6 as the controller
- [x] Record the simplified design and intended correct-PIN unlock behaviour
- [ ] Verify LCD I2C address and PB6/PB7 wiring
- [ ] Verify the five-button input mapping
- [ ] Verify servo signal pin, TIM3 channel, power arrangement, and movement
- [ ] Complete PIN validation and state transitions
- [ ] Resolve build errors and compile in STM32CubeIDE
- [ ] Test correct-PIN and incorrect-PIN cases on hardware
- [ ] Add a verified circuit diagram and selected demonstration media

## Evidence and code status

This repository separates:
- **Demonstrated:** behaviour visible in recorded hardware videos.
- **Reconstructed:** source code recreated from the demonstrations and project notes.
- **Hardware-verified:** code successfully built and tested on the physical STM32 setup.

A feature will only be marked hardware-verified after its corresponding test is confirmed. Firmware files will be added after the original pin map and peripheral configuration have been reconciled with the recordings.

## Author

Aruthra B

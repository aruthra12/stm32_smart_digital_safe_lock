# STM32 Smart Digital Safe Lock

A password-controlled safe-lock prototype built around an STM32 microcontroller. The intended behaviour is to accept a password and rotate a servo motor when the entered password is correct.

> **Project status:** Hardware demonstrations are being reviewed and the firmware is being reconstructed from recorded experiments. Details that have not yet been verified (including exact board variant, input arrangement, pin mapping, and password-handling logic) are intentionally left open rather than guessed.

## Intended operation

1. Display a prompt on the LCD.
2. Accept a password from the input interface.
3. Compare the entered password with the configured password.
4. If the password is correct, command the servo to rotate and unlock the mechanism.
5. If the password is incorrect, keep the mechanism locked.

## Hardware

| Part | Role | Verification status |
|---|---|---|
| STM32 microcontroller | Main controller | STM32 confirmed; exact board to verify |
| I2C LCD | User prompts and status messages | Seen in project demonstrations |
| Button/keypad input | Password entry | Exact input arrangement to verify |
| Servo motor | Lock/unlock actuator | Servo rotation on correct password described by the project owner |
| Power and wiring | Supplies and connects the modules | Exact arrangement to verify |

## Firmware

The source code will be added after reconstructing the experiments and checking the peripheral configuration. Planned source layout:

```text
Core/
  Inc/
    main.h
  Src/
    main.c
Drivers/
  lcd.c
  lcd.h
  keypad.c
  keypad.h
Documentation/
  circuit-connections.md
Media/
```

Driver files will only be included where the final implementation needs them. STM32CubeIDE / STM32 HAL project configuration and generated startup files may also be required for a buildable project.

## Demonstration evidence

Recorded hardware demonstrations are being sorted and will be added selectively. Video evidence will be linked or documented here; large raw recordings do not need to be committed to the source repository.

## Verification checklist

- [ ] Confirm exact STM32 board and clock configuration
- [ ] Confirm LCD interface and I2C address
- [ ] Confirm password-entry hardware and pin mapping
- [ ] Confirm servo signal pin, power arrangement, and movement range
- [ ] Reconstruct and review the firmware
- [ ] Build in STM32CubeIDE
- [ ] Test correct-password and incorrect-password behaviour on hardware
- [ ] Add circuit diagram and selected demonstration media

## Notes

This repository distinguishes between behaviour demonstrated in recorded videos, code reconstructed from those demonstrations, and firmware subsequently compiled or tested on hardware. A feature will only be marked as hardware-verified after the corresponding test is confirmed.

## Author

Aruthra B

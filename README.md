# STM32 Smart Digital Safe Lock

A password-controlled safe-lock prototype built around an STM32 microcontroller. The intended behaviour is to accept a password and rotate a servo motor when the entered password is correct.

> **Project status:** Hardware demonstrations are being reviewed and the firmware is being reconstructed from recorded experiments. Details that have not yet been verified (including exact board variant, pin mapping, and password-handling implementation) are intentionally left open rather than guessed.

## Intended operation

1. Display a prompt on the LCD.
2. Accept a password from the input interface.
3. Compare the entered password with the configured password.
4. If the password is correct, command the servo to rotate and unlock the mechanism.
5. If the password is incorrect, keep the mechanism locked.

## Hardware

| Part | Role | Evidence / status |
|---|---|---|
| STM32 microcontroller | Main controller | STM32 project confirmed by owner; exact board variant still to verify |
| Character LCD with I2C backpack | User prompts and status messages | Visible in the hardware photo and videos; displays include “SMART SAFE” |
| Five-button input PCB | Password entry interface | Five physical buttons visible; exact pin mapping and input logic to verify |
| Micro servo | Lock/unlock actuator | Servo visible in the setup; movement-on-correct-password is the intended behaviour described by the owner |
| ST-LINK / programming setup | Programming and debugging | STM32 programming utility and ST-LINK-related setup visible on the laptop |
| Breadboard and jumper wires | Prototype interconnections | Visible; exact wiring to be reconstructed |

## Demonstration evidence reviewed

Initial batch reviewed: four short videos and one hardware photo.

Observed:
- LCD displays a SMART SAFE interface.
- A five-button input board is present in the setup.
- A micro servo is present.
- STM32 programming software / ST-LINK setup is visible.

These observations document the setup; they do not by themselves establish exact pin assignments or prove every password/servo test case. More recordings will be reviewed before those details are added.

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
  button_input.c
  button_input.h
Documentation/
  circuit-connections.md
Media/
```

Driver files will only be included where the final implementation needs them. STM32CubeIDE / STM32 HAL project configuration and generated startup files may also be required for a buildable project.

## Verification checklist

- [ ] Confirm exact STM32 board and clock configuration
- [ ] Confirm LCD interface, controller, and I2C address
- [ ] Confirm five-button input logic and pin mapping
- [ ] Confirm servo signal pin, power arrangement, and movement range
- [ ] Reconstruct and review the firmware
- [ ] Build in STM32CubeIDE
- [ ] Verify correct-password and incorrect-password behaviour on hardware
- [ ] Add a circuit diagram and selected demonstration media

## Notes

This repository distinguishes between behaviour visible in recorded demonstrations, code reconstructed from those demonstrations, and firmware subsequently compiled or tested on hardware. A feature will only be marked as hardware-verified after the corresponding test is confirmed.

## Author

Aruthra B

# Project Status — STM32 Smart Digital Safe Locker

**Portfolio status: archived prototype.** This document records the work and the verification limits described in the final project handover. The project is not being continued.

## Platform

- MCU: STM32F103C8T6 Blue Pill
- IDE: STM32CubeIDE
- Configuration: STM32CubeMX
- Language: Embedded C with STM32 HAL

## Implemented design material

- Five individual push-button password interface.
- 16×2 I2C LCD driver split into `lcd_i2c.h` and `lcd_i2c.c`.
- Password-entry logic intended to remain in `main.c`.
- Default password in the draft: `1234`.
- Green LED access indication.
- Red LED and buzzer wrong-password indication.
- Servo control using TIM3_CH2 PWM on PA7.
- Three-incorrect-attempt lockout until reset in the described draft.
- No Bluetooth in this version.
- ADC was discussed but not integrated.

## Hardware tests reported

The project handover reports LCD, button-input, and LED peripheral testing during development. Hardware demonstration videos are available from the project work.

The handover does not establish a fully verified end-to-end final build. The password-locker program is explicitly described as a basic first draft rather than a fully tested final application.

## Known limitations in the available handover

- Confirm the LCD backpack address on the physical display; latest code assumes `0x27`.
- Verify servo PWM output and mechanical travel on PA7 / TIM3_CH2.
- Button debouncing and waiting for release need review.
- Ensure the Enter button submits only after exactly four digits have been entered.
- Three-attempt lockout is described as lasting until reset.
- Password changing is not implemented.
- ADC is not part of this version.
- No Bluetooth functionality is included.

## Portfolio presentation

Describe this work as an **STM32-based password-protected safe-lock prototype**. It demonstrates embedded C, GPIO input handling, I2C LCD interfacing, timer PWM configuration, password logic, and hardware-software integration.

Use the available videos/photos as evidence of the actual hardware work. Do not claim that every feature or the complete end-to-end firmware was fully verified if the available evidence does not show that.

## Archived status

No further development is planned. This repository preserves the design, configuration, implementation notes, and limitations of the prototype as it stands.

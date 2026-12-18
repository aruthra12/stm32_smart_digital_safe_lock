# Pin Mapping — STM32 Smart Digital Safe Lock

> **Status: provisional.** This records the later simplified design notes. Check every connection against the actual breadboard and video before wiring or treating this as a verified schematic.

| Function | STM32F103C8T6 pin | Notes |
|---|---|---|
| I2C LCD SCL | PB6 | I2C interface |
| I2C LCD SDA | PB7 | I2C interface |
| LCD address | `0x4E` | Address noted in the project setup; confirm with the actual module |
| Button input 1 | PB0 | Five-button input board |
| Button input 2 | PB1 | Five-button input board |
| Button input 3 | PB5 | Five-button input board |
| Button input 4 | PB3 | Five-button input board |
| Button input 5 | PB4 | Five-button input board |
| Servo PWM | PB8 | Planned TIM3 PWM output; confirm the timer channel/alternate-function configuration |
| Status LED 1 | PA2 | Simplified version |
| Status LED 2 | PA4 | Simplified version |
| Buzzer | PA5 | Simplified version |

## Important revision note

An earlier design draft used different assignments and considered an HC-05 Bluetooth module. The later simplified design removed Bluetooth and changed the pin plan. Do not combine pin assignments from the two iterations.

## Still required

- Confirm LCD backpack wiring and address on the physical module.
- Confirm which physical button maps to each GPIO.
- Confirm the exact TIM3 channel and PWM configuration for the servo.
- Confirm power and common-ground arrangements from the actual hardware setup.
- Update this document after checking the videos or a clear wiring photo.

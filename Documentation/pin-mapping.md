# Pin Mapping — STM32 Smart Digital Safe Locker

> **Status: recorded from the latest project handover; verify against the actual CubeMX configuration and physical wiring before treating this as a final schematic.**

| Function | STM32F103C8T6 pin | Configuration / notes |
|---|---|---|
| I2C LCD SCL | PB6 | I2C1 SCL |
| I2C LCD SDA | PB7 | I2C1 SDA |
| LCD address | `0x4E` | Used in the LCD code; confirm on the module |
| HC-05 RX connection | PA9 | STM32 USART1 TX |
| HC-05 TX connection | PA10 | STM32 USART1 RX |
| Green LED | PA2 | GPIO output |
| Red LED | PA3 | GPIO output |
| Buzzer | PA4 | GPIO output |
| Admin/reset button | PA0 | GPIO EXTI input |
| Button 1 | PB0 | GPIO input, pull-up |
| Button 2 | PB1 | GPIO input, pull-up |
| Button 3 | PB2 | GPIO input, pull-up |
| Button 4 | PB3 | GPIO input, pull-up |
| Button 5 | PB4 | GPIO input, pull-up |
| Servo | TIM3 PWM | Exact channel and physical pin must be checked in CubeMX |

## Button electrical logic

The five push buttons use internal pull-ups:
- Not pressed reads `GPIO_PIN_SET`.
- Pressed reads `GPIO_PIN_RESET`.

Button mapping:
1. Button 1 enters digit 1.
2. Button 2 enters digit 2.
3. Button 3 enters digit 3.
4. Button 4 enters digit 4.
5. Button 5 confirms the PIN.

The example PIN is `1234`. The keypad driver returns 1–5, or 0 when no button is pressed.

## CubeMX notes from the handover

- PA9 configured as USART1_TX.
- PA10 configured as USART1_RX.
- PA0 configured as GPIO_EXTI.
- PB0–PB4 configured as GPIO inputs.
- PA2–PA4 configured as GPIO outputs.

Use the actual generated CubeMX configuration as the final authority.

## Verification still required

- Confirm LCD backpack wiring and I2C address.
- Confirm each physical button's GPIO mapping.
- Confirm TIM3 PWM channel and corresponding pin for the servo.
- Confirm servo supply and common-ground arrangement.
- Confirm HC-05 wiring and logic-level compatibility.
- Update this document if the physical setup differs.

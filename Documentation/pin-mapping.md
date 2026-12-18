# Pin Mapping — STM32 Smart Digital Safe Locker

**Status: final pin map recorded from the latest project handover.**

| Component / function | STM32F103C8T6 pin | Configuration / purpose |
|---|---|---|
| Button 1 | PB0 | GPIO input, pull-up; digit 1 |
| Button 2 | PB1 | GPIO input, pull-up; digit 2 |
| Button 3 | PB5 | GPIO input, pull-up; digit 3 |
| Button 4 | PB3 | GPIO input, pull-up; digit 4 |
| Enter button | PB4 | GPIO input, pull-up; confirm PIN |
| Green LED | PA2 | GPIO output; access granted |
| Red LED | PA4 | GPIO output; access denied |
| Buzzer | PA5 | GPIO output; wrong-password alert |
| Servo signal | PA7 | TIM3 channel 2 PWM |
| LCD SCL | PB6 | I2C1 SCL |
| LCD SDA | PB7 | I2C1 SDA |
| LCD address | `0x27` | Address used in latest LCD driver; verify backpack if reproducing |

## Button logic

The five push buttons are individual switches, not a matrix keypad. They use internal pull-ups and are active LOW:
- Pressed: `GPIO_PIN_RESET`
- Released: `GPIO_PIN_SET`

Button mapping:
1. PB0 → digit 1
2. PB1 → digit 2
3. PB5 → digit 3
4. PB3 → digit 4
5. PB4 → submit / enter

## I2C1 LCD

- Peripheral: I2C1
- SCL: PB6
- SDA: PB7
- LCD: standard 16×2 I2C LCD
- Address macro in the latest driver: `#define LCD_ADDR (0x27 << 1)`

The LCD implementation uses `HAL_I2C_Master_Transmit()`.

## TIM3 servo PWM

| Parameter | Recorded value |
|---|---|
| Timer | TIM3 |
| Channel | CH2 |
| Output | PA7 |
| Mode | PWM Generation CH2 |
| Prescaler | 71 |
| Counter period | 19999 |
| Counter mode | Up |
| Clock division | DIV1 |
| PWM mode | PWM Mode 1 |
| Pulse initial value | 1500 |
| Polarity | High |
| External Clock Mode 1 | Disabled |

At a 72 MHz timer clock, these settings give a 1 µs counter tick and a 20 ms PWM period.

Approximate pulse values:
- 1000 µs: one end of travel
- 1500 µs: centre
- 2000 µs: opposite end of travel

Actual servo angle depends on the servo model and may need calibration.

## Other notes

- No Bluetooth module is used in this version.
- ADC was discussed but is not part of the implemented locker function.
- Use an external regulated servo supply and connect its ground to STM32 GND.

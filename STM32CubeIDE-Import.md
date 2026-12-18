# STM32CubeIDE project setup

The source files in this repository are a reconstructed firmware version based on the recorded hardware configuration and project handover notes. They are not claimed to be the original files recovered from the lost laptop.

## Target configuration
- MCU: STM32F103C8T6 Blue Pill
- HAL: STM32CubeF1
- Clock assumption: 8 MHz external crystal, PLL x9, 72 MHz SYSCLK
- I2C1: PB6/PB7, 100 kHz; LCD address 0x27
- TIM3_CH2: PA7, prescaler 71, period 19999
- Buttons: PB0, PB1, PB5, PB3, PB4; GPIO input pull-up, active LOW
- LEDs: PA2 and PA4, GPIO push-pull outputs
- JTAG disabled while SWD remains enabled because PB3/PB4 are used as buttons

## Create/import in STM32CubeIDE
1. Create a new STM32 Project and select STM32F103C8Tx.
2. Use the STM32CubeF1 HAL package installed with STM32CubeIDE.
3. Set the clock to 8 MHz HSE and 72 MHz SYSCLK (PLL x9).
4. Configure I2C1 on PB6/PB7 at 100 kHz.
5. Configure TIM3 Channel 2 PWM on PA7, prescaler 71, period 19999, pulse 1500.
6. Configure PB0, PB1, PB5, PB3 and PB4 as inputs with pull-ups; PA2 and PA4 as push-pull outputs.
7. Disable JTAG but retain SWD; PB3 and PB4 are GPIO inputs in this design.
8. Add the files under Core/Inc and Core/Src to the generated project and build against the installed HAL/startup files.

## Behavior represented in the reconstructed source
Four buttons enter digits 1–4 and the fifth button submits. The demonstration PIN is 1234. A correct PIN displays access granted and commands the servo to its unlock pulse for three seconds before returning to the locked pulse. An incorrect PIN displays access denied. Three consecutive incorrect submissions enter a reset-required lockout.

## Hardware notes
Servo pulse endpoints depend on the servo model; 1000 us and 2000 us are starting values, not guaranteed angles. Use a suitable regulated servo supply and connect its ground to STM32 GND. LCD backpack address and wiring can vary.

**Verification status:** this reconstructed source has not been compiled against the user's exact CubeIDE/HAL installation or tested on the physical hardware. The repository records the project configuration and a source reconstruction, not a recovered original IDE workspace.

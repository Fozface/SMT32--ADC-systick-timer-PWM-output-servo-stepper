# STM32F070F6P PWM ADC Servo/Stepper Control
the README was AI-drafted with Codex in VSCode and may contain mistakes or inaccuracies 

Bare-metal STM32F070F6P firmware using CMSIS register-level code. The active application reads two ADC channels and maps them to two servo-style PWM outputs.

## Current Behavior

- Initializes SysTick for a 1 ms system tick.
- Reads ADC channels PA1 and PA2 every 10 ms.
- Maps PA1 ADC input to TIM14 PWM on PA4.
- Maps PA2 ADC input to TIM16 PWM on PA6.
- Generates 50 Hz PWM with pulse widths mapped from 500 us to 2500 us.
- Toggles PB1 every second as a heartbeat LED.
- Includes experimental servo velocity control and stepper control modules.

## Pinout

| Pin | Function |
| --- | --- |
| PA1 | ADC channel 1 input |
| PA2 | ADC channel 2 input |
| PA4 | TIM14 CH1 PWM output |
| PA6 | TIM16 CH1 PWM output |
| PA10 | Button / EXTI input |
| PA5 | Debug LED/output toggled by EXTI |
| PB1 | Heartbeat LED |
| PF0 | Stepper direction output |

## Project Layout

| Path | Purpose |
| --- | --- |
| `Src/main.c` | Program entry point |
| `Src/app.c` | Main application initialization and loop |
| `Src/adc.c` | ADC setup and raw ADC reads |
| `Src/pwm.c` | TIM14/TIM16 PWM setup |
| `Src/servo.c` | Servo control helpers |
| `Src/stepper.c` | Stepper speed/direction control |
| `Src/time.c` | SysTick millisecond timing |
| `Src/gpio.c` | GPIO and alternate-function setup |
| `Src/system.c` | EXTI/button helper code |
| `Startup/` | STM32 startup assembly |
| `cmake/arm-gcc-toolchain.cmake` | ARM GCC toolchain configuration |
| `STM32F070F6PX_FLASH.ld` | Linker script |

## Build Requirements

- CMake
- Ninja
- ARM GNU Toolchain
- STM32CubeF0 CMSIS headers
- OpenOCD
- ST-LINK debugger/programmer

The current local paths are configured for:

- ARM GCC: `C:/arm-gcc/arm-none-eabi-14.3`
- CMSIS: `C:/Users/tfaty/STM32Cube/Repository/STM32Cube_FW_F0_V1.11.6/Drivers/CMSIS`
- OpenOCD: `C:/msys64/ucrt64/bin/openocd.exe`

Update these paths in `CMakeLists.txt`, `.vscode/settings.json`, `.vscode/tasks.json`, and `.vscode/launch.json` if using a different machine.

## Build

```sh
cmake --build build
```

Build output is generated in `build/`:

- `STM32F070F6P.elf`
- `STM32F070F6P.hex`
- `STM32F070F6P.bin`

## Flash

Using the VS Code task:

```text
Flash (OpenOCD)
```

Or manually with OpenOCD:

```sh
openocd -s C:/msys64/ucrt64/share/openocd/scripts ^
  -f interface/stlink.cfg ^
  -f target/stm32f0x.cfg ^
  -c "program build/STM32F070F6P.elf verify reset exit"
```

## Debug

The VS Code Cortex-Debug launch configurations are:

- `F070F6 Debug (OpenOCD + ST-LINK)`
- `F070F6 Flash + Auto-Run`

Both configurations build `build/STM32F070F6P.elf` before launching.

## Firmware Notes

- The active app path is in `app_run()`.
- `read_adc_raw_2ch()` reads PA1 and PA2 sequentially.
- `servo_direct_position_control_CH1()` maps PA1 directly to TIM14 pulse width.
- PA2 is currently mapped directly to `TIM16->CCR1` in `app_run()`.
- `stepper_control()` exists but is currently commented out in the main loop.
- Alternate servo modes exist in `servo.c` but are not active in the main loop.
- PWM timing assumes an 8 MHz system clock and a 1 MHz timer clock.

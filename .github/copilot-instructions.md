# Copilot instructions

## Project overview

This repository contains firmware for a four-channel logic analyzer built for the STM32G431KB. The intended flow is to acquire digital signals, decode UART/SPI/I2C, and display them on the ILI9341 touchscreen; see `README.md` for the project scope and current status.

The firmware is split across three layers:

- `app/` contains the application, UI, protocol handling, and shared utilities. `app/main.c` initializes HAL and board services, then repeatedly calls `Program_Update()` with the HAL millisecond tick.
- `core/` contains STM32 startup, interrupt handlers, system support, and the linker script. `drivers/` contains STM32 HAL and board/peripheral drivers.
- `test_arduino/test_arduino_firmware/` is a separate PlatformIO Arduino sketch that periodically transmits a fixed UART frame; it is a hardware stimulus tool, not a unit-test suite.

The top-level flow is coordinated by the state machine in `app/program/program.c`. `Program_t` in `app/program/program.h` owns the main and sub-state machines, protocol selection, and channel assignments. Screen and protocol workflows are split into paired modules under `app/program/`; display rendering is under `app/display/`, while GPIO channel acquisition and UART event capture are under `app/sensors/` and `app/signals/`.

## Build and validation

- **STM32 firmware:** Import the repository as an STM32CubeIDE project and build the `Debug` configuration. The same target is built in `.github/workflows/main.yml` using `xanderhendriks/action-build-stm32cubeide@v17.0` with target `STM32G431_AnalyseurLogique/Debug`.
- **Arduino UART stimulus firmware:** `pio run -d test_arduino/test_arduino_firmware`
- **Doxygen documentation:** `doxygen Doxyfile` (requires Doxygen and Graphviz; output goes to `documentation/doxygen`).

There is no unit-test suite or configured lint command in the repository. The Arduino sketch is built as firmware and does not provide individual test cases.

## Codebase conventions

- Application state machines use the shared `StateMachine_t` API (`SM_Init`, `SM_SetState`, `SM_ConsumeStateChange`, and related helpers). State handlers are non-blocking `*_Update(program, now_ms)` functions called repeatedly from the main loop; use the passed millisecond tick for timeouts rather than adding blocking delays.
- Stateful application features generally expose paired `*_Init()` / `*_Update()` functions in matching `.h` and `.c` files. Sub-state machines and their data belong in the shared `Program_t` when coordinated by the main program state machine.
- Keep protocol/channel assignments consistent across the `Protocol`, `All_Signal`, and `Channels` enums in `app/utils/utils.h`, the fields in `Program_t`, and the hardware input mapping in `app/sensors/get_data_channels/get_data_channels.h`.
- `app/config.h` controls optional BSP/peripheral features with `USE_*` macros and related pin/peripheral definitions. Check it alongside the relevant driver and channel mapping before changing hardware configuration.
- Follow the existing module API pattern: declarations in the module header, definitions in its source file, and module-prefixed public functions (for example `Program_`, `SM_`, or `GET_UART_`). Use the existing `Execution_State` result values and `LOGS_*` logging helpers for application operations and failures.
- Treat `drivers/stm32g4xx_hal/` and bundled third-party libraries as vendor code; keep application-specific behavior in `app/` or the appropriate board-support driver.

# STM32F407 LED UART example + Device Tree

What you get:
- `stm32f407.dts` - base device tree source describing USART2 and GPIOD + gpio-leds nodes.
- `leds-overlay.dts` - simple overlay that modifies LED0 default state.
- `app.c` - bare-metal UART shell for toggling GPIOD LEDs (pins 12-15).
- `linker.ld` - simple linker script.
- `libfdt.c/.h` - stubbed minimal files (NOT a full libfdt).
- `Makefile` - builds the application and compiles the DTS to DTB/DTBO using `dtc`.

Notes:
- This project is a minimal example to get you started. It does **not** include a working runtime device-tree parser.
- To parse the DTB at runtime you'll need a proper `libfdt` implementation (from e.g. U-Boot/dtc) and adapt code to locate and parse the DT.
- The UART pinmux (AF settings) and clock setup are simplified; for a production-ready port you'll need to configure AF registers for PA2/PA3 and set correct peripheral clocks.
- Build requirements: `arm-none-eabi-gcc` toolchain and `dtc` (device tree compiler). On Debian/Ubuntu: `sudo apt install gcc-arm-none-eabi device-tree-compiler`
- Flash the binary (`led_app.bin`) to your board using your preferred programmer (ST-Link/OpenOCD etc).

Commands supported over UART after boot:
- `list` - list LED pins
- `on <n>` - turn on LED on pin n (12..15)
- `off <n>` - turn off
- `toggle <n>` - toggle
- `blink <n> <ms>` - blink for short sequence


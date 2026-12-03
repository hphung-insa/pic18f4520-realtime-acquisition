# PIC18F4520 Bare-Metal Real-Time Control & Acquisition Firmware

Bare-metal embedded C firmware and low-level peripheral drivers developed for the **Microchip PIC18F4520** microcontroller (MPLAB X / XC8). The project is organized into two modular layers: interrupt-driven real-time HMI control and industrial bus communication (I2C, SPI, UART).

## Repository Structure

### 1. Real-Time HMI & Cooperative Multitasking (`01_hmi_control/`)
Non-blocking, interrupt-driven control system managing LED signaling animations, matrix keypad input, multiplexed 7-segment display, and analog speed regulation.

| Module | Role |
| :--- | :--- |
| `main.c` | System initialization and cooperative task scheduling |
| `timer.c` / `timer.h` | Hardware `Timer0` configuration (periodic timebase & interrupts) |
| `ADC.c` / `ADC.h` | Internal ADC acquisition for real-time potentiometer speed control |
| `clavier.c` / `clavier.h` | Matrix keypad scanning and debouncing |
| `7_segments.c` / `7_segments.h` | Multiplexed 7-segment display driver |
| `animations.c` / `animations.h` | LED sequence state machine |

### 2. Peripheral Drivers & Data Acquisition (`02_comm_acquisition/`)
Bare-metal register-level drivers interfacing external sensors, real-time clock, parallel LCD, and PC serial telemetry.

| Module | Protocol / Peripheral |
| :--- | :--- |
| `i2c.c` / `i2c.h`, `i2c_ds1307_rtc.c` | **I2C** master driver & DS1307 Real-Time Clock timestamping |
| `spi.c` / `spi.h`, `spi_mcp3204_temp.c` | **SPI** driver & external 12-bit ADC (MCP3204) temperature acquisition |
| `usart_telemetry.c` | **UART** serial telemetry to PC terminal with flow control (RTS/XON) |
| `LCD.c` / `LCD.h`, `lcd_demo.c` | Alphanumeric LCD parallel interface driver |

### 3. Reference Datasheets (`docs/`)
* [DS1307 – 64 x 8 Serial I2C Real-Time Clock](docs/DS1307.pdf)
* [MCP3204 – 12-Bit A/D Converter with SPI Serial Interface](docs/MCP3204.pdf)

## Build Environment
* **MCU:** Microchip PIC18F4520
* **Toolchain:** MPLAB X IDE + XC8 Compiler
* **Note:** Standard vendor device headers (`pic18f4520.h` / `xc.h`) are excluded from version control and provided automatically by the XC8 toolchain.
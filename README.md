
# STM32F4 Sensor & Comms (Production) – Sprint 1

This repository is structured for a real MCU project targeting **STM32F407** with **FreeRTOS-style** tasking (host-sim cooperative loop here), **UART DMA-style ring buffer** for a CLI, **I²C sensor service (BME280)** with full compensation math, and a **flash-backed KV store**.

The code builds **on host** (Linux/macOS/WSL) via CMake to validate logic and unit tests. On target, you only replace the `bsp/hal_port.*` functions with STM32 HAL calls and compile with your toolchain.

## Build (host)
```bash
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure
./build/app
```

## Folder layout
- `bsp/` – MCU hardware abstraction points (`hal_port.*`) and a portable timebase.
- `lib/` – ring buffer, TLV, CRC32, formatting.
- `drivers/` – UART DMA-like RX/TX ring, I²C bus shim.
- `sensors/` – BME280 full compensation (
  temperature/pressure/humidity) and a host simulator.
- `services/` – CLI, KV store over TLV log.
- `app/` – main loop wiring services.
- `tests/` – unit tests for ring buffer, BME280 math, KV.

### Porting to STM32 HAL
Implement `hal_port_uart_tx`, `hal_port_uart_dma_rx_start`, `hal_port_i2c_read`, `hal_port_i2c_write`, `hal_port_flash_erase`, `hal_port_flash_program`, `hal_port_time_ms` with STM32 HAL calls.

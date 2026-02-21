
cmake_minimum_required(VERSION 3.16)
project(STM32F4_SensorComms_Prod C)
set(CMAKE_C_STANDARD 11)

add_library(core
  lib/ringbuf.c
  lib/crc32.c
  lib/tlv.c
  lib/mini_printf.c
  bsp/hal_port.c
  drivers/uart_dma.c
  drivers/i2c_bus.c
  services/kv.c
  services/cli.c
  sensors/bme280.c
  sensors/bme280_sim.c)

target_include_directories(core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/bsp
  ${CMAKE_CURRENT_SOURCE_DIR}/lib
  ${CMAKE_CURRENT_SOURCE_DIR}/drivers
  ${CMAKE_CURRENT_SOURCE_DIR}/services
  ${CMAKE_CURRENT_SOURCE_DIR}/sensors)

add_executable(app app/main.c)
target_link_libraries(app core)

enable_testing()
add_executable(test_ring tests/test_ring.c lib/ringbuf.c)
add_executable(test_bme tests/test_bme280.c lib/crc32.c sensors/bme280.c)
add_executable(test_kv  tests/test_kv.c lib/tlv.c services/kv.c)

target_include_directories(test_ring PUBLIC lib)
TARGET_INCLUDE_DIRECTORIES(test_bme PUBLIC sensors lib)
TARGET_INCLUDE_DIRECTORIES(test_kv  PUBLIC services lib)

add_test(NAME ring COMMAND test_ring)
add_test(NAME bme  COMMAND test_bme)
add_test(NAME kv   COMMAND test_kv)

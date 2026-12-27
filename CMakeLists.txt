cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(pico_test C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)


pico_sdk_init()

add_executable(pico_test
    letter.cpp
)

target_link_libraries(pico_test
    pico_stdlib
)

pico_add_extra_outputs(pico_test)

pico_enable_stdio_usb(pico_test 1)
pico_enable_stdio_uart(pico_test 0)

pico_add_extra_outputs(pico_test)
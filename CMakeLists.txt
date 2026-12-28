cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(pico_test C CXX ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)


pico_sdk_init()

add_executable(sort EXCLUDE_FROM_ALL
    sort.cpp
)

add_executable(letter EXCLUDE_FROM_ALL
    letter.cpp
)

target_link_libraries(sort
    pico_stdlib
    pico_rand
    pico_status_led
)

target_link_libraries(letter
    pico_stdlib
)

pico_add_extra_outputs(sort)
pico_add_extra_outputs(letter)

pico_enable_stdio_usb(sort 1)
pico_enable_stdio_uart(sort 0)
pico_enable_stdio_usb(letter 1)
pico_enable_stdio_uart(letter 0)
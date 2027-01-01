cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico2_w)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(pico_test C CXX ASM)

set(CMAKE_CXX_USE_RESPONSE_FILE_FOR_OBJECTS 0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)


pico_sdk_init()



add_executable(letter EXCLUDE_FROM_ALL
    src/letter.cpp
)

add_executable(sort EXCLUDE_FROM_ALL
    src/sort.cpp
)

add_executable(lcd EXCLUDE_FROM_ALL
    src/main.cpp
    src/lcd.cpp
)

add_executable(wifi EXCLUDE_FROM_ALL
    src/wifi.cpp
)

target_include_directories(wifi PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(letter
    pico_stdlib
)

target_link_libraries(sort
    pico_stdlib
    pico_rand
    pico_status_led
)

target_link_libraries(lcd
    pico_stdlib
    pico_rand
    pico_time
    pico_status_led
    hardware_spi
)

target_link_libraries(wifi
    pico_stdlib
    pico_cyw43_arch_lwip_threadsafe_background
)

pico_add_extra_outputs(sort)
pico_add_extra_outputs(letter)
pico_add_extra_outputs(lcd)
pico_add_extra_outputs(wifi)

pico_enable_stdio_usb(sort 1)
pico_enable_stdio_uart(sort 0)

pico_enable_stdio_usb(letter 1)
pico_enable_stdio_uart(letter 0)

pico_enable_stdio_usb(lcd 1)
pico_enable_stdio_uart(lcd 0)

pico_enable_stdio_usb(wifi 1)
pico_enable_stdio_uart(wifi 0)
#include <stdio.h>
#include <iostream>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "wifi_credentials.hpp"

int main() {
    stdio_init_all();

    if (cyw43_arch_init()) {
        return 1;
    }

    cyw43_arch_enable_sta_mode();

    int result = cyw43_arch_wifi_connect_timeout_ms(
        WIFI_SSID,
        WIFI_PASSWORD,
        CYW43_AUTH_WPA2_AES_PSK,
        30000
    );

    if (result != 0) {
        return 1;
    }

    while (true) {
        std::cout << "Connected!\n";
        sleep_ms(1000);
    }

    cyw43_arch_deinit();
}
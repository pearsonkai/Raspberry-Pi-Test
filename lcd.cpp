#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "pico/rand.h"
#include "pico/status_led.h"
#include "hardware/spi.h"
#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <vector>

#define LCD_SPI spi1
#define LCD_CS_PIN 9
#define LCD_DC_PIN 8

using Colour565 = uint16_t;
constexpr Colour565 RED = 0b1111100000000000;
constexpr Colour565 BLUE = 0b0000011111100000;
constexpr Colour565 GREEN = 0b0000000000011111;

static inline void write_cmd(uint8_t cmd) {
    gpio_put(LCD_DC_PIN, 0);
    gpio_put(LCD_CS_PIN, 0);
    spi_write_blocking(LCD_SPI, &cmd, 1);
    gpio_put(LCD_CS_PIN, 1);
}

static inline void write_data(const uint8_t *buf, size_t len) {
    gpio_put(LCD_DC_PIN, 1);
    gpio_put(LCD_CS_PIN, 0);
    spi_write_blocking(LCD_SPI, buf, len);
    gpio_put(LCD_CS_PIN, 1);
}

void draw_pixel(uint16_t x, uint16_t y, Colour565 color565) {
    // Adjust for Waveshare 1.8" panel RAM offset (horizontal orientation)
    uint16_t x_adj = x + 1;
    uint16_t y_adj = y + 2;

    write_cmd(0x2A); // CASET
    uint8_t col_data[4] = {0, (uint8_t)x_adj, 0, (uint8_t)x_adj};
    write_data(col_data, 4);

    write_cmd(0x2B); // RASET
    uint8_t row_data[4] = {0, (uint8_t)y_adj, 0, (uint8_t)y_adj};
    write_data(row_data, 4);

    write_cmd(0x2C); // RAMWR
    uint8_t pixel[2] = {(uint8_t)(color565 >> 8), (uint8_t)(color565 & 0xFF)};
    write_data(pixel, 2);
}

int main() {
    draw_pixel(15,15,RED);

    return 0;
}
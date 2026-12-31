#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "pico/rand.h"
#include "pico/status_led.h"

#include "hardware/spi.h"
#include "hardware/flash.h"

#include <cstdlib>
#include <cstdint>
#include <iostream>
#include <vector>

#define BMP_OFFSET 0x380000

#define LCD_SPI spi1

#define LCD_DC_PIN 8 // data command
#define LCD_CS_PIN 9 // chip select
#define LCD_SCK_PIN 10 // serial clock 
#define LCD_MOSI_PIN 11 // spi pin
#define LCD_RST_PIN 12 // reset
#define LCD_BL_PIN 13 // backlight

using Colour565 = uint16_t;
using Colour888 = uint32_t;

constexpr Colour565 RED = 0b1111100000000000;
constexpr Colour565 GREEN = 0b0000011111100000;
constexpr Colour565 BLUE = 0b0000000000011111;
constexpr uint16_t LCD_WIDTH = 160;
constexpr uint16_t LCD_HEIGHT = 128;
constexpr uint16_t LCD_X_OFFSET = 1;
constexpr uint16_t LCD_Y_OFFSET = 2;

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

static void write_register(uint8_t cmd, const uint8_t *data, size_t len) {
    write_cmd(cmd);
    write_data(data, len);
}

void lcd_pin_init() {
    gpio_init(LCD_CS_PIN);
    gpio_put(LCD_CS_PIN, 1);
    gpio_set_dir(LCD_CS_PIN, GPIO_OUT);

    gpio_init(LCD_DC_PIN);
    gpio_put(LCD_DC_PIN, 1);
    gpio_set_dir(LCD_DC_PIN, GPIO_OUT);

    gpio_init(LCD_BL_PIN);
    gpio_put(LCD_BL_PIN, 1);
    gpio_set_dir(LCD_BL_PIN, GPIO_OUT);

    gpio_set_function(LCD_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(LCD_MOSI_PIN, GPIO_FUNC_SPI);
}

void lcd_hardware_reset() {
    gpio_init(LCD_RST_PIN);
    gpio_put(LCD_RST_PIN, 1);
    gpio_set_dir(LCD_RST_PIN, GPIO_OUT);

    sleep_ms(100);
    gpio_put(LCD_RST_PIN, 0);
    sleep_ms(100);
    gpio_put(LCD_RST_PIN, 1);
    sleep_ms(100);
}

void lcd_init() {
    lcd_pin_init();
    lcd_hardware_reset();

    static constexpr uint8_t frame_rate_1[] = {0x01, 0x2C, 0x2D};
    static constexpr uint8_t frame_rate_3[] = {0x01, 0x2C, 0x2D, 0x01, 0x2C, 0x2D};
    static constexpr uint8_t inversion[] = {0x07};
    static constexpr uint8_t power_0[] = {0xA2, 0x02, 0x84};
    static constexpr uint8_t power_1[] = {0xC5};
    static constexpr uint8_t power_2[] = {0x0A, 0x00};
    static constexpr uint8_t power_3[] = {0x8A, 0x2A};
    static constexpr uint8_t power_4[] = {0x8A, 0xEE};
    static constexpr uint8_t vcom[] = {0x0E};
    static constexpr uint8_t gamma_positive[] = {
        0x0F, 0x1A, 0x0F, 0x18, 0x2F, 0x28, 0x20, 0x22,
        0x1F, 0x1B, 0x23, 0x37, 0x00, 0x07, 0x02, 0x10
    };
    static constexpr uint8_t gamma_negative[] = {
        0x0F, 0x1B, 0x0F, 0x17, 0x33, 0x2C, 0x29, 0x2E,
        0x30, 0x30, 0x39, 0x3F, 0x00, 0x07, 0x03, 0x10
    };
    static constexpr uint8_t test_command[] = {0x01};
    static constexpr uint8_t ram_power_save[] = {0x00};
    static constexpr uint8_t pixel_format[] = {0x05};
    static constexpr uint8_t scan_direction[] = {0x60};

    write_register(0xB1, frame_rate_1, sizeof(frame_rate_1));
    write_register(0xB2, frame_rate_1, sizeof(frame_rate_1));
    write_register(0xB3, frame_rate_3, sizeof(frame_rate_3));
    write_register(0xB4, inversion, sizeof(inversion));
    write_register(0xC0, power_0, sizeof(power_0));
    write_register(0xC1, power_1, sizeof(power_1));
    write_register(0xC2, power_2, sizeof(power_2));
    write_register(0xC3, power_3, sizeof(power_3));
    write_register(0xC4, power_4, sizeof(power_4));
    write_register(0xC5, vcom, sizeof(vcom));
    write_register(0xE0, gamma_positive, sizeof(gamma_positive));
    write_register(0xE1, gamma_negative, sizeof(gamma_negative));
    write_register(0xF0, test_command, sizeof(test_command));
    write_register(0xF6, ram_power_save, sizeof(ram_power_save));
    write_register(0x3A, pixel_format, sizeof(pixel_format));
    write_register(0x36, scan_direction, sizeof(scan_direction));

    sleep_ms(200);
    write_cmd(0x11);
    sleep_ms(120);
    write_cmd(0x29);
}


void draw_pixel(uint16_t x, uint16_t y, Colour565 color565) {
    uint16_t x_adj = x + LCD_X_OFFSET;
    uint16_t y_adj = y + LCD_Y_OFFSET;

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

void fill_screen(Colour565 colour) {
    const uint8_t col_data[4] = {0, static_cast<uint8_t>(LCD_X_OFFSET), 0, static_cast<uint8_t>(LCD_X_OFFSET + LCD_WIDTH - 1)};
    const uint8_t row_data[4] = {0, static_cast<uint8_t>(LCD_Y_OFFSET), 0, static_cast<uint8_t>(LCD_Y_OFFSET + LCD_HEIGHT - 1)};
    uint8_t row[LCD_WIDTH * 2];

    write_cmd(0x2A);
    write_data(col_data, sizeof(col_data));
    write_cmd(0x2B);
    write_data(row_data, sizeof(row_data));
    write_cmd(0x2C);

    for (uint16_t x = 0; x < LCD_WIDTH; ++x) {
        row[x * 2] = static_cast<uint8_t>(colour >> 8);
        row[x * 2 + 1] = static_cast<uint8_t>(colour & 0xFF);
    }

    gpio_put(LCD_DC_PIN, 1);
    gpio_put(LCD_CS_PIN, 0);
    for (uint16_t y = 0; y < LCD_HEIGHT; ++y) {
        spi_write_blocking(LCD_SPI, row, sizeof(row));
    }
    gpio_put(LCD_CS_PIN, 1);
}

Colour565 convert(Colour888 value) {
    uint8_t r = (value >> 16) & 0xFF;
    uint8_t g = (value >> 8)  & 0xFF;
    uint8_t b = value & 0xFF;

    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

static uint16_t read_u16_le(const uint8_t *data) {
    return static_cast<uint16_t>(data[0]) |
           (static_cast<uint16_t>(data[1]) << 8);
}

static uint32_t read_u32_le(const uint8_t *data) {
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[3]) << 24);
}

void display_bmp(const uint8_t *bmp, bool top_down) {
    const uint8_t col_data[4] = {0, static_cast<uint8_t>(LCD_X_OFFSET), 0, static_cast<uint8_t>(LCD_X_OFFSET + LCD_WIDTH - 1)};
    const uint8_t row_data[4] = {0, static_cast<uint8_t>(LCD_Y_OFFSET), 0, static_cast<uint8_t>(LCD_Y_OFFSET + LCD_HEIGHT - 1)};
    uint8_t row[LCD_WIDTH * 2];
    constexpr uint32_t BMP_ROW_BYTES = (LCD_WIDTH * 3 + 3) & ~3;

    write_cmd(0x2A);
    write_data(col_data, sizeof(col_data));
    write_cmd(0x2B);
    write_data(row_data, sizeof(row_data));
    write_cmd(0x2C);

    for (uint16_t y = 0; y < LCD_HEIGHT; ++y) {
        const uint16_t source_y = top_down ? y : LCD_HEIGHT - 1 - y;
        const uint8_t *source_row = bmp + source_y * BMP_ROW_BYTES;

        for (uint16_t x = 0; x < LCD_WIDTH; ++x) {
            const uint8_t *pixel = source_row + x * 3;
            const Colour888 colour888 =
                (static_cast<uint32_t>(pixel[2]) << 16) |
                (static_cast<uint32_t>(pixel[1]) << 8) |
                static_cast<uint32_t>(pixel[0]);
            const Colour565 colour = convert(colour888);

            row[x * 2] = static_cast<uint8_t>(colour >> 8);
            row[x * 2 + 1] = static_cast<uint8_t>(colour & 0xFF);
        }
        gpio_put(LCD_DC_PIN, 1);
        gpio_put(LCD_CS_PIN, 0);
    
        spi_write_blocking(LCD_SPI, row, sizeof(row));
        gpio_put(LCD_CS_PIN, 1);
    }
}

int main() {
    stdio_init_all();
    
    spi_init(LCD_SPI, 10000000);
    spi_set_format(LCD_SPI, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    lcd_init();

    // picotool load -v media/rasp-24bit.bmp -t bin -o 0x10380000 <-- run this file to flash the bmp into the pico instead of dragging in...
    const uint8_t * bmp_location = reinterpret_cast<const uint8_t*>(XIP_BASE + BMP_OFFSET);

    const uint32_t pixel_offset = read_u32_le(bmp_location + 10);
    const int32_t width = static_cast<int32_t>(read_u32_le(bmp_location + 18));
    const int32_t height = static_cast<int32_t>(read_u32_le(bmp_location + 22));

    display_bmp(bmp_location + pixel_offset, false);


    
    constexpr uint8_t BUTTON_PIN = 16;
    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    bool button_down = false;
    while(true) {
        button_down = !gpio_get(BUTTON_PIN);
        gpio_put(LCD_BL_PIN, !button_down);
    }

    return 0;
}

/*
gpio_init(LED_PIN);
gpio_set_dir(LED_PIN, GPIO_OUT);
gpio_pull_up(BUTTON_PIN);
!gpio_get(BUTTON_PIN);
gpio_put(LED_PIN, pressed);
*/
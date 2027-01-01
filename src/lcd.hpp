#ifndef LCD_H
#define LCD_H

#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "pico/rand.h"
#include "pico/status_led.h"
#include "pico/time.h"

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
constexpr Colour565 WHITE = 0b1111111111111111;

constexpr uint16_t LCD_WIDTH = 160;
constexpr uint16_t LCD_HEIGHT = 128;
constexpr uint16_t LCD_X_OFFSET = 1;
constexpr uint16_t LCD_Y_OFFSET = 2;

void lcd_init();

Colour565 convert(Colour888 value);
static uint16_t read_u16_le(const uint8_t *data);
uint32_t read_u32_le(const uint8_t *data);

void draw_pixel(uint16_t x, uint16_t y, Colour565 color565);
void fill_screen(Colour565 colour);
void display_bmp(const uint8_t *bmp, bool top_down);

#endif
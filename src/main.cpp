#include "lcd.hpp"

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
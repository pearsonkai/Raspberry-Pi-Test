#include "lcd.hpp"

#define LEFT_PIN 2
#define RIGHT_PIN 1
#define JUMP_PIN 0

struct AABB {
    uint8_t x;
    uint8_t y;
    uint8_t width;
    uint8_t height;
};

struct Character {
    AABB box;
    float vx;
    float vy;
};

void draw_AABB(const AABB & box, Colour565 colour) {
    for(uint8_t i = box.y - box.height; i < box.y; i++) {
        for(uint8_t j = box.x; j < box.x + box.width; j++) {
            draw_pixel(j, i, colour);
        }
    }
}

void apply_physics(Character & character) {
    character.box.y += static_cast<int8_t>(character.vy); 
    character.box.x += static_cast<int8_t>(character.vx); 

    if(character.box.x < 0) {character.box.x = 1; }
    if(character.box.x > LCD_WIDTH) {character.box.x = LCD_WIDTH - 1; }

    if(character.box.y > LCD_HEIGHT) {
        character.box.y = LCD_HEIGHT;
        character.vy = 0;
    }

    character.vy += 0.3;
}

int gameloop() {
    Character myCharacter {15,30,3,7};

    while(true) {
        if(!gpio_get(JUMP_PIN) && myCharacter.box.y == LCD_HEIGHT) {
            myCharacter.vy = -5;
        }
        myCharacter.vx = 0;
        if(!gpio_get(LEFT_PIN)) {
            myCharacter.vx -= 2;
        }
        if(!gpio_get(RIGHT_PIN)) {
            myCharacter.vx += 2;
        }
        
        apply_physics(myCharacter);

        fill_screen(WHITE);
        draw_AABB(myCharacter.box, RED);
    }

    return 0;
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

    
    auto init = [](int pin) -> void {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_IN);
        gpio_pull_up(pin);
    };
    init(LEFT_PIN);
    init(RIGHT_PIN);
    init(JUMP_PIN);
    

    gameloop();

    return 0;
}
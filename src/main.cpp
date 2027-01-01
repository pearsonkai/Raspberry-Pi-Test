#include "lcd.hpp"

#define LEFT_PIN 2
#define RIGHT_PIN 1
#define JUMP_PIN 0

absolute_time_t last_time = get_absolute_time();

struct AABB {
    uint8_t x;
    uint8_t y;
    uint8_t width;
    uint8_t height;

    AABB(uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
    }
};

struct Character {
    AABB box;
    float x;
    float y;
    float vx;
    float vy;

    void update_pos() {
        box.x = static_cast<uint8_t>(x);
        box.y = static_cast<uint8_t>(y);
    }
};

void draw_AABB(const AABB & box, Colour565 colour) {
    for(uint8_t i = box.y - box.height; i < box.y; i++) {
        for(uint8_t j = box.x; j < box.x + box.width; j++) {
            draw_pixel(j, i, colour);
        }
    }
}

void apply_physics(Character & character, const std::vector<AABB>& environment, int64_t delta) {
    character.y += character.vy * (static_cast<float>(delta) * 1e-6f); 
    character.x += character.vx * (static_cast<float>(delta) * 1e-6f); 
    character.vy += 9.8 * (static_cast<float>(delta) * 1e-6f);

    if(character.box.x < 0) {character.box.x = 1; }
    if(character.box.x > LCD_WIDTH) {character.box.x = LCD_WIDTH; }

    if(character.box.y > LCD_HEIGHT - 1 && character.vy > 0) {
        character.box.y = LCD_HEIGHT;
        character.vy = 0;
    }
    
}

int gameloop() {
    Character character = {AABB(15,30,3,7),0,0};
    std::vector<AABB> environment;
    environment.push_back(AABB(LCD_WIDTH/2,LCD_HEIGHT,LCD_WIDTH/2,LCD_HEIGHT/2));

    constexpr float move_speed = 50;
    constexpr float jump_speed = 20;
    absolute_time_t now;
    int64_t dt_us;

    fill_screen(WHITE);
    for(AABB box : environment) {
        draw_AABB(box, GREEN);
    }

    while(true) {

        now = get_absolute_time();
        dt_us = absolute_time_diff_us(last_time, now);
        last_time = now;

        if(!gpio_get(JUMP_PIN) && character.box.y == LCD_HEIGHT) {
            character.vy = -jump_speed;
        }
        character.vx = 0;
        if(!gpio_get(LEFT_PIN)) {
            character.vx -= move_speed;
        }
        if(!gpio_get(RIGHT_PIN)) {
            character.vx += move_speed;
        }

        AABB temp = character.box;
        apply_physics(character, environment, dt_us);
        character.update_pos();

        draw_AABB(temp, WHITE);
        draw_AABB(character.box, RED);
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
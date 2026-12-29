#include "pico/stdlib.h"
#include "pico/stdio.h"
#include "pico/rand.h"
#include "pico/status_led.h"
#include <cstdlib>
#include <iostream>
#include <vector>

uint32_t * bubble(uint32_t * array, uint32_t size) {
    uint32_t temp;
    for(uint32_t j = 0; j < size - 1; j++) {    
        for(uint32_t i = 0; i < size - 1; i++) {
            if(array[i] > array[i + 1]) {
                temp = array[i];
                array[i] = array[i + 1];
                array[i + 1] = temp;
            }
        }
    }

    return array;
}

void print(uint32_t * array, uint32_t size) {
    std::cout << "[";
    for(int i = 0; i < size; i++) {
        std::cout << array[i];
        if(i != size - 1) {
            std::cout << ",";
        }
    }
    std::cout << "]\n" << std::flush;
}

int main() {
    stdio_init_all();
    if (!status_led_init()) {
        std::cerr << "Could not initialize status LED\n" << std::flush;
        return 1;
    }

    status_led_set_state(true);
    
    constexpr uint32_t NUM_VALUES = 300;
    uint32_t values[NUM_VALUES];

    while(true) {
        uint32_t input = 0;
        std::cin >> input;
        if(input == 0) {
            break;
        }
        
        for(uint32_t i = 0 ; i < NUM_VALUES; i++) {
            values[i] = get_rand_32() % 10000;
        }

        std::cout << "Initial Array: ";
        print(values, NUM_VALUES);
        
        bubble(values, NUM_VALUES);
        
        std::cout << "Sorted Array: " << std::flush;
        print(values, NUM_VALUES);
        
        
    }
    status_led_set_state(false);
    return 0;
}
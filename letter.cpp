#include "pico/stdlib.h"
#include <cstdlib>
#include <iostream>
#include <string>

struct Letter {
    std::string author;
    std::string message;

    void print();
};

void Letter::print() {
    std::cout << author << '\n' << message << '\n' << std::flush;
    return;
}

int main() {
    stdio_init_all();

    Letter myLetter;

    sleep_ms(3000);
    while (true) {
        std::cout << "Name of author: ";
        std::getline(std::cin, myLetter.author);
        std::cout << std::endl << "Message body:" << std::endl;
        std::getline(std::cin, myLetter.message);
        
        myLetter.print();

        sleep_ms(1000);
    }

    return 0;
}
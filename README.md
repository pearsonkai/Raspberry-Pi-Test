# Raspberry Pi Test

Started: December 26th, 2026  

## 📝 About
This is a small repository to test the capabilities of a Raspberry Pi Pico 2 W.

## Test Source Files

### letter.cpp
Letter is a simple program interfaced through a Serial Monitor that creates a struct of a Letter and uses methods of that letter.

### sort.cpp
Sort impliments a Bubble Sort algorithm through a Serial Monitor to sort an array of randomly generated unsigned integers.

### lcd.cpp
LCD is a small API for interacting with a Waveshare 1.8inch 128 * 160 pixel LCD display - ST7735S driver. My specific LCD is a HAT for the Pico 2. Implimentation may differ between LCDs. The current code displays a black screen with 1 red pixel. 

Connecting GPIO16 to GND turns the backlight off.

## 📩 Contact
Author: Kai Pearson  
Email: kaipearson@dal.ca  
GitHub: [pearsonkai](https://github.com/pearsonkai)
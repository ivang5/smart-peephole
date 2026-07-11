#pragma once

#include "driver/spi_master.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 320

#define LCD_PIXEL_CLOCK_HZ (40 * 1000 * 1000)

#define LCD_HOST SPI2_HOST

#define LCD_PIN_MOSI 38
#define LCD_PIN_SCLK 39

#define LCD_PIN_CS 45
#define LCD_PIN_DC 42

#define LCD_PIN_RST 0
#define LCD_PIN_BL 1
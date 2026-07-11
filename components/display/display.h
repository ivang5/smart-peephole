#pragma once

#include <stdint.h>

#include "esp_err.h"

esp_err_t display_init(void);

esp_err_t display_draw_bitmap(
    const void *pixels,
    uint16_t width,
    uint16_t height);
#include <stdio.h>

#include "esp_log.h"
static const char *TAG = "system";

void system_init(void)
{
    ESP_LOGI(TAG, "System initialized.");
}

void system_startup(void)
{
    ESP_LOGI(TAG, "Smart Peephole starting.");
}
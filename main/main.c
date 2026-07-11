#include <stdio.h>

#include "system.h"
#include "camera.h"
#include "display.h"

#include "esp_log.h"

static const char *TAG = "main";

void app_main(void)
{
    system_startup();
    system_init();

    ESP_ERROR_CHECK(camera_init());
    ESP_ERROR_CHECK(display_init());

    camera_fb_t *fb = camera_capture();

    if (fb == NULL)
    {
        ESP_LOGE(TAG, "Failed to capture image.");
        return;
    }

    camera_print_info(fb);

    ESP_ERROR_CHECK(
        display_draw_bitmap(
            fb->buf,
            fb->width,
            fb->height));

    camera_release(fb);
    ESP_LOGI(TAG, "Framebuffer released.");
}
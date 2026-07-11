#include "camera.h"
#include "camera_pins.h"

#include "esp_log.h"
#include "esp_camera.h"
#include "esp_err.h"

static const char *TAG = "camera";
static camera_fb_t *current_frame = NULL;

esp_err_t camera_init(void)
{
    camera_config_t config = {
        .pin_pwdn = PWDN_GPIO_NUM,
        .pin_reset = RESET_GPIO_NUM,

        .pin_xclk = XCLK_GPIO_NUM,

        .pin_sccb_sda = SIOD_GPIO_NUM,
        .pin_sccb_scl = SIOC_GPIO_NUM,

        .pin_d0 = Y2_GPIO_NUM,
        .pin_d1 = Y3_GPIO_NUM,
        .pin_d2 = Y4_GPIO_NUM,
        .pin_d3 = Y5_GPIO_NUM,
        .pin_d4 = Y6_GPIO_NUM,
        .pin_d5 = Y7_GPIO_NUM,
        .pin_d6 = Y8_GPIO_NUM,
        .pin_d7 = Y9_GPIO_NUM,

        .pin_vsync = VSYNC_GPIO_NUM,
        .pin_href = HREF_GPIO_NUM,
        .pin_pclk = PCLK_GPIO_NUM,

        .xclk_freq_hz = CAMERA_XCLK_FREQ_HZ,

        .pixel_format = PIXFORMAT_RGB565,

        .frame_size = FRAMESIZE_QVGA,

        .fb_count = 1,

        .fb_location = CAMERA_FB_IN_PSRAM,

        .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
    };

    ESP_LOGI(TAG, "Initializing camera...");

    esp_err_t err = esp_camera_init(&config);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Camera initialization failed: %s", esp_err_to_name(err));
        return err;
    }

    ESP_LOGI(TAG, "Camera initialized successfully.");

    return ESP_OK;
}

camera_fb_t *camera_capture(void)
{
    return esp_camera_fb_get();
}

void camera_release(camera_fb_t *fb)
{
    if (fb == NULL)
    {
        return;
    }

    esp_camera_fb_return(fb);

    if (fb == current_frame)
    {
        current_frame = NULL;
    }
}

void camera_print_info(camera_fb_t *fb)
{
    if (fb == NULL)
    {
        ESP_LOGE(TAG, "Framebuffer is NULL.");
        return;
    }

    ESP_LOGI(TAG, "Framebuffer info:");
    ESP_LOGI(TAG, "Width: %d", fb->width);
    ESP_LOGI(TAG, "Height: %d", fb->height);
    ESP_LOGI(TAG, "Length: %zu bytes", fb->len);
}
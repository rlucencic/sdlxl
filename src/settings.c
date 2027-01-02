#include "emu/log.h"
#include "emu/nvs.h"
#include "settings.h"

#define NAMESPACE   "atarixl"

static const char *TAG = "settings";

settings_t settings;

void settings_load(void)
{
    settings.model = XL_MODEL_800XL;
    settings.tv = XL_TV_PAL;
    settings.basic = 1;
    settings.joystick = 1;
    settings.artifacts = XL_ARTIFACT_OFF;
    settings.raw_cart = 0;

    nvs_handle_t h;
    if (nvs_open(NAMESPACE, NVS_READONLY, &h) != ESP_OK) {
        return;
    }
    uint8_t u8;
    if (nvs_get_u8(h, "model", &u8) == ESP_OK && u8 < XL_MODEL_COUNT) {
        settings.model = u8;
    }
    if (nvs_get_u8(h, "tv", &u8) == ESP_OK && u8 <= XL_TV_NTSC) {
        settings.tv = u8;
    }
    if (nvs_get_u8(h, "basic", &u8) == ESP_OK && u8 <= 1) {
        settings.basic = u8;
    }
    if (nvs_get_u8(h, "joystick", &u8) == ESP_OK && (u8 == 1 || u8 == 2)) {
        settings.joystick = u8;
    }
    if (nvs_get_u8(h, "artifacts", &u8) == ESP_OK && u8 <= XL_ARTIFACT_BROWN_BLUE) {
        settings.artifacts = u8;
    }
    if (nvs_get_u8(h, "raw_cart", &u8) == ESP_OK && u8 < XL_RAW_CART_COUNT) {
        settings.raw_cart = u8;
    }
    nvs_close(h);
    xl_cart_raw_type(settings.raw_cart);
}

void settings_save(void)
{
    nvs_handle_t h;
    if (nvs_open(NAMESPACE, NVS_READWRITE, &h) != ESP_OK) {
        EMU_LOGW(TAG, "can't open NVS");
        return;
    }
    nvs_set_u8(h, "model", settings.model);
    nvs_set_u8(h, "tv", settings.tv);
    nvs_set_u8(h, "basic", settings.basic);
    nvs_set_u8(h, "joystick", settings.joystick);
    nvs_set_u8(h, "artifacts", settings.artifacts);
    nvs_set_u8(h, "raw_cart", settings.raw_cart);
    nvs_commit(h);
    nvs_close(h);
}

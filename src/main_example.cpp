/*
 * OpenXeneon – minimal example showing:
 *  - LVGL UI from JSON (via UiBuilder)
 *  - Receiving sensor data over USB Serial
 *  - Updating labels / bars live
 *
 * This is a reference sketch. Adapt the display/touch init to your specific board
 * (Waveshare, Sunton, Elecrow, etc.).
 */

#include <lvgl.h>
#include <Arduino.h>
#include "ui_builder.h"
#include "sensors.h"

// ---------- Board-specific display + touch init goes here ----------
// You must implement or include your panel driver (TFT_eSPI, LovyanGFX, vendor BSP, etc.)
// and register the LVGL display + input device.

static SensorReceiver sensors;
static UiBuilder uiBuilder;

// Simple fallback UI if you don't want to load a full JSON yet
static void createSimpleSensorUi()
{
    lv_obj_t* scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x1a1a1a), 0);

    // Status-style labels at the top
    lv_obj_t* cpuLbl = lv_label_create(scr);
    lv_label_set_text(cpuLbl, "CPU --°C");
    lv_obj_align(cpuLbl, LV_ALIGN_TOP_LEFT, 12, 10);
    lv_obj_set_style_text_color(cpuLbl, lv_color_hex(0xffffff), 0);

    lv_obj_t* gpuLbl = lv_label_create(scr);
    lv_label_set_text(gpuLbl, "GPU --°C");
    lv_obj_align(gpuLbl, LV_ALIGN_TOP_LEFT, 140, 10);
    lv_obj_set_style_text_color(gpuLbl, lv_color_hex(0xffffff), 0);

    // Simple usage bars
    lv_obj_t* cpuBar = lv_bar_create(scr);
    lv_obj_set_size(cpuBar, 200, 18);
    lv_obj_align(cpuBar, LV_ALIGN_TOP_LEFT, 12, 50);
    lv_bar_set_range(cpuBar, 0, 100);
    lv_bar_set_value(cpuBar, 0, LV_ANIM_OFF);

    lv_obj_t* gpuBar = lv_bar_create(scr);
    lv_obj_set_size(gpuBar, 200, 18);
    lv_obj_align(gpuBar, LV_ALIGN_TOP_LEFT, 12, 90);
    lv_bar_set_range(gpuBar, 0, 100);
    lv_bar_set_value(gpuBar, 0, LV_ANIM_OFF);

    // Wire them to the sensor receiver
    sensors.setCpuTempLabel(cpuLbl);
    sensors.setGpuTempLabel(gpuLbl);
    sensors.setCpuUsageBar(cpuBar);
    sensors.setGpuUsageBar(gpuBar);
}

void setup()
{
    Serial.begin(115200);
    delay(500);

    // ---- Initialize your display + touch + LVGL here ----
    // Example placeholders (replace with real board code):
    // display_init();
    // touch_init();
    // lv_init();
    // ... register display driver and indev ...

    sensors.begin();

    // Option A: simple hardcoded UI for quick testing
    createSimpleSensorUi();

    // Option B: later load from JSON
    // uiBuilder.buildFromJson(layoutJson);

    Serial.println("[OpenXeneon] UI ready, waiting for sensor data...");
}

void loop()
{
    lv_timer_handler();   // LVGL tick
    sensors.update();     // read USB serial and update UI
    delay(5);
}

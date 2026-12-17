/*
 * OpenXeneon – optional Arduino IDE entry point
 *
 * This .ino file lets you open the project in the Arduino IDE.
 * The real logic lives in the src/ modules:
 *   - ui_builder.h / ui_builder.cpp
 *   - sensors.h / sensors.cpp
 *
 * IMPORTANT:
 *   You must still add the display + touch initialization for your
 *   specific board (Waveshare, Sunton, Elecrow, etc.).
 *
 * How to use in Arduino IDE:
 *   1. Copy/symlink the files from src/ next to this .ino
 *      (or add them as tabs).
 *   2. Install libraries: lvgl, ArduinoJson, and your board display lib.
 *   3. Implement the board-specific init in setup().
 *   4. Select the correct ESP32-S3 board and port, then Upload.
 */

#include <lvgl.h>
#include <Arduino.h>
#include <ArduinoJson.h>

// Modules (place the corresponding .h/.cpp files in the sketch folder or as tabs)
#include "ui_builder.h"
#include "sensors.h"

// ---------- Global objects ----------
static SensorReceiver sensors;
static UiBuilder uiBuilder;

// ---------- Simple fallback UI (for testing sensors without full JSON) ----------
static void createSimpleSensorUi()
{
    lv_obj_t* scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x1a1a1a), 0);

    lv_obj_t* cpuLbl = lv_label_create(scr);
    lv_label_set_text(cpuLbl, "CPU --\xC2\xB0C");
    lv_obj_align(cpuLbl, LV_ALIGN_TOP_LEFT, 12, 10);
    lv_obj_set_style_text_color(cpuLbl, lv_color_hex(0xffffff), 0);

    lv_obj_t* gpuLbl = lv_label_create(scr);
    lv_label_set_text(gpuLbl, "GPU --\xC2\xB0C");
    lv_obj_align(gpuLbl, LV_ALIGN_TOP_LEFT, 140, 10);
    lv_obj_set_style_text_color(gpuLbl, lv_color_hex(0xffffff), 0);

    lv_obj_t* cpuBar = lv_bar_create(scr);
    lv_obj_set_size(cpuBar, 200, 18);
    lv_obj_align(cpuBar, LV_ALIGN_TOP_LEFT, 12, 50);
    lv_bar_set_range(cpuBar, 0, 100);

    lv_obj_t* gpuBar = lv_bar_create(scr);
    lv_obj_set_size(gpuBar, 200, 18);
    lv_obj_align(gpuBar, LV_ALIGN_TOP_LEFT, 12, 90);
    lv_bar_set_range(gpuBar, 0, 100);

    sensors.setCpuTempLabel(cpuLbl);
    sensors.setGpuTempLabel(gpuLbl);
    sensors.setCpuUsageBar(cpuBar);
    sensors.setGpuUsageBar(gpuBar);
}

void setup()
{
    Serial.begin(115200);
    delay(300);

    // ============================================================
    // TODO: Board-specific display + touch + LVGL initialization
    // ------------------------------------------------------------
    // Replace this section with the init code for your panel.
    // Examples:
    //   - Waveshare ESP32-S3-Touch-LCD-7
    //   - Sunton ESP32-8048S070
    //   - Elecrow CrowPanel 7"
    //
    // Typical steps:
    //   1. Initialize the display driver (TFT_eSPI, LovyanGFX, vendor BSP)
    //   2. Initialize the touch controller
    //   3. lv_init()
    //   4. Register LVGL display driver
    //   5. Register LVGL input device (touch)
    // ============================================================

    // Placeholder – remove once you add real board init
    Serial.println("[OpenXeneon] WARNING: No display/touch init yet");

    // Sensor receiver
    sensors.begin();

    // UI – simple test UI for now
    // Later you can switch to: uiBuilder.buildFromJson(layoutJson);
    createSimpleSensorUi();

    Serial.println("[OpenXeneon] Setup done. Waiting for sensor data over USB...");
}

void loop()
{
    lv_timer_handler();   // LVGL
    sensors.update();     // Read USB serial and update labels/bars
    delay(5);
}

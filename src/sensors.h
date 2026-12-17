#pragma once

#include <Arduino.h>
#include <lvgl.h>

struct SensorData {
    float cpu_temp  = 0;
    float cpu_usage = 0;
    float gpu_temp  = 0;
    float gpu_usage = 0;
    uint32_t timestamp = 0;
    bool valid = false;
};

class SensorReceiver {
public:
    void begin();
    void update();                     // call regularly from loop()

    const SensorData& data() const { return _data; }

    // Call these after the UI is built so we can update labels/bars
    void setCpuTempLabel(lv_obj_t* label);
    void setGpuTempLabel(lv_obj_t* label);
    void setCpuUsageBar(lv_obj_t* bar);
    void setGpuUsageBar(lv_obj_t* bar);

private:
    void handleLine(const String& line);
    void applyToUi();

    SensorData _data;
    String _buffer;

    lv_obj_t* _cpuTempLabel = nullptr;
    lv_obj_t* _gpuTempLabel = nullptr;
    lv_obj_t* _cpuUsageBar  = nullptr;
    lv_obj_t* _gpuUsageBar  = nullptr;
};

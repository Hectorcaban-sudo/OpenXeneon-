#include "sensors.h"
#include <ArduinoJson.h>

void SensorReceiver::begin()
{
    // USB CDC is already started by the board / Serial in most ESP32 Arduino setups.
    // We just prepare the buffer.
    _buffer.reserve(256);
    Serial.println("[SensorReceiver] Ready");
}

void SensorReceiver::update()
{
    while (Serial.available()) {
        char c = Serial.read();

        if (c == '\n') {
            if (_buffer.length() > 0) {
                handleLine(_buffer);
                _buffer = "";
            }
        }
        else if (c != '\r') {
            _buffer += c;

            // Prevent runaway buffer
            if (_buffer.length() > 512) {
                _buffer = "";
            }
        }
    }
}

void SensorReceiver::handleLine(const String& line)
{
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, line);

    if (err) {
        // Not every line has to be sensors (hello, status, etc.)
        return;
    }

    const char* type = doc["type"] | "";

    if (strcmp(type, "sensors") != 0) {
        return;
    }

    _data.cpu_temp  = doc["cpu_temp"]  | _data.cpu_temp;
    _data.cpu_usage = doc["cpu_usage"] | _data.cpu_usage;
    _data.gpu_temp  = doc["gpu_temp"]  | _data.gpu_temp;
    _data.gpu_usage = doc["gpu_usage"] | _data.gpu_usage;
    _data.timestamp = doc["timestamp"] | _data.timestamp;
    _data.valid = true;

    applyToUi();
}

void SensorReceiver::applyToUi()
{
    if (!_data.valid) return;

    char buf[32];

    if (_cpuTempLabel) {
        snprintf(buf, sizeof(buf), "CPU %.0f°C", _data.cpu_temp);
        lv_label_set_text(_cpuTempLabel, buf);
    }

    if (_gpuTempLabel) {
        snprintf(buf, sizeof(buf), "GPU %.0f°C", _data.gpu_temp);
        lv_label_set_text(_gpuTempLabel, buf);
    }

    if (_cpuUsageBar) {
        lv_bar_set_value(_cpuUsageBar, (int)_data.cpu_usage, LV_ANIM_OFF);
    }

    if (_gpuUsageBar) {
        lv_bar_set_value(_gpuUsageBar, (int)_data.gpu_usage, LV_ANIM_OFF);
    }
}

void SensorReceiver::setCpuTempLabel(lv_obj_t* label) { _cpuTempLabel = label; }
void SensorReceiver::setGpuTempLabel(lv_obj_t* label) { _gpuTempLabel = label; }
void SensorReceiver::setCpuUsageBar(lv_obj_t* bar)    { _cpuUsageBar  = bar; }
void SensorReceiver::setGpuUsageBar(lv_obj_t* bar)    { _gpuUsageBar  = bar; }

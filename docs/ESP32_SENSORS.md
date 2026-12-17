# ESP32 Side – Receiving Sensors

The panel receives live sensor data from the Windows agent over **USB Serial (CDC)**.

## Message format (Windows → ESP32)

```json
{
  "type": "sensors",
  "cpu_temp": 48.2,
  "cpu_usage": 27.4,
  "gpu_temp": 61.5,
  "gpu_usage": 35.1,
  "timestamp": 1734379200
}
```

One JSON object per line, terminated by `\n`.

## Firmware components

| File              | Role                                              |
|-------------------|---------------------------------------------------|
| `src/sensors.h`   | `SensorReceiver` class declaration                |
| `src/sensors.cpp` | Parses serial lines and updates LVGL objects      |
| `src/main_example.cpp` | Minimal example wiring UI + sensor receiver |

## How it works

1. `SensorReceiver::update()` is called from `loop()`.
2. It reads characters from `Serial` until a newline.
3. Complete lines are parsed with ArduinoJson.
4. If `type == "sensors"`, values are stored and pushed to the registered LVGL labels/bars.

## Wiring UI elements

After creating your labels and bars:

```cpp
sensors.setCpuTempLabel(cpuLabel);
sensors.setGpuTempLabel(gpuLabel);
sensors.setCpuUsageBar(cpuBar);
sensors.setGpuUsageBar(gpuBar);
```

The receiver will then keep them updated automatically.

## Integration with the JSON UI builder

Later the status bar items of type `"sensor"` (see `LAYOUT_SCHEMA.md`) can be automatically bound to the receiver. For now the example uses a simple hardcoded UI so you can test the data path quickly.

## Testing

1. Flash the ESP32 with the example (plus your board’s display/touch init).
2. Run the C# agent **as Administrator**.
3. Connect the ESP32 via USB.
4. You should see CPU/GPU values updating on the panel every ~2 seconds.

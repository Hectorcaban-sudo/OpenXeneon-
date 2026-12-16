# Sensors

The Windows agent periodically collects system metrics and sends them to the ESP32 over USB Serial.

## Message format

```json
{
  "type": "sensors",
  "cpu_usage": 27.4,
  "cpu_temp": 48.2,
  "gpu_usage": 35.0,
  "gpu_temp": 61.5,
  "timestamp": 1734379200
}
```

All numeric values are optional. The device should tolerate missing fields.

## Current implementation

| Metric       | Source                         | Status        |
|--------------|--------------------------------|---------------|
| `cpu_usage`  | `PerformanceCounter`           | Working       |
| `cpu_temp`   | Placeholder (0)                | Needs LHM     |
| `gpu_usage`  | Placeholder (0)                | Needs LHM     |
| `gpu_temp`   | Placeholder (0)                | Needs LHM     |

## Next improvement

Integrate **LibreHardwareMonitor** (or LibreHardwareMonitorLib) to obtain real:

- CPU package temperature
- GPU core temperature
- GPU utilization
- Optional: RAM usage, fan speeds, etc.

The `SensorCollector` class is designed so the collection logic can be swapped without changing the serial protocol.

## Update rate

Default interval: **2 seconds** (`SensorCollector.IntervalMs`).

This is a reasonable balance between responsiveness and serial traffic.

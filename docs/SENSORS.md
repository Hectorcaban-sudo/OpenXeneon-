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

## Implementation

Uses **LibreHardwareMonitorLib** (NuGet).

| Metric       | Source                          | Status   |
|--------------|---------------------------------|----------|
| `cpu_usage`  | LibreHardwareMonitor (Load)     | Working  |
| `cpu_temp`   | LibreHardwareMonitor (Temp)     | Working  |
| `gpu_usage`  | LibreHardwareMonitor (Load)     | Working  |
| `gpu_temp`   | LibreHardwareMonitor (Temp)     | Working  |

## Privileges

Many sensors (especially temperatures) require the process to run **as Administrator**.

## Update rate

Default interval: **2 seconds** (`SensorCollector.IntervalMs`).

## Sensor name matching

Hardware vendors expose different sensor names. The collector uses flexible matching:

**CPU Temperature**
- Contains "Package", "Average", or "Tctl"

**CPU Usage**
- Contains "Total"

**GPU Temperature**
- Contains "Core" or "GPU"

**GPU Usage**
- Contains "Core", "D3D", "3D", or exact "Load"

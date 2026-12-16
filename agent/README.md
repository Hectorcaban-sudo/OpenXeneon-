# OpenXeneon Windows Agent

C# background agent that talks to the ESP32 panel over **USB Serial**.

## Features (current)

- Runs in the system tray
- Opens a serial port and listens for JSON messages
- Parses `action` messages and dispatches them
- Placeholder handlers for `key`, `command`, and `obs`
- **Sensor collection** — periodically sends CPU usage (and placeholders for temps) to the device
- Connection status in the tray menu

## Requirements

- .NET 8 SDK
- Windows

## Build & Run

```bash
cd agent
dotnet restore
dotnet run
```

Or publish a single-file executable:

```bash
dotnet publish -c Release -r win-x64 --self-contained true /p:PublishSingleFile=true
```

## Protocol

See [`../docs/USB_PROTOCOL.md`](../docs/USB_PROTOCOL.md).

### Sensor message (Windows → ESP32)

```json
{
  "type": "sensors",
  "cpu_usage": 27.4,
  "cpu_temp": 0,
  "gpu_usage": 0,
  "gpu_temp": 0,
  "timestamp": 1734379200
}
```

> Note: Real CPU/GPU temperatures require LibreHardwareMonitor (or similar).  
> Current code sends real `cpu_usage` via `PerformanceCounter` and placeholders for the rest.

## Project structure

```
agent/
├── Program.cs
├── Serial/
│   └── SerialHost.cs
├── Actions/
│   └── ActionExecutor.cs
├── Sensors/
│   └── SensorCollector.cs
└── Tray/
    └── TrayIcon.cs
```

## Next steps

- Real keyboard simulation (`SendInput`)
- Better device detection (VID/PID + handshake)
- Integrate LibreHardwareMonitor for accurate CPU/GPU temps and load
- OBS WebSocket integration
- Proper application icon

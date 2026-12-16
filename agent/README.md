# OpenXeneon Windows Agent

C# background agent that talks to the ESP32 panel over **USB Serial**.

## Features (current)

- Runs in the system tray
- Opens a serial port and listens for JSON messages
- Parses `action` messages and dispatches them
- Placeholder handlers for `key`, `command`, and `obs`
- **Real sensor collection** via LibreHardwareMonitor:
  - CPU temperature & usage
  - GPU temperature & usage
- Connection status in the tray menu

## Requirements

- .NET 8 SDK
- Windows
- **Run as Administrator** recommended (many sensors require elevated privileges)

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
  "cpu_temp": 48.2,
  "gpu_usage": 35.1,
  "gpu_temp": 61.5,
  "timestamp": 1734379200
}
```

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

## Notes on sensors

LibreHardwareMonitor is used for hardware access.  
Sensor names vary by motherboard/CPU/GPU vendor. The collector looks for common patterns:

- CPU temp: "Package", "Core Average", "Tctl"
- CPU load: "Total"
- GPU temp: "Core"
- GPU load: "Core", "D3D", "3D"

If values stay at 0, try running the agent as Administrator.

## Next steps

- Real keyboard simulation (`SendInput`)
- Better device detection (VID/PID + handshake)
- OBS WebSocket integration
- Proper application icon

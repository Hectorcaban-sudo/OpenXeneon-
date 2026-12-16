# Windows Agent (C#)

The Windows agent is a background application that:

- Talks to the ESP32 over USB Serial
- Executes actions (keyboard, commands, OBS…)
- Collects system sensors and sends them to the device
- Lives in the system tray

## Recommended Stack

- **.NET 8** (or newer)
- Serial communication: `System.IO.Ports`
- Keyboard simulation: `InputSimulatorStandard` or raw `SendInput`
- OBS: OBS WebSocket library
- Sensors: LibreHardwareMonitor (or similar)
- Tray icon: Hardcodet.NotifyIcon.Wpf or WinForms NotifyIcon

## Core Responsibilities

1. Detect / open the OpenXeneon COM port
2. Read lines and parse JSON messages
3. Execute incoming actions
4. Periodically collect sensors and send JSON back
5. Provide a clean system-tray experience (start with Windows, etc.)

## Suggested Project Structure

```
agent/
├── OpenXeneon.Agent.csproj
├── Program.cs
├── Serial/
│   ├── SerialHost.cs
│   └── MessageParser.cs
├── Actions/
│   ├── ActionExecutor.cs
│   ├── KeyActionHandler.cs
│   └── ObsActionHandler.cs
├── Sensors/
│   └── SensorCollector.cs
└── Tray/
    └── TrayIcon.cs
```

## Future

- Optional small local HTTP API for a future visual layout designer
- Profile switching
- Better device auto-detection (VID/PID + handshake)

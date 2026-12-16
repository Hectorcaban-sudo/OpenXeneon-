# OpenXeneon Windows Agent

C# background agent that talks to the ESP32 panel over **USB Serial**.

## Features (current skeleton)

- Runs in the system tray
- Opens a serial port and listens for JSON messages
- Parses `action` messages and dispatches them
- Placeholder handlers for `key`, `command`, and `obs`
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

## Next steps

- Real keyboard simulation (`SendInput` or InputSimulator)
- Better device detection (VID/PID + handshake)
- Sensor collection and sending data back to the panel
- OBS WebSocket integration
- Proper application icon

# USB Serial Protocol

OpenXeneon uses **USB CDC (Virtual COM port)** for communication between the ESP32 and the Windows agent.

## Design Goals

- Simple to implement on both sides
- Human-readable for debugging
- Extensible
- Bidirectional

## Framing

- One JSON object per line
- Terminated by `\n`
- UTF-8 encoding

## Message Types

### 1. Action (ESP32 → Windows)

Sent when the user activates a widget.

```json
{"type":"action","action":{"type":"key","keys":["volume_up"]}}
```

```json
{"type":"action","action":{"type":"command","command":"open_start_menu"}}
```

```json
{"type":"action","action":{"type":"obs","scene":"Scene 1"}}
```

### 2. Sensors (Windows → ESP32)

Periodic sensor update.

```json
{
  "type": "sensors",
  "cpu_temp": 42.5,
  "gpu_temp": 58.0,
  "cpu_usage": 27,
  "gpu_usage": 41,
  "timestamp": 1734379200
}
```

### 3. Handshake / Hello

Optional identification.

```json
{"type":"hello","role":"device","name":"OpenXeneon","version":"0.1"}
```

```json
{"type":"hello","role":"agent","version":"0.1"}
```

### 4. Status / Error

```json
{"type":"status","message":"ok"}
```

```json
{"type":"error","message":"unknown action"}
```

## Notes

- The agent should keep the serial port open while the device is connected.
- Both sides should tolerate unknown fields / message types.
- A simple heartbeat can be added later if needed.

# Architecture

## High-Level Overview

```
┌──────────────────────────┐         USB Serial (CDC)        ┌──────────────────────────┐
│                          │  ◀───────────────────────── ▶  │                         │
│   ESP32-S3 + 7" Touch    │                               │  Windows Agent (C#)    │
│                          │                               │                         │
│  ┌─────────────────┐  │                               │  - Action execution    │
│  │   LVGL UI         │  │                               │  - Sensor collection   │
│  │  - Button grid    │  │                               │  - System tray         │
│  │  - Gestures       │  │                               │  - Serial host         │
│  │  - Status bar     │  │                               │                         │
│  └─────────────────┘  │                               └──────────────────────────┘
│                          │
│  JSON Layout + Actions   │
└──────────────────────────┘
```

## Key Design Decisions

### Why ESP32 instead of Raspberry Pi?
- Lower power, faster boot, true embedded feel
- Native LVGL is lighter and more responsive for this use case
- User preference for non-web solution

### Why 7" 800×480?
- Practical upper limit for smooth LVGL on ESP32-S3
- Good community support and cost
- Large enough for comfortable touch targets

### Why USB Serial instead of WiFi?
- More reliable for a permanently connected desk device
- Lower latency
- Works without network
- Single cable for power + data on most boards

### Why C# for the Windows agent?
- Excellent keyboard/input simulation
- Strong serial port support
- Easy system tray application
- Good ecosystem for sensors and OBS control
- Clean packaging (.NET 8+ single-file)

## Communication

- **Transport**: USB CDC (Virtual COM port)
- **Format**: Line-delimited JSON (see `USB_PROTOCOL.md`)
- **Direction**:
  - ESP32 → Windows: Actions
  - Windows → ESP32: Sensor data + status

## Configuration

UI is driven by a JSON layout file (see `LAYOUT_SCHEMA.md`).  
A future Windows-side visual designer will edit the same format and can push it to the device.

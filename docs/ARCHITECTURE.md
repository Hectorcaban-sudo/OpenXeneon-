# Architecture

## High-Level Overview

```
┌──────────────────────┐         WiFi / HTTP or MQTT        ┌──────────────────────┐
│                      │  ◀────────────────────────────── ▶ │                     │
│   ESP32-S3 + 7"      │                                     │  Windows Host       │
│   Capacitive Touch   │                                     │                     │
│                      │                                     │  - LibreHardware-   │
│  ┌───────────────┐  │                                     │    Monitor or       │
│  │   LVGL UI      │  │                                     │    custom agent     │
│  │  - Button grid │  │                                     │  - Exposes JSON     │
│  │  - Gestures    │  │                                     │    sensors          │
│  │  - Status bar  │  │                                     │                     │
│  └───────────────┘  │                                     └──────────────────────┘
│                      │
└──────────────────────┘
```

## Design Decisions

### Why ESP32 instead of Raspberry Pi?
- Lower power
- Faster boot
- True embedded / always-on feel
- Native LVGL is lighter and more responsive for this use case
- User explicitly preferred non-web solution

### Why 7" 800×480?
- Practical upper limit for smooth LVGL on ESP32-S3
- Good community support (Waveshare, Sunton, Elecrow, etc.)
- Large enough for comfortable touch targets
- Landscape orientation works well as a desk / case accessory

### Communication
- Primary: WiFi
- Data format: simple JSON over HTTP (polling) or MQTT
- Windows side starts with LibreHardwareMonitor (has built-in web server) for fastest progress
- Later: lightweight custom agent if more control is needed

### UI Principles
- Touch-first (large targets)
- Glanceable status
- Swipe for navigation (no need for on-screen page buttons)
- Dark high-contrast theme
- Minimal chrome

## Future Extensions
- USB serial fallback for sensors
- RGB / case lighting control
- Multiple profiles
- Simple macro recording

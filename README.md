# OpenXeneon

**Open-source ESP32-based touch control panel** inspired by the Corsair Xeneon Edge.

A native, non-web, LVGL-powered secondary display focused on **touch controls** + system monitoring. Designed to sit under your main monitor or mount on a PC case.

## Current Direction (Dec 2026)

- **Hardware**: ESP32-S3 + 7" 800×480 capacitive touch panel
- **UI**: LVGL 9.x (native, no web)
- **Configuration**: JSON layout schema (pages, widgets, actions)
- **Host communication**: **USB Serial (CDC)** ↔ Windows
- **Windows Agent**: **C#** (.NET 8+)
- **Features**: Large touch buttons, swipe gestures between pages, live system sensors, media/OBS/system actions

## Goals

- ESP32-S3 based (no Raspberry Pi required for the core experience)
- Native LVGL UI (no web browser / HTML at runtime)
- Large capacitive touch buttons (Stream Deck style)
- Swipe gestures for multi-page navigation
- Live system stats from Windows
- Configurable via JSON (future visual designer)
- Open hardware + open software

## High-Level Architecture

```
ESP32-S3 + 7" Touch
        ↔ USB Serial (CDC)
Windows Agent (C#)
  - Receives actions (key, command, obs...)
  - Sends sensor data (CPU/GPU temp, load...)
  - System tray application
```

## Repository Structure

```
OpenXeneon-/
├── README.md
├── docs/
│   ├── ARCHITECTURE.md
│   ├── GESTURES_AND_BUTTONS.md
│   ├── HARDWARE.md
│   ├── LAYOUT_SCHEMA.md
│   ├── ACTION_SYSTEM.md
│   ├── USB_PROTOCOL.md
│   └── WINDOWS_AGENT.md
├── layout.example.json
├── src/
│   ├── ui_builder.h
│   └── ui_builder.cpp          # JSON → LVGL builder (Arduino/ESP32 style)
├── agent/                     # C# Windows agent (to be expanded)
├── hardware/
└── assets/
```

## Roadmap

- [x] Define goals and constraints
- [x] Choose ESP32 + 7" target
- [x] UI mockup and layout direction
- [x] Gesture + button combination pattern
- [x] JSON layout schema (v1)
- [x] Action system design
- [x] Switch to USB Serial + C# agent
- [ ] Basic LVGL project + JSON builder on device
- [ ] C# agent with serial + key simulation
- [ ] Live sensor data
- [ ] Multi-page swipe navigation
- [ ] Enclosure / mounting options
- [ ] Public release

## License

To be decided (likely MIT or Apache-2.0).

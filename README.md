# OpenXeneon

**Open-source ESP32-based touch control panel** inspired by the Corsair Xeneon Edge.

A native, non-web, LVGL-powered secondary display focused on **touch controls** + system monitoring. Designed to sit under your main monitor or mount on a PC case.

## Goals

- ESP32-S3 based (no Raspberry Pi required for the core experience)
- Native LVGL UI (no web browser / HTML)
- Large capacitive touch buttons (Stream Deck style)
- Swipe gestures for multi-page navigation
- Live system stats from a Windows host
- Open hardware + open software

## Current Status

Early design phase. Architecture, UI mockup, and gesture + button patterns defined.

## Hardware Target

**Recommended starting board**
- ESP32-S3 with 7" 800×480 capacitive touch panel
- Examples: Waveshare ESP32-S3-Touch-LCD-7, Sunton 8048S070, Elecrow CrowPanel 7"

**Why this size?**
True 14.5" 32:9 panels are not practical on ESP32. A 7" landscape 800×480 panel gives the best balance of usable touch area, performance, community support, and cost while still feeling like a dedicated control strip.

## Software Stack

| Layer              | Choice                  | Notes                              |
|--------------------|-------------------------|------------------------------------|
| MCU                | ESP32-S3 (+ PSRAM)     | Required for smooth LVGL           |
| UI Framework       | LVGL 9.x               | Native, fast, excellent touch      |
| Language           | C / C++ (Arduino or ESP-IDF) | User preference                  |
| Gestures           | Built-in LVGL gestures | Simple swipes + optional multi-touch |
| Host communication | WiFi + HTTP/JSON or MQTT | Windows agent for sensors        |
| Windows side       | LibreHardwareMonitor or custom agent | Easy sensor export             |

## UI Design

### Screen Layout (Page 1 – Control)

```
┌──────────────────────────────────────────────────────────┐
│  CPU 42°C   GPU 58°C          14:32          WiFi ●     │  ← Status bar
├──────────────────────────────────────────────────────────┤
│  [ ▶ Media ] [ 🔊 Vol+ ] [ 🔉 Vol- ] [ 🔇 Mute ]        │
│                                                         │
│  [ ⏭ Next  ] [ 🚀 Apps ] [ 🎬 Scene1 ] [ 🎬 Scene2 ]   │  ← 2×4 button grid
├──────────────────────────────────────────────────────────┤
│                    •  ●  •                              │  ← Page indicators
└──────────────────────────────────────────────────────────┘
```

- Large rounded buttons optimized for finger use
- Swipe left/right to change pages
- Status bar always visible
- High contrast dark theme

### Gesture + Button Pattern

- Gesture events are handled on the **screen** level
- Buttons keep normal `CLICKED` / `PRESSED` events
- After a successful swipe, `lv_indev_wait_release()` is called to prevent accidental button triggers
- `gesture_min_distance` is raised slightly (≈ 50–70 px) for better control-panel feel

See `docs/GESTURES_AND_BUTTONS.md` for detailed code patterns.

## Repository Structure

```
OpenXeneon/
├── README.md
├── docs/
│   ├── ARCHITECTURE.md
│   ├── GESTURES_AND_BUTTONS.md
│   └── HARDWARE.md
├── src/                  # Firmware (to be added)
├── hardware/             # BOM, wiring notes, enclosure ideas
└── assets/               # Mockups, icons, screenshots
```

## Roadmap

- [x] Define goals and constraints
- [x] Choose ESP32 + 7" target
- [x] UI mockup and layout
- [x] Gesture + button combination pattern
- [ ] Basic LVGL project skeleton
- [ ] Windows sensor agent
- [ ] First working page with live stats
- [ ] Multi-page swipe navigation
- [ ] Enclosure / mounting options
- [ ] Public release

## Contributing

This is an open project. Issues, PRs, hardware suggestions, and UI ideas are welcome.

## License

To be decided (likely MIT or Apache-2.0).

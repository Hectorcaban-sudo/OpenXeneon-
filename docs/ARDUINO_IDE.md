# Using OpenXeneon with the Arduino IDE

An optional `OpenXeneon.ino` entry point is provided so you can open the project in the classic Arduino IDE.

## Structure

```
OpenXeneon.ino          ← entry point (setup / loop)
src/
  ui_builder.h / .cpp   ← JSON → LVGL builder
  sensors.h / .cpp      ← USB sensor receiver
```

## How to use

1. **Copy the modules next to the .ino**  
   Arduino IDE expects additional files to live in the same folder as the `.ino` (or as tabs).

   Copy (or symlink) these files into the sketch folder:
   - `ui_builder.h`
   - `ui_builder.cpp`
   - `sensors.h`
   - `sensors.cpp`

2. **Install libraries** (Library Manager):
   - `lvgl` (version 9.x recommended)
   - `ArduinoJson` (v6 or v7)
   - Your board’s display / touch library (TFT_eSPI, LovyanGFX, vendor library, …)

3. **Add board-specific init**  
   In `OpenXeneon.ino` → `setup()`, replace the placeholder with the display + touch + LVGL registration code for your panel.

4. **Select board & port**  
   Choose the correct ESP32-S3 board and the COM port, then click **Upload**.

## Notes

- The `.ino` file is optional. You can also use PlatformIO or a pure C++ `main.cpp`.
- The real logic stays in the `src/` modules so the project remains clean as it grows.
- For the fastest UI testing without hardware, consider the LVGL PC simulator instead.

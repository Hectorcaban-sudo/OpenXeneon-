# OpenXeneon Layout Schema (v1)

This document defines the JSON configuration format used by OpenXeneon.

The ESP32 firmware loads this file to build pages, widgets, the status bar, and actions.
A future Windows configuration tool will also read and write the same format.

---

## Design Goals

- Easy to parse on ESP32 (limited nesting and memory)
- Support multiple pages and different layouts
- Clear separation between visual definition and actions
- Versioned so the format can evolve safely
- Extensible without breaking existing configs

---

## Root Structure

```json
{
  "schema_version": 1,
  "device": { ... },
  "theme": { ... },
  "status_bar": { ... },
  "pages": [ ... ]
}
```

### `schema_version`
Integer. Currently `1`.
Allows the firmware and tools to detect and handle older formats.

---

## `device`

```json
"device": {
  "name": "OpenXeneon Desk",
  "orientation": "landscape",
  "resolution": { "w": 800, "h": 480 }
}
```

| Field          | Type   | Description                          |
|----------------|--------|--------------------------------------|
| `name`         | string | Friendly name of this configuration  |
| `orientation`  | string | `"landscape"` or `"portrait"`        |
| `resolution`   | object | Target panel resolution              |

---

## `theme`

Global visual settings. Keeps per-widget styling minimal for now.

```json
"theme": {
  "background": "#1a1a1a",
  "primary": "#3b82f6",
  "text": "#ffffff",
  "button_bg": "#2a2a2a",
  "button_active": "#1e40af",
  "radius": 12,
  "gap": 10
}
```

| Field            | Type   | Description                     |
|------------------|--------|---------------------------------|
| `background`     | string | Screen background color (hex)   |
| `primary`        | string | Accent color                    |
| `text`           | string | Default text color              |
| `button_bg`      | string | Default button background       |
| `button_active`  | string | Button pressed / active color   |
| `radius`         | number | Corner radius in pixels         |
| `gap`            | number | Default spacing between widgets |

---

## `status_bar`

Always-visible top bar.

```json
"status_bar": {
  "enabled": true,
  "height": 36,
  "items": [
    { "type": "sensor", "id": "cpu_temp", "label": "CPU", "unit": "°C" },
    { "type": "sensor", "id": "gpu_temp", "label": "GPU", "unit": "°C" },
    { "type": "spacer" },
    { "type": "clock", "format": "HH:mm" },
    { "type": "icon", "id": "wifi" }
  ]
}
```

### Supported `items` types

| Type      | Description                     | Key fields                     |
|-----------|---------------------------------|--------------------------------|
| `sensor`  | Live value from Windows agent   | `id`, `label`, `unit`          |
| `clock`   | Current time                    | `format` (e.g. `"HH:mm"`)      |
| `icon`    | Status icon                     | `id` (`wifi`, `mqtt`, etc.)    |
| `spacer`  | Flexible empty space            | —                             |
| `text`    | Static text                     | `text`                         |

---

## `pages`

Array of page definitions.

```json
"pages": [
  {
    "id": "main",
    "name": "Control",
    "layout": "grid",
    "grid": {
      "columns": 4,
      "rows": 2,
      "gap": 12
    },
    "widgets": [ ... ]
  }
]
```

| Field     | Type   | Description                                      |
|-----------|--------|--------------------------------------------------|
| `id`      | string | Unique page identifier (used for navigation)     |
| `name`    | string | Display name                                     |
| `layout`  | string | Currently only `"grid"` is supported             |
| `grid`    | object | Grid definition (`columns`, `rows`, `gap`)       |
| `widgets` | array  | List of widgets on this page                     |

---

## Widgets

### Common fields

| Field   | Type   | Description                        |
|---------|--------|------------------------------------|
| `id`    | string | Unique widget id within the page   |
| `type`  | string | Widget type (see below)            |
| `label` | string | Optional display label             |

### Widget Types

#### `button`

```json
{
  "id": "btn_media",
  "type": "button",
  "label": "Media",
  "icon": "play",
  "action": {
    "type": "key",
    "keys": ["media_play_pause"]
  }
}
```

#### `gauge`

```json
{
  "id": "cpu_usage",
  "type": "gauge",
  "label": "CPU",
  "sensor": "cpu_usage",
  "min": 0,
  "max": 100,
  "unit": "%"
}
```

#### `label`

```json
{
  "id": "info",
  "type": "label",
  "text": "Hello",
  "sensor": null
}
```

#### `spacer`

```json
{
  "type": "spacer"
}
```

---

## Actions

Actions define what happens when a button is pressed.

```json
"action": {
  "type": "key" | "command" | "obs" | "http" | "page",
  ...
}
```

### Supported action types

| Type       | Description                          | Example fields                     |
|------------|--------------------------------------|------------------------------------|
| `key`      | Send keyboard / media keys           | `keys`: `["volume_up"]`            |
| `command`  | Custom command handled by Windows agent | `command`: `"open_start_menu"`  |
| `obs`      | OBS Studio scene / source control    | `scene`: `"Scene 1"`               |
| `http`     | Call a local HTTP endpoint           | `url`, `method`                    |
| `page`     | Navigate to another page             | `page_id`: `"sensors"`             |

---

## Versioning Rules

- New optional fields may be added in minor updates.
- Removing or renaming existing fields requires a new `schema_version`.
- Firmware should ignore unknown fields when possible.

---

## Example File

See [`layout.example.json`](../layout.example.json) for a complete working example.

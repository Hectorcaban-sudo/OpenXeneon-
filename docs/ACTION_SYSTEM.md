# Action System

Actions define what happens when the user interacts with widgets (mainly buttons).

## Supported Action Types

| Type       | Description                              | Executed on      |
|------------|------------------------------------------|------------------|
| `key`      | Send keyboard / media keys               | Windows agent    |
| `command`  | Predefined high-level command            | Windows agent    |
| `obs`      | OBS Studio scene/source control          | Windows agent    |
| `http`     | Direct HTTP call (optional)              | ESP32 or agent   |
| `page`     | Switch to another page on the device     | ESP32            |

## JSON Examples

```json
"action": {
  "type": "key",
  "keys": ["volume_up"]
}
```

```json
"action": {
  "type": "key",
  "keys": ["ctrl", "shift", "s"]
}
```

```json
"action": {
  "type": "command",
  "command": "open_start_menu"
}
```

```json
"action": {
  "type": "obs",
  "scene": "Scene 1"
}
```

```json
"action": {
  "type": "page",
  "page_id": "sensors"
}
```

## ESP32 Side

1. Parse action from JSON into an `Action` struct.
2. Store pointer to the action in the button's `user_data`.
3. On `LV_EVENT_CLICKED`, call `executeAction()`.
4. Most actions are serialized and sent over USB to the Windows agent.
5. `page` actions are handled locally.

## Windows Agent Side

The C# agent receives the JSON action over USB Serial and executes it:

- `key` → `SendInput` / input simulation library
- `command` → internal command handlers
- `obs` → OBS WebSocket

See `WINDOWS_AGENT.md` for more details.

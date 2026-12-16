# Combining Gestures with a Button Grid

This document describes the recommended pattern used in OpenXeneon.

## Goals

- Large touch buttons that feel responsive
- Horizontal swipe left/right to change pages
- No accidental button presses when swiping
- Clean separation of concerns

## Recommended Pattern

1. Create a full-screen container
2. Place the button grid inside it
3. Attach `LV_EVENT_GESTURE` to the **screen**
4. On successful gesture, call `lv_indev_wait_release()`
5. Keep normal `LV_EVENT_CLICKED` on buttons

### Minimal Example Structure

```c
// Screen-level gesture handler
static void gesture_event_cb(lv_event_t * e)
{
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());

    if(dir == LV_DIR_LEFT) {
        // load next page
        lv_indev_wait_release(lv_indev_active());
    }
    else if(dir == LV_DIR_RIGHT) {
        // load previous page
        lv_indev_wait_release(lv_indev_active());
    }
}

void create_ui(void)
{
    lv_obj_t * screen = lv_screen_active();
    lv_obj_add_event_cb(screen, gesture_event_cb, LV_EVENT_GESTURE, NULL);

    // Main container
    lv_obj_t * cont = lv_obj_create(screen);
    lv_obj_set_size(cont, LV_PCT(100), LV_PCT(100));
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    // Button grid (flex or grid layout)
    lv_obj_t * grid = lv_obj_create(cont);
    // ... create buttons with LV_EVENT_CLICKED ...
}
```

## Tuning Tips

- Raise gesture minimum distance for control panels:
  ```c
  lv_indev_set_gesture_min_distance(indev, 60);
  ```
- Leave `LV_OBJ_FLAG_GESTURE_BUBBLE` enabled on buttons (default) so gestures reach the screen.
- If a specific widget should block gestures, remove the bubble flag on that widget only.

## Multi-page Approach

Each page is a separate `lv_obj` (or screen).  
Swipe simply loads the next/previous page object and updates the page indicator dots.

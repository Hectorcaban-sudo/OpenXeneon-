#include "ui_builder.h"
#include <Arduino.h>

// ---------- Helpers ----------

lv_color_t UiBuilder::hexToColor(const char* hex) {
    if (!hex || hex[0] != '#') return lv_color_hex(0x000000);
    return lv_color_hex(strtol(hex + 1, nullptr, 16));
}

Action UiBuilder::parseAction(JsonObject obj) {
    Action a;
    const char* type = obj["type"] | "";

    if (strcmp(type, "key") == 0) {
        a.type = ActionType::Key;
        JsonArray keys = obj["keys"].as<JsonArray>();
        for (const char* k : keys) {
            a.keys.push_back(k);
        }
    }
    else if (strcmp(type, "command") == 0) {
        a.type = ActionType::Command;
        a.command = obj["command"] | "";
    }
    else if (strcmp(type, "obs") == 0) {
        a.type = ActionType::Obs;
        a.scene  = obj["scene"]  | "";
        a.source = obj["source"] | "";
    }
    else if (strcmp(type, "http") == 0) {
        a.type = ActionType::Http;
        a.url    = obj["url"]    | "";
        a.method = obj["method"] | "POST";
    }
    else if (strcmp(type, "page") == 0) {
        a.type = ActionType::Page;
        a.page_id = obj["page_id"] | "";
    }

    return a;
}

// ---------- Theme ----------

void UiBuilder::applyTheme(JsonObject theme) {
    lv_obj_t* scr = lv_screen_active();

    if (theme["background"].is<const char*>()) {
        lv_obj_set_style_bg_color(scr, hexToColor(theme["background"]), 0);
    }
}

// ---------- Status Bar ----------

void UiBuilder::buildStatusBar(JsonObject statusBar) {
    if (!(statusBar["enabled"] | false)) return;

    int height = statusBar["height"] | 36;

    lv_obj_t* bar = lv_obj_create(lv_screen_active());
    lv_obj_set_size(bar, LV_PCT(100), height);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_pad_all(bar, 6, 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_80, 0);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);

    JsonArray items = statusBar["items"].as<JsonArray>();
    for (JsonObject item : items) {
        const char* type = item["type"] | "";

        if (strcmp(type, "spacer") == 0) {
            lv_obj_t* sp = lv_obj_create(bar);
            lv_obj_set_flex_grow(sp, 1);
            lv_obj_set_style_bg_opa(sp, LV_OPA_TRANSP, 0);
            lv_obj_set_style_border_width(sp, 0, 0);
        }
        else if (strcmp(type, "sensor") == 0 || strcmp(type, "clock") == 0 || strcmp(type, "text") == 0) {
            lv_obj_t* lbl = lv_label_create(bar);
            const char* label = item["label"] | "";
            const char* unit  = item["unit"]  | "";
            String text = String(label);
            if (strlen(unit)) text += " --" + String(unit);
            lv_label_set_text(lbl, text.c_str());
        }
        else if (strcmp(type, "icon") == 0) {
            lv_obj_t* lbl = lv_label_create(bar);
            lv_label_set_text(lbl, LV_SYMBOL_WIFI);
        }
    }
}

// ---------- Widgets ----------

lv_obj_t* UiBuilder::createButton(JsonObject widget, lv_obj_t* parent) {
    lv_obj_t* btn = lv_button_create(parent);
    lv_obj_set_size(btn, 110, 90);
    lv_obj_set_style_radius(btn, 12, 0);

    lv_obj_t* label = lv_label_create(btn);
    const char* txt = widget["label"] | "Btn";
    lv_label_set_text(label, txt);
    lv_obj_center(label);

    if (widget["action"].is<JsonObject>()) {
        attachAction(btn, widget["action"].as<JsonObject>());
    }

    return btn;
}

lv_obj_t* UiBuilder::createGauge(JsonObject widget, lv_obj_t* parent) {
    lv_obj_t* cont = lv_obj_create(parent);
    lv_obj_set_size(cont, 160, 120);
    lv_obj_set_style_pad_all(cont, 8, 0);

    lv_obj_t* label = lv_label_create(cont);
    const char* name = widget["label"] | "Gauge";
    lv_label_set_text(label, name);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t* bar = lv_bar_create(cont);
    lv_obj_set_size(bar, 120, 16);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_bar_set_range(bar, widget["min"] | 0, widget["max"] | 100);
    lv_bar_set_value(bar, 45, LV_ANIM_OFF);

    return cont;
}

// ---------- Actions ----------

void UiBuilder::attachAction(lv_obj_t* obj, JsonObject actionJson) {
    Action* action = new Action(parseAction(actionJson));

    lv_obj_add_event_cb(obj, [](lv_event_t* e) {
        Action* act = static_cast<Action*>(lv_event_get_user_data(e));
        if (!act) return;

        // TODO: serialize and send over USB Serial to the Windows agent
        // For now just log
        Serial.printf("Action triggered: type=%d\n", (int)act->type);
    }, LV_EVENT_CLICKED, action);
}

// ---------- Page ----------

lv_obj_t* UiBuilder::buildPage(JsonObject page) {
    lv_obj_t* pageObj = lv_obj_create(lv_screen_active());
    lv_obj_set_size(pageObj, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_pad_all(pageObj, 12, 0);
    lv_obj_set_y(pageObj, 40);   // leave room for status bar
    lv_obj_clear_flag(pageObj, LV_OBJ_FLAG_SCROLLABLE);

    const char* layout = page["layout"] | "grid";

    if (strcmp(layout, "grid") == 0) {
        JsonObject grid = page["grid"];
        int gap = grid["gap"] | 12;

        lv_obj_set_flex_flow(pageObj, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_row(pageObj, gap, 0);
        lv_obj_set_style_pad_column(pageObj, gap, 0);
        lv_obj_set_flex_align(pageObj,
                              LV_FLEX_ALIGN_SPACE_EVENLY,
                              LV_FLEX_ALIGN_CENTER,
                              LV_FLEX_ALIGN_START);
    }

    JsonArray widgets = page["widgets"].as<JsonArray>();
    for (JsonObject w : widgets) {
        const char* type = w["type"] | "";

        if (strcmp(type, "button") == 0) {
            createButton(w, pageObj);
        }
        else if (strcmp(type, "gauge") == 0) {
            createGauge(w, pageObj);
        }
    }

    return pageObj;
}

// ---------- Entry point ----------

bool UiBuilder::buildFromJson(const char* json) {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, json);

    if (err) {
        Serial.printf("JSON parse error: %s\n", err.c_str());
        return false;
    }

    if (doc["theme"].is<JsonObject>()) {
        applyTheme(doc["theme"].as<JsonObject>());
    }

    if (doc["status_bar"].is<JsonObject>()) {
        buildStatusBar(doc["status_bar"].as<JsonObject>());
    }

    JsonArray pages = doc["pages"].as<JsonArray>();
    if (pages.size() > 0) {
        buildPage(pages[0].as<JsonObject>());
    }

    return true;
}

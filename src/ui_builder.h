#pragma once

#include <lvgl.h>
#include <ArduinoJson.h>
#include <vector>
#include <string>

enum class ActionType {
    None,
    Key,
    Command,
    Obs,
    Http,
    Page
};

struct Action {
    ActionType type = ActionType::None;
    std::vector<std::string> keys;
    std::string command;
    std::string scene;
    std::string source;
    std::string url;
    std::string method = "POST";
    std::string page_id;
};

class UiBuilder {
public:
    bool buildFromJson(const char* json);
    lv_obj_t* buildPage(JsonObject page);

private:
    void applyTheme(JsonObject theme);
    void buildStatusBar(JsonObject statusBar);
    lv_obj_t* createButton(JsonObject widget, lv_obj_t* parent);
    lv_obj_t* createGauge(JsonObject widget, lv_obj_t* parent);
    void attachAction(lv_obj_t* obj, JsonObject actionJson);
    Action parseAction(JsonObject obj);
    lv_color_t hexToColor(const char* hex);
};

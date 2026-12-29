#pragma once
#include <string>
#include <vector>

namespace spark::ui {

class SparkOverlay {
public:
    static SparkOverlay& shared();

    void render(int display_w, int display_h);
    bool is_open() const { return menu_open_; }
    void set_open(bool open) { menu_open_ = open; }

private:
    SparkOverlay();
    void render_floating_button(int display_w, int display_h);
    void render_main_window(int display_w, int display_h);
    void render_home_tab();
    void render_editor_tab();
    void render_scripts_tab();
    void render_console_tab();
    void render_settings_tab();

    bool menu_open_ = false;
    int active_tab_ = 0; // 0=Home, 1=Editor, 2=Scripts, 3=Console, 4=Settings
    std::string editor_code_;
    std::string editor_title_ = "main.luau";
    std::string console_filter_;
    bool auto_scroll_ = true;
    int console_source_filter_ = -1;
};

} // namespace spark::ui

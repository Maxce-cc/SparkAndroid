#include "SparkOverlay.hpp"
#include "SparkTheme.hpp"
#include "SparkFS.hpp"
#include "SparkConsole.hpp"
#include "SparkBridge.hpp"

#include <imgui.h>
#include <imgui_stdlib.h>
#include <cstdio>

namespace spark::ui {

SparkOverlay& SparkOverlay::shared() {
    static SparkOverlay instance;
    return instance;
}

SparkOverlay::SparkOverlay() {
    editor_code_ = fs::SparkFS::shared().read_file("scripts/main.luau", false);
    if (editor_code_.empty()) {
        editor_code_ = "-- Spark Android | Luau Executor\nprint(\"Hello from Spark!\")\n";
    }
}

void SparkOverlay::render(int display_w, int display_h) {
    if (!menu_open_) {
        render_floating_button(display_w, display_h);
    } else {
        render_main_window(display_w, display_h);
    }
}

void SparkOverlay::render_floating_button(int display_w, int display_h) {
    (void)display_h;
    ImGui::SetNextWindowPos(ImVec2(display_w * 0.5f - 24.0f, 24.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(48, 48));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                             ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 24.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    if (ImGui::Begin("##SparkToggle", nullptr, flags)) {
        ImGui::PushStyleColor(ImGuiCol_Button, theme::SparkTheme::shared().active().panel);
        ImGui::PushStyleColor(ImGuiCol_Text, theme::SparkTheme::shared().active().accent);
        if (ImGui::Button("✦", ImVec2(48, 48))) {
            menu_open_ = true;
        }
        ImGui::PopStyleColor(2);
    }
    ImGui::End();
    ImGui::PopStyleVar(2);
}

void SparkOverlay::render_main_window(int display_w, int display_h) {
    float win_w = display_w * 0.86f;
    float win_h = display_h * 0.82f;
    if (win_w < 540.0f) win_w = display_w * 0.94f;
    if (win_h < 340.0f) win_h = display_h * 0.90f;

    ImGui::SetNextWindowPos(ImVec2((display_w - win_w) * 0.5f, (display_h - win_h) * 0.5f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(win_w, win_h), ImGuiCond_Appearing);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse;
    if (ImGui::Begin("##SparkMain", nullptr, flags)) {
        auto& t = theme::SparkTheme::shared();

        // Top Segmented Nav Bar
        const char* tabs[] = {"Home", "Editor", "Scripts", "Console", "Settings"};
        for (int i = 0; i < 5; ++i) {
            bool active = (active_tab_ == i);
            ImGui::PushStyleColor(ImGuiCol_Button, active ? t.active().surface : t.active().base);
            ImGui::PushStyleColor(ImGuiCol_Text, active ? t.text_bright : t.text_desc);
            if (ImGui::Button(tabs[i], ImVec2(92, 30))) {
                active_tab_ = i;
            }
            ImGui::PopStyleColor(2);
            ImGui::SameLine();
        }

        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 48.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, t.active().base);
        ImGui::PushStyleColor(ImGuiCol_Text, t.text_desc);
        if (ImGui::Button("X", ImVec2(32, 30))) {
            menu_open_ = false;
        }
        ImGui::PopStyleColor(2);

        ImGui::Separator();
        ImGui::Spacing();

        switch (active_tab_) {
            case 0: render_home_tab(); break;
            case 1: render_editor_tab(); break;
            case 2: render_scripts_tab(); break;
            case 3: render_console_tab(); break;
            case 4: render_settings_tab(); break;
        }
    }
    ImGui::End();
}

void SparkOverlay::render_home_tab() {
    auto& t = theme::SparkTheme::shared();
    auto& br = bridge::SparkBridge::shared();

    ImGui::TextColored(t.text_bright, "✦ Spark");
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 210.0f);
    ImVec4 dot_col = (br.state() == bridge::BridgeState::Ready) ? t.status_ready
                   : (br.state() == bridge::BridgeState::Error) ? t.status_error : t.status_warning;
    ImGui::TextColored(dot_col, "● %s", br.status_text().c_str());
    ImGui::TextColored(t.text_desc, "Android ARM64 Luau Workspace · No Auth Mode");
    ImGui::Spacing();

    // 4 Stat Cards
    float card_w = (ImGui::GetContentRegionAvail().x - 24.0f) * 0.25f;
    auto script_count = fs::SparkFS::shared().list_scripts().size();
    int secs = static_cast<int>(br.uptime_seconds());
    char time_buf[32];
    std::snprintf(time_buf, sizeof(time_buf), "%d:%02d", secs / 60, secs % 60);

    auto draw_stat = [&](const char* id, const char* val, const char* lbl) {
        ImGui::BeginChild(id, ImVec2(card_w, 64), true);
        ImGui::TextColored(t.text_bright, "%s", val);
        ImGui::TextColored(t.text_desc, "%s", lbl);
        ImGui::EndChild();
    };

    char sc_buf[16];
    std::snprintf(sc_buf, sizeof(sc_buf), "%zu", script_count);
    draw_stat("##st1", sc_buf, "SCRIPTS");
    ImGui::SameLine();
    draw_stat("##st2", "0", "FAVORITES");
    ImGui::SameLine();
    draw_stat("##st3", "1", "OPEN TABS");
    ImGui::SameLine();
    draw_stat("##st4", time_buf, "SESSION");

    ImGui::Spacing();

    // Quick Access + Changelog
    float col_w = (ImGui::GetContentRegionAvail().x - 10.0f) * 0.5f;
    ImGui::BeginChild("##changelog", ImVec2(col_w, 0), true);
    ImGui::TextColored(t.text_desc, "CHANGELOG");
    ImGui::Separator();
    ImGui::TextColored(t.active().accent, "1.0.0");
    ImGui::SameLine();
    ImGui::TextColored(t.text_main, "Spark Android ARM64 ImGui UI");
    ImGui::TextColored(t.active().accent, "Luau");
    ImGui::SameLine();
    ImGui::TextColored(t.text_main, "Built-in Luau::compile + Dobby print hook");
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("##quick", ImVec2(col_w, 0), true);
    ImGui::TextColored(t.text_desc, "QUICK ACCESS");
    ImGui::Separator();
    if (ImGui::Button("New Script", ImVec2(-1, 32))) {
        editor_title_ = "untitled.luau";
        editor_code_ = "-- New Spark Script\n";
        active_tab_ = 1;
    }
    if (ImGui::Button("Open Script Library", ImVec2(-1, 32))) active_tab_ = 2;
    if (ImGui::Button("Open Console", ImVec2(-1, 32))) active_tab_ = 3;
    ImGui::EndChild();
}

void SparkOverlay::render_editor_tab() {
    auto& t = theme::SparkTheme::shared();
    auto files = fs::SparkFS::shared().list_scripts();

    ImGui::BeginChild("##file_tree", ImVec2(170, 0), true);
    ImGui::TextColored(t.text_desc, "FILES");
    ImGui::Separator();
    for (const auto& f : files) {
        if (ImGui::Selectable(f.c_str(), editor_title_ == f)) {
            editor_title_ = f;
            editor_code_ = fs::SparkFS::shared().read_file(f, false);
        }
    }
    ImGui::EndChild();

    ImGui::SameLine();

    ImGui::BeginChild("##editor_area", ImVec2(0, 0), false);
    ImGui::TextColored(t.text_bright, "%s", editor_title_.c_str());
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 250.0f);
    if (ImGui::Button("Save", ImVec2(64, 28))) {
        fs::SparkFS::shared().write_file("scripts/" + editor_title_, editor_code_, false);
        console::SparkConsole::shared().info("[Spark] Saved " + editor_title_);
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear", ImVec2(64, 28))) {
        editor_code_.clear();
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, t.active().accent);
    if (ImGui::Button("▶ Execute", ImVec2(96, 28))) {
        bridge::SparkBridge::shared().execute_script(editor_code_, "@" + editor_title_);
    }
    ImGui::PopStyleColor();

    ImVec2 avail = ImGui::GetContentRegionAvail();
    ImGui::InputTextMultiline("##luau_code", &editor_code_, avail, ImGuiInputTextFlags_AllowTabInput);
    ImGui::EndChild();
}

void SparkOverlay::render_scripts_tab() {
    auto& t = theme::SparkTheme::shared();
    struct BuiltIn { const char* name; const char* desc; const char* code; };
    static const BuiltIn items[] = {
        {"Infinite Yield", "Classic admin command suite", "loadstring(game:HttpGet('https://raw.githubusercontent.com/EdgeIY/infiniteyield/master/source'))()"},
        {"Dex++ Explorer", "Instance hierarchy & property inspector", "loadstring(game:HttpGet('https://raw.githubusercontent.com/infyiff/backup/main/dex.lua'))()"},
        {"Cobalt", "RemoteEvent & RemoteFunction spy", "loadstring(game:HttpGet('https://github.com/notpoiu/cobalt/releases/latest/download/Cobalt.luau'))()"},
        {"Simple Spy", "Lightweight remote logger", "loadstring(game:HttpGet('https://raw.githubusercontent.com/exxtremestuffs/SimpleSpySource/master/SimpleSpy.lua'))()"}
    };

    float card_w = (ImGui::GetContentRegionAvail().x - 10.0f) * 0.5f;
    for (int i = 0; i < 4; ++i) {
        if (i % 2 == 1) ImGui::SameLine();
        ImGui::BeginChild(items[i].name, ImVec2(card_w, 92), true);
        ImGui::TextColored(t.text_bright, "%s", items[i].name);
        ImGui::TextColored(t.text_desc, "%s", items[i].desc);
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Button, t.active().accent);
        if (ImGui::Button("▶ Execute", ImVec2(96, 26))) {
            editor_title_ = items[i].name;
            editor_code_ = items[i].code;
            bridge::SparkBridge::shared().execute_script(items[i].code, items[i].name);
        }
        ImGui::PopStyleColor();
        ImGui::EndChild();
    }
}

void SparkOverlay::render_console_tab() {
    auto& t = theme::SparkTheme::shared();

    ImGui::InputTextWithHint("##cfilter", "Filter output...", &console_filter_);
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &auto_scroll_);
    ImGui::SameLine();
    if (ImGui::Button("Clear")) console::SparkConsole::shared().clear();

    ImGui::BeginChild("##log_scroll", ImVec2(0, 0), true);
    auto logs = console::SparkConsole::shared().snapshot();
    for (const auto& e : logs) {
        if (!console_filter_.empty() && e.message.find(console_filter_) == std::string::npos) continue;
        ImVec4 col = t.text_main;
        if (e.level == console::LogLevel::Warning) col = t.status_warning;
        else if (e.level == console::LogLevel::Error) col = t.status_error;
        ImGui::TextColored(col, "[%s] %s", e.timestamp.c_str(), e.message.c_str());
    }
    if (auto_scroll_ && ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();
}

void SparkOverlay::render_settings_tab() {
    auto& t = theme::SparkTheme::shared();

    ImGui::TextColored(t.text_desc, "APPEARANCE · THEME PRESETS");
    ImGui::Spacing();
    int idx = 0;
    for (const auto& p : t.presets()) {
        if (idx % 4 != 0) ImGui::SameLine();
        bool active = (p.name == t.active().name);
        ImGui::PushStyleColor(ImGuiCol_Button, active ? t.active().accent : t.active().base);
        if (ImGui::Button(p.name.c_str(), ImVec2(120, 32))) {
            t.apply_preset(p.name);
        }
        ImGui::PopStyleColor();
        idx++;
    }

    ImGui::Spacing();
    if (ImGui::SliderFloat("Panel Opacity", &t.panel_alpha, 0.60f, 1.0f, "%.2f")) {
        t.apply_imgui_style();
    }
}

} // namespace spark::ui

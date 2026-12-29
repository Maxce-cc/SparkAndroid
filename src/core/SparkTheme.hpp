#pragma once
#include <imgui.h>
#include <string>
#include <vector>

namespace spark::theme {

struct ThemePreset {
    std::string name;
    ImVec4 base;
    ImVec4 panel;
    ImVec4 surface;
    ImVec4 border;
    ImVec4 accent;
};

class SparkTheme {
public:
    static SparkTheme& shared();

    const std::vector<ThemePreset>& presets() const { return presets_; }
    const ThemePreset& active() const { return active_; }
    void apply_preset(const std::string& name);
    void apply_imgui_style();

    float panel_alpha = 0.96f;

    // Semantic statuses (dots/labels only)
    ImVec4 status_ready   = ImVec4(0.306f, 0.788f, 0.690f, 1.0f); // #4EC9B0
    ImVec4 status_warning = ImVec4(0.898f, 0.753f, 0.482f, 1.0f); // #E5C07B
    ImVec4 status_error   = ImVec4(0.878f, 0.424f, 0.459f, 1.0f); // #E06C75
    ImVec4 text_bright    = ImVec4(0.949f, 0.949f, 0.961f, 1.0f); // #F2F2F5
    ImVec4 text_main      = ImVec4(0.800f, 0.800f, 0.800f, 1.0f); // #CCCCCC
    ImVec4 text_desc      = ImVec4(0.494f, 0.510f, 0.549f, 1.0f); // #7E828C
    ImVec4 text_muted     = ImVec4(0.396f, 0.412f, 0.451f, 1.0f); // #656973

private:
    SparkTheme();
    ThemePreset harmonize(const std::string& name, uint32_t base_rgb, uint32_t accent_rgb);
    std::vector<ThemePreset> presets_;
    ThemePreset active_;
};

} // namespace spark::theme

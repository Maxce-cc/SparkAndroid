#include "SparkTheme.hpp"
#include <algorithm>

namespace spark::theme {

static ImVec4 rgb_to_imvec(int r, int g, int b, float a = 1.0f) {
    return ImVec4(
        std::clamp(r, 0, 255) / 255.0f,
        std::clamp(g, 0, 255) / 255.0f,
        std::clamp(b, 0, 255) / 255.0f,
        a
    );
}

SparkTheme& SparkTheme::shared() {
    static SparkTheme instance;
    return instance;
}

ThemePreset SparkTheme::harmonize(const std::string& name, uint32_t base_rgb, uint32_t accent_rgb) {
    int br = (base_rgb >> 16) & 0xFF;
    int bg = (base_rgb >> 8) & 0xFF;
    int bb = base_rgb & 0xFF;
    int ar = (accent_rgb >> 16) & 0xFF;
    int ag = (accent_rgb >> 8) & 0xFF;
    int ab = accent_rgb & 0xFF;

    return ThemePreset{
        name,
        rgb_to_imvec(br, bg, bb),
        rgb_to_imvec(br + 8, bg + 8, bb + 8),
        rgb_to_imvec(br + 17, bg + 17, bb + 17),
        rgb_to_imvec(br + 30, bg + 30, bb + 30),
        rgb_to_imvec(ar, ag, ab)
    };
}

SparkTheme::SparkTheme() {
    presets_ = {
        harmonize("Spark Blue",   0x161618, 0x2B95F2),
        harmonize("Midnight",     0x111216, 0x2B95F2),
        harmonize("Mocha",        0x18151C, 0xCBA6F7),
        harmonize("Nord",         0x1C2028, 0x88C0D0),
        harmonize("Dracula",      0x1A1B24, 0xBD93F9),
        harmonize("Gruvbox Dark", 0x1C1B19, 0xD79921),
        harmonize("One Dark",     0x1A1D23, 0x61AFEF),
        harmonize("Spark Mint",   0x151718, 0x4EC9B0),
    };
    active_ = presets_.front();
}

void SparkTheme::apply_preset(const std::string& name) {
    for (const auto& p : presets_) {
        if (p.name == name) {
            active_ = p;
            apply_imgui_style();
            return;
        }
    }
}

void SparkTheme::apply_imgui_style() {
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 12.0f;
    style.ChildRounding = 10.0f;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.PopupRounding = 10.0f;
    style.ScrollbarRounding = 4.0f;
    style.ScrollbarSize = 6.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(14, 14);
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(8, 8);

    ImVec4 panelAlpha = active_.panel;
    panelAlpha.w = panel_alpha;
    ImVec4 hairline = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
    ImVec4 hairlineInput = ImVec4(1.0f, 1.0f, 1.0f, 0.08f);

    ImVec4* c = style.Colors;
    c[ImGuiCol_WindowBg] = panelAlpha;
    c[ImGuiCol_ChildBg] = active_.base;
    c[ImGuiCol_PopupBg] = active_.panel;
    c[ImGuiCol_Border] = hairline;
    c[ImGuiCol_FrameBg] = active_.base;
    c[ImGuiCol_FrameBgHovered] = active_.surface;
    c[ImGuiCol_FrameBgActive] = active_.surface;
    c[ImGuiCol_Button] = active_.surface;
    c[ImGuiCol_ButtonHovered] = ImVec4(active_.surface.x + 0.04f, active_.surface.y + 0.04f, active_.surface.z + 0.04f, 1.0f);
    c[ImGuiCol_ButtonActive] = active_.accent;
    c[ImGuiCol_CheckMark] = active_.accent;
    c[ImGuiCol_SliderGrab] = active_.accent;
    c[ImGuiCol_SliderGrabActive] = active_.accent;
    c[ImGuiCol_Text] = text_bright;
    c[ImGuiCol_TextDisabled] = text_desc;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(1, 1, 1, 0.14f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1, 1, 1, 0.25f);
    (void)hairlineInput;
}

} // namespace spark::theme

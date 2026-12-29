#include "SparkFS.hpp"
#include "SparkConsole.hpp"
#include "SparkTheme.hpp"
#include "SparkBridge.hpp"
#include "SparkOverlay.hpp"

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <dobby.h>
#include <dlfcn.h>
#include <imgui.h>
#include <imgui_impl_android.h>
#include <imgui_impl_opengl3.h>
#include <thread>

namespace {

using FnEglSwapBuffers = EGLBoolean (*)(EGLDisplay dpy, EGLSurface surface);
FnEglSwapBuffers g_orig_egl_swap = nullptr;
bool g_imgui_ready = false;

EGLBoolean hooked_egl_swap_buffers(EGLDisplay dpy, EGLSurface surface) {
    EGLint width = 0, height = 0;
    eglQuerySurface(dpy, surface, EGL_WIDTH, &width);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &height);

    if (width > 0 && height > 0) {
        if (!g_imgui_ready) {
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.IniFilename = nullptr;
            io.DisplaySize = ImVec2(static_cast<float>(width), static_cast<float>(height));
            spark::theme::SparkTheme::shared().apply_imgui_style();
            ImGui_ImplOpenGL3_Init("#version 300 es");
            g_imgui_ready = true;
        }

        ImGuiIO& io = ImGui::GetIO();
        io.DisplaySize = ImVec2(static_cast<float>(width), static_cast<float>(height));

        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        spark::ui::SparkOverlay::shared().render(width, height);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    return g_orig_egl_swap(dpy, surface);
}

void install_egl_hook() {
    void* egl_sym = dlsym(RTLD_DEFAULT, "eglSwapBuffers");
    if (!egl_sym) {
        void* lib_egl = dlopen("libEGL.so", RTLD_NOW);
        if (lib_egl) egl_sym = dlsym(lib_egl, "eglSwapBuffers");
    }
    if (egl_sym) {
        DobbyHook(egl_sym, reinterpret_cast<dobby_dummy_func_t>(hooked_egl_swap_buffers),
                  reinterpret_cast<dobby_dummy_func_t*>(&g_orig_egl_swap));
        spark::console::SparkConsole::shared().info("[Spark] eglSwapBuffers hooked");
    } else {
        spark::console::SparkConsole::shared().error("[Spark] Failed to resolve eglSwapBuffers");
    }
}

} // namespace

__attribute__((constructor))
static void spark_android_entry() {
    spark::fs::SparkFS::shared();
    spark::console::SparkConsole::shared().info("[Spark] Android ARM64 module loaded");
    spark::bridge::SparkBridge::shared().initialize();
    std::thread([]() {
        install_egl_hook();
    }).detach();
}

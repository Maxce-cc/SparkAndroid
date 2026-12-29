#include "SparkBridge.hpp"
#include "android_offsets.hpp"
#include "SparkConsole.hpp"
#include "SparkFS.hpp"

#include <Luau/Compiler.h>
#include <Luau/BytecodeBuilder.h>
#include <And64InlineHook.hpp>

#include <chrono>
#include <cstring>
#include <link.h>
#include <thread>

namespace spark::bridge {

namespace {

using FnGetGlobalState = void* (*)(std::uintptr_t script_context, std::uint64_t* identity, std::uint64_t* capabilities);
using FnLuauLoad = int (*)(void* L, const char* chunkname, const char* data, std::size_t size, int env);
using FnNewThread = void* (*)(void* L);
using FnSandboxThread = void (*)(void* L);
using FnPcall = int (*)(void* L, int nargs, int nresults, int errfunc);
using FnSettop = void (*)(void* L, int idx);
using FnTolstring = const char* (*)(void* L, int idx, std::size_t* len);
using FnPrint = int (*)(int type, const char* fmt, ...);

FnPrint g_orig_print = nullptr;

int hooked_print(int type, const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt ? fmt : "", args);
    va_end(args);

    auto lvl = console::LogLevel::Output;
    if (type == 2) lvl = console::LogLevel::Warning;
    else if (type >= 3) lvl = console::LogLevel::Error;
    console::SparkConsole::shared().log(buf, console::LogSource::Roblox, lvl);

    if (g_orig_print) {
        return g_orig_print(type, "%s", buf);
    }
    return 0;
}

std::uintptr_t find_library_base(const char* lib_name) {
    struct Ctx {
        const char* target;
        std::uintptr_t base;
    } ctx{lib_name, 0};

    dl_iterate_phdr([](struct dl_phdr_info* info, std::size_t, void* data) -> int {
        auto* c = static_cast<Ctx*>(data);
        if (info->dlpi_name && std::strstr(info->dlpi_name, c->target)) {
            c->base = static_cast<std::uintptr_t>(info->dlpi_addr);
            return 1;
        }
        return 0;
    }, &ctx);

    return ctx.base;
}

} // namespace

SparkBridge& SparkBridge::shared() {
    static SparkBridge instance;
    return instance;
}

SparkBridge::SparkBridge() {
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    start_time_ = std::chrono::duration<double>(now).count();
}

double SparkBridge::uptime_seconds() const {
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    return std::chrono::duration<double>(now).count() - start_time_;
}

void SparkBridge::initialize() {
    std::thread([this]() { attach_thread(); }).detach();
}

void SparkBridge::attach_thread() {
    state_ = BridgeState::WaitingLib;
    status_text_ = "Waiting libroblox.so";

    for (int i = 0; i < 60; ++i) {
        roblox_base_ = find_library_base("libroblox.so");
        if (roblox_base_ != 0) break;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    if (roblox_base_ == 0) {
        state_ = BridgeState::Error;
        status_text_ = "libroblox.so not found";
        console::SparkConsole::shared().error("[Spark] Timed out waiting for libroblox.so");
        return;
    }

    state_ = BridgeState::Attaching;
    status_text_ = "Attaching";
    console::SparkConsole::shared().info("[Spark] Found libroblox.so base");

    // Note: android_dump::print (0x1FBD1E0) in 2.750.2046 points inside nativeSetDefaultAppPolicyFile
    // with non-printf args (x1=0x3d), so skip hooking until matched to 2.750.2046.

    // Wait for TaskScheduler singleton to be initialized by Roblox
    for (int i = 0; i < 60; ++i) {
        std::uintptr_t scheduler = *reinterpret_cast<std::uintptr_t*>(roblox_base_ + android_dump::TaskSchedulerPtr);
        if (scheduler != 0) {
            state_ = BridgeState::Ready;
            status_text_ = "Ready";
            console::SparkConsole::shared().info("[Spark] TaskScheduler active. Luau compiler & bridge ready.");
            run_autoexec();
            return;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    state_ = BridgeState::Error;
    status_text_ = "Scheduler Null";
    console::SparkConsole::shared().error("[Spark] TaskSchedulerPtr remained null.");
}

void SparkBridge::install_print_hook() {
    void* print_addr = reinterpret_cast<void*>(roblox_base_ + android_dump::print);
    A64HookFunction(print_addr, reinterpret_cast<void*>(hooked_print), reinterpret_cast<void**>(&g_orig_print));
    console::SparkConsole::shared().info("[Spark] Hooked RBX::Print -> SparkConsole");
}

bool SparkBridge::execute_script(const std::string& source, const std::string& chunk_name) {
    if (source.empty()) return false;
    if (state_ != BridgeState::Ready || roblox_base_ == 0) {
        console::SparkConsole::shared().error("[Spark] Cannot execute: bridge not ready (" + status_text_ + ")");
        return false;
    }

    Luau::CompileOptions opts;
    opts.optimizationLevel = 1;
    opts.debugLevel = 1;
    std::string bytecode = Luau::compile(source, opts);
    if (bytecode.empty() || bytecode[0] == 0) {
        console::SparkConsole::shared().error("[Spark] Luau compile error in " + chunk_name);
        return false;
    }

    auto fn_luau_load = reinterpret_cast<FnLuauLoad>(roblox_base_ + android_dump::LuauLoad);
    auto fn_new_thread = reinterpret_cast<FnNewThread>(roblox_base_ + android_dump::Lua_NewThread);
    auto fn_sandbox = reinterpret_cast<FnSandboxThread>(roblox_base_ + android_dump::LuaLSandboxthread);
    auto fn_pcall = reinterpret_cast<FnPcall>(roblox_base_ + android_dump::LuaPcall);
    auto fn_settop = reinterpret_cast<FnSettop>(roblox_base_ + android_dump::LuaSettop);
    auto fn_tolstring = reinterpret_cast<FnTolstring>(roblox_base_ + android_dump::LuaTolstring);

    if (!lua_state_) {
        console::SparkConsole::shared().warn("[Spark] ScriptContext lua_State not yet bound; bytecode compiled (" +
                                             std::to_string(bytecode.size()) + " bytes).");
        return false;
    }

    void* thread_L = fn_new_thread(lua_state_);
    fn_sandbox(thread_L);

    int load_res = fn_luau_load(thread_L, chunk_name.c_str(), bytecode.data(), bytecode.size(), 0);
    if (load_res != 0) {
        const char* err = fn_tolstring(thread_L, -1, nullptr);
        console::SparkConsole::shared().error(std::string("[Spark] LuauLoad error: ") + (err ? err : "unknown"));
        fn_settop(thread_L, 0);
        return false;
    }

    int call_res = fn_pcall(thread_L, 0, 0, 0);
    if (call_res != 0) {
        const char* err = fn_tolstring(thread_L, -1, nullptr);
        console::SparkConsole::shared().error(std::string("[Spark] Runtime error: ") + (err ? err : "unknown"));
        fn_settop(thread_L, 0);
        return false;
    }

    console::SparkConsole::shared().info("[Spark] Executed " + chunk_name);
    return true;
}

void SparkBridge::run_autoexec() {
    for (const auto& path : fs::SparkFS::shared().autoexec_files()) {
        std::string content = fs::SparkFS::shared().read_file("autoexec/" + path.substr(path.find_last_of('/') + 1), false);
        if (!content.empty()) {
            execute_script(content, "@autoexec");
        }
    }
}

} // namespace spark::bridge

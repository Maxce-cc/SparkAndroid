#pragma once
#include <cstdint>
#include <string>

namespace spark::bridge {

enum class BridgeState {
    WaitingLib,
    Attaching,
    Ready,
    Error
};

class SparkBridge {
public:
    static SparkBridge& shared();

    void initialize();
    bool execute_script(const std::string& source, const std::string& chunk_name = "@Spark");
    void run_autoexec();

    BridgeState state() const { return state_; }
    const std::string& status_text() const { return status_text_; }
    std::uintptr_t roblox_base() const { return roblox_base_; }
    double uptime_seconds() const;

private:
    SparkBridge();
    void attach_thread();
    void install_print_hook();

    BridgeState state_ = BridgeState::WaitingLib;
    std::string status_text_ = "Waiting";
    std::uintptr_t roblox_base_ = 0;
    void* lua_state_ = nullptr;
    double start_time_ = 0.0;
};

} // namespace spark::bridge

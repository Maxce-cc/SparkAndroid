#include "SparkFS.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs_std = std::filesystem;

namespace spark::fs {

SparkFS& SparkFS::shared() {
    static SparkFS instance;
    return instance;
}

static std::string detect_package_name() {
    std::ifstream cmd("/proc/self/cmdline");
    std::string pkg;
    if (std::getline(cmd, pkg, '\0') && !pkg.empty()) {
        return pkg;
    }
    return "com.roblox.client";
}

SparkFS::SparkFS() {
    std::string pkg = detect_package_name();
    std::string app_files = "/data/data/" + pkg + "/files";
    std::error_code ec;
    if (fs_std::exists(app_files, ec)) {
        root_dir_ = app_files + "/Spark";
    } else {
        root_dir_ = "/data/local/tmp/Spark";
    }
    ensure_directories();
}

void SparkFS::ensure_directories() {
    std::error_code ec;
    for (const char* sub : {"", "/autoexec", "/scripts", "/workspace", "/crashlogs"}) {
        fs_std::create_directories(root_dir_ + sub, ec);
    }

    std::string main_luau = root_dir_ + "/scripts/main.luau";
    if (!fs_std::exists(main_luau, ec)) {
        std::ofstream out(main_luau);
        if (out) {
            out << "-- Spark Android | Luau Executor\n"
                << "local Players = game:GetService(\"Players\")\n"
                << "print(\"Hello from Spark Android:\", Players.LocalPlayer.Name)\n"
                << "print(\"Executor:\", identifyexecutor())\n";
        }
    }
}

std::string SparkFS::sanitize(const std::string& rel, const std::string& base) const {
    if (rel.find("..") != std::string::npos) return "";
    std::string clean = rel;
    while (!clean.empty() && clean.front() == '/') clean.erase(clean.begin());
    return base + "/" + clean;
}

std::string SparkFS::resolve_workspace(const std::string& rel) const {
    return sanitize(rel, root_dir_ + "/workspace");
}

std::string SparkFS::resolve_root(const std::string& rel) const {
    return sanitize(rel, root_dir_);
}

bool SparkFS::write_file(const std::string& rel, const std::string& content, bool in_workspace) const {
    std::string full = in_workspace ? resolve_workspace(rel) : resolve_root(rel);
    if (full.empty()) return false;
    std::error_code ec;
    fs_std::create_directories(fs_std::path(full).parent_path(), ec);
    std::ofstream out(full, std::ios::binary);
    if (!out) return false;
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    return true;
}

std::string SparkFS::read_file(const std::string& rel, bool in_workspace) const {
    std::string full = in_workspace ? resolve_workspace(rel) : resolve_root(rel);
    if (full.empty()) return "";
    std::ifstream in(full, std::ios::binary);
    if (!in) return "";
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::vector<std::string> SparkFS::list_scripts() const {
    std::vector<std::string> out;
    std::error_code ec;
    for (const char* dir : {"scripts", "autoexec", "workspace"}) {
        std::string p = root_dir_ + "/" + dir;
        if (!fs_std::exists(p, ec)) continue;
        for (const auto& entry : fs_std::directory_iterator(p, ec)) {
            if (entry.is_regular_file()) {
                out.push_back(std::string(dir) + "/" + entry.path().filename().string());
            }
        }
    }
    return out;
}

std::vector<std::string> SparkFS::autoexec_files() const {
    std::vector<std::string> out;
    std::error_code ec;
    std::string p = root_dir_ + "/autoexec";
    if (!fs_std::exists(p, ec)) return out;
    for (const auto& entry : fs_std::directory_iterator(p, ec)) {
        if (entry.is_regular_file()) {
            out.push_back(entry.path().string());
        }
    }
    return out;
}

} // namespace spark::fs

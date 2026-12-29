#include "SparkConsole.hpp"
#include <android/log.h>
#include <ctime>

namespace spark::console {

SparkConsole& SparkConsole::shared() {
    static SparkConsole instance;
    return instance;
}

void SparkConsole::log(const std::string& msg, LogSource src, LogLevel lvl) {
    std::time_t now = std::time(nullptr);
    std::tm tm_now{};
    localtime_r(&now, &tm_now);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", tm_now.tm_hour, tm_now.tm_min, tm_now.tm_sec);

    __android_log_print(
        lvl == LogLevel::Error ? ANDROID_LOG_ERROR : ANDROID_LOG_INFO,
        "Spark", "%s", msg.c_str()
    );

    std::lock_guard<std::mutex> lock(mu_);
    if (entries_.size() >= 1500) {
        entries_.erase(entries_.begin());
    }
    entries_.push_back(LogEntry{buf, msg, src, lvl});
}

void SparkConsole::info(const std::string& msg) { log(msg, LogSource::Spark, LogLevel::Output); }
void SparkConsole::warn(const std::string& msg) { log(msg, LogSource::Spark, LogLevel::Warning); }
void SparkConsole::error(const std::string& msg) { log(msg, LogSource::Spark, LogLevel::Error); }

void SparkConsole::clear() {
    std::lock_guard<std::mutex> lock(mu_);
    entries_.clear();
}

std::vector<LogEntry> SparkConsole::snapshot() {
    std::lock_guard<std::mutex> lock(mu_);
    return entries_;
}

} // namespace spark::console

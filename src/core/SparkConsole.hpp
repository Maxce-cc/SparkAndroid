#pragma once
#include <mutex>
#include <string>
#include <vector>

namespace spark::console {

enum class LogSource { Spark, Roblox };
enum class LogLevel { Output, Warning, Error };

struct LogEntry {
    std::string timestamp;
    std::string message;
    LogSource source;
    LogLevel level;
};

class SparkConsole {
public:
    static SparkConsole& shared();

    void log(const std::string& msg, LogSource src = LogSource::Spark, LogLevel lvl = LogLevel::Output);
    void info(const std::string& msg);
    void warn(const std::string& msg);
    void error(const std::string& msg);
    void clear();

    std::vector<LogEntry> snapshot();

private:
    SparkConsole() = default;
    std::mutex mu_;
    std::vector<LogEntry> entries_;
};

} // namespace spark::console

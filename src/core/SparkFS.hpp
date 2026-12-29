#pragma once
#include <string>
#include <vector>

namespace spark::fs {

class SparkFS {
public:
    static SparkFS& shared();

    void ensure_directories();
    const std::string& root() const { return root_dir_; }

    std::string resolve_workspace(const std::string& rel) const;
    std::string resolve_root(const std::string& rel) const;

    bool write_file(const std::string& rel, const std::string& content, bool in_workspace) const;
    std::string read_file(const std::string& rel, bool in_workspace) const;
    std::vector<std::string> list_scripts() const;
    std::vector<std::string> autoexec_files() const;

private:
    SparkFS();
    std::string sanitize(const std::string& rel, const std::string& base) const;
    std::string root_dir_;
};

} // namespace spark::fs

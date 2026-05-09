#pragma once

#include <filesystem>
#include <string>
#include <string_view>

namespace fs = std::filesystem;

namespace FileUtils
{
    auto get_datetime_subdir(std::string_view working_dir) -> fs::path;
    auto merge_paths_to_str(const auto& working_dir, auto file_name) -> std::string;
    auto get_exe_dir() -> std::string;
    void copy_file(const fs::path& source, const fs::path& destination, bool overwrite = false);
    void create_dir(std::string_view);
} // namespace FileUtils

auto FileUtils::merge_paths_to_str(const auto& working_dir, auto file_name) -> std::string
{
    return fs::absolute(fs::path(working_dir) / fs::path{ file_name }.string()).string();
}

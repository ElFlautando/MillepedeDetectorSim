#include "FileUtils.hpp"

#include <chrono>
#include <filesystem>
#include <fmt/chrono.h>
#include <fmt/format.h>
#include <string>
#include <string_view>

namespace fs = std::filesystem;

fs::path FileUtils::get_datetime_subdir(std::string_view working_dir)
{
    const auto now = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now());
    const auto dir_name = fmt::format("{:%Y-%m-%d_%H-%M-%S}", now);
    const auto path = fs::absolute(fs::path{ working_dir } / fs::path{ dir_name });
    fs::create_directories(path);
    return path;
}

void FileUtils::copy_file(const fs::path& source, const fs::path& destination, bool overwrite)
{
    auto opts = overwrite ? fs::copy_options::overwrite_existing : fs::copy_options::none;
    fs::copy_file(source, destination, opts);
}

auto FileUtils::get_exe_dir() -> std::string
{
    const auto self_path = fs::read_symlink("/proc/self/exe");
    return self_path.parent_path().string();
}

void FileUtils::create_dir(std::string_view dir_path)
{

    if (!fs::is_directory(dir_path))
    {
        fs::create_directory(dir_path);
    }
}

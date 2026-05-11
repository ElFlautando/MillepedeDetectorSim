#pragma once

#include <filesystem>
#include <string>
#include <string_view>

#ifdef HAS_CLI
#include <fmt/chrono.h>
#include <fmt/format.h>
#endif

namespace fs = std::filesystem;

namespace mps::FileUtils
{
#ifdef HAS_CLI
    inline auto get_datetime_subdir(std::string_view working_dir) -> fs::path
    {
        const auto now = std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now());
        const auto dir_name = fmt::format("{:%Y-%m-%d_%H-%M-%S}", now);
        const auto path = fs::absolute(fs::path{ working_dir } / fs::path{ dir_name });
        fs::create_directories(path);
        return path;
    }
#endif

    auto merge_paths_to_str(const auto& working_dir, auto file_name) -> std::string
    {
        return fs::absolute(fs::path(working_dir) / fs::path{ file_name }.string()).string();
    }

    inline auto get_exe_dir() -> std::string
    {
        const auto self_path = fs::read_symlink("/proc/self/exe");
        return self_path.parent_path().string();
    }

    inline void copy_file(const fs::path& source, const fs::path& destination, bool overwrite = false)
    {
        auto opts = overwrite ? fs::copy_options::overwrite_existing : fs::copy_options::none;
        fs::copy_file(source, destination, opts);
    }

    inline void create_dir(std::string_view dir_path)
    {

        if (!fs::is_directory(dir_path))
        {
            fs::create_directory(dir_path);
        }
    }
} // namespace mps::FileUtils

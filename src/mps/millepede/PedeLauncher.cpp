#include "mps/millepede/PedeLauncher.hpp"
#include <boost/process/v2/process.hpp>
#include <boost/process/v2/start_dir.hpp>
#include <boost/process/v2/stdio.hpp>
#include <exception>
#include <filesystem>
#include <fmt/base.h>
#include <fmt/core.h>
#include <fmt/format.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <print>

namespace fs = std::filesystem;
namespace bpv2 = boost::process::v2;

void PedeLauncher::launch()
{
    fs::create_directories(fs::path{ working_directory_ });
    const auto exe_string = fmt::format("{}/{}", binary_directory_, executable_);
    const auto steer_filepath = fs::absolute(fs::path{ working_directory_ } / fs::path{ steer_filename_ });
    auto launch_args = std::vector<std::string>{ "-i", steer_filepath.string() };
    auto exe_path = fs::absolute(fs::path(exe_string));
    if (not std::filesystem::exists(exe_path))
    {
        throw std::runtime_error(fmt::format("Command {:?} cannot be found or executed!", exe_string));
    }

    std::println("exe_str {}", exe_string);
    std::println("args {}", launch_args);

    try
    {
        auto pede_program = bpv2::process{ ios_,
                                           exe_path.string(),
                                           launch_args,
                                           bpv2::process_start_dir{ working_directory_ },
                                           bpv2::process_stdio{ .in = nullptr, .out = stdout, .err = stderr } };
        pede_program.async_wait(
            [](const std::error_code& err, int ret)
            {
                if (err)
                {
                    fmt::println("Error occurred from the pede program. Error message: {}", err.message());
                }
                fmt::println("The pede program is closed successfully with the return value: {}", ret);
            });
        ios_.run();
    }
    catch (std::exception& ex)
    {
        throw std::runtime_error(fmt::format("Error occurred when launching pede: {}", ex.what()));
    }
}

std::string PedeLauncher::end(std::string_view detector_name)
{
    auto old_result_path = fs::path{ working_directory_ } / fs::path{ "millepede.res" };

    if (not fs::exists(old_result_path))
    {
        fmt::println("Error: millepede.res doesn't exist!");
    }

    auto new_result_path = fs::path{ working_directory_ } / fs::path{ fmt::format("{}_t.res", detector_name) };
    fs::rename(old_result_path, new_result_path);
    return new_result_path;
}

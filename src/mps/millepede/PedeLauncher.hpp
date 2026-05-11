#pragma once

#include <boost/asio/io_context.hpp>
#include <string>
#include <string_view>

class PedeLauncher
{

  public:
    PedeLauncher() = default;
    void set_steer_filename(std::string_view filename) { steer_filename_ = filename; }
    void set_parameter_filename(std::string_view filename) { parameter_file_ = filename; }
    void set_binary_dir(std::string_view dir) { binary_directory_ = dir; }
    void set_working_dir(std::string_view dir) { working_directory_ = dir; }
    void launch();
    std::string end(std::string_view detector_name);

  private:
    boost::asio::io_context ios_;
    std::string steer_filename_ = "steer.txt";
    std::string parameter_file_;
    std::string binary_directory_ = ".";
    std::string working_directory_ = ".";
    std::string executable_ = "pede";
};

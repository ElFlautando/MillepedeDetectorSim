cmake_minimum_required(VERSION 3.27)

project(root_lin_fit)

include(GNUInstallDirs)

list(APPEND CMAKE_PREFIX_PATH $ENV{SIMPATH})

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_BUILD_TYPE RelWithDebInfo)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR}")

find_package(ROOT REQUIRED COMPONENTS Core ROOTNTuple MathCore RIO Hist)
find_package(magic_enum REQUIRED)
find_package(glaze REQUIRED)
find_package(CLI11 REQUIRED)
find_package(Boost REQUIRED COMPONENTS process )
find_package(fmt REQUIRED)

add_subdirectory(millipede)
add_subdirectory(src)

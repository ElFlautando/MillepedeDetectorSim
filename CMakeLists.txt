cmake_minimum_required(VERSION 3.27)

project(root_lin_fit LANGUAGES CXX C)

include(GNUInstallDirs)

list(APPEND CMAKE_PREFIX_PATH $ENV{SIMPATH})

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_BUILD_TYPE RelWithDebInfo)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR}"
)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR}"
)

option(LIB_MODE "Enable the build for library" OFF)

if(NOT LIB_MODE)
    include(FetchContent)
    FetchContent_Declare(
        millepede
        GIT_REPOSITORY https://github.com/YanzhaoW/Millepede-II.git
        GIT_TAG cmake
    )
    FetchContent_MakeAvailable(millepede)
    # add_subdirectory(millipede)

    find_package(
        ROOT
        REQUIRED
        COMPONENTS Core ROOTNTuple MathCore RIO Hist
    )
    find_package(magic_enum REQUIRED)
    find_package(glaze REQUIRED)
    find_package(CLI11 REQUIRED)

    set(Boost_NO_BOOST_CMAKE ON)
    find_package(Boost REQUIRED)
    find_package(fmt REQUIRED)

    # install(TARGETS mille EXPORT mps)
endif()
add_subdirectory(src)
add_subdirectory(test)

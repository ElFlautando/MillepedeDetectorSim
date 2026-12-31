add_library(mps SHARED)
target_sources(
    mps
    PUBLIC
        FILE_SET publicHeaders
            TYPE HEADERS
            BASE_DIRS ${CMAKE_SOURCE_DIR}/src
            FILES mps/MPS.hpp
)
target_compile_options(
    mps
    PRIVATE -Werror -Wall -Wextra -Wconversion -pedantic
)

message(STATUS "BUILDING PROJECT IN CLI MODE!")
target_compile_definitions(mps PUBLIC HAS_ROOT HAS_BOOST HAS_MILLEPEDE HAS_CLI)
target_link_libraries(
    mps
    PUBLIC # boost_headers::boost_headers
        Boost::headers
        Boost::process
        ROOT::Core
        ROOT::Hist
        ROOT::MathCore
        ROOT::RIO
        ROOT::ROOTNTuple
        fmt::fmt-header-only
        glaze::glaze
        centipede::centipede
        magic_enum::magic_enum
)

target_compile_options(mps PUBLIC "-Wno-#warnings")

# ====================================data gen=============================================
add_executable(app_datagen)
target_sources(app_datagen PRIVATE AppGen.cpp)
target_link_libraries(app_datagen PRIVATE mps CLI11::CLI11)

# ====================================mille gen=============================================
add_executable(app_millepede)
target_sources(app_millepede PRIVATE AppMille.cpp)
target_link_libraries(app_millepede PRIVATE mps CLI11::CLI11)

# ====================================Simulator=============================================
add_executable(simulate)
target_sources(simulate PRIVATE Simulator.cpp)
target_link_libraries(simulate PRIVATE mps CLI11::CLI11 spdlog::spdlog)
target_compile_features(simulate PRIVATE cxx_std_26)

install(TARGETS app_datagen app_millepede EXPORT mps)

add_subdirectory(mps)

target_link_libraries(mps PUBLIC data)

install(TARGETS mps EXPORT mps FILE_SET publicHeaders)

# install(PACKAGE_INFO mps EXPORT mps VERSION 1.0.0)

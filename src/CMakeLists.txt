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

if(NOT LIB_MODE)
    message(STATUS "BUILDING PROJECT IN CLI MODE!")
    target_compile_definitions(
        mps
        PUBLIC HAS_ROOT HAS_BOOST HAS_MILLEPEDE HAS_CLI
    )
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
    add_executable(app_datagen)
    target_sources(app_datagen PRIVATE AppGen.cpp)
    target_link_libraries(app_datagen PRIVATE mps CLI11::CLI11)

    add_executable(app_millepede)
    target_sources(app_millepede PRIVATE AppMille.cpp)
    target_link_libraries(app_millepede PRIVATE mps CLI11::CLI11)

    install(TARGETS app_datagen app_millepede EXPORT mps)
else()
    message(STATUS "BUILDING PROJECT IN LIBRARY MODE!")
endif()

add_subdirectory(mps)

target_link_libraries(mps PUBLIC data)

install(TARGETS mps EXPORT mps FILE_SET publicHeaders)

# install(PACKAGE_INFO mps EXPORT mps VERSION 1.0.0)

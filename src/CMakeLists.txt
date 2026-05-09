add_library(main_lib SHARED)
target_compile_options(
    main_lib
    PRIVATE -Werror -Wall -Wextra -Wconversion -pedantic
)

add_subdirectory(data)
add_subdirectory(utils)
add_subdirectory(data_generation)
add_subdirectory(json)
add_subdirectory(millepede)
add_subdirectory(detectors)
add_subdirectory(detector_utils)
add_subdirectory(fitter)

add_executable(app_datagen)
target_sources(app_datagen PRIVATE AppGen.cpp)
target_link_libraries(app_datagen PRIVATE main_lib CLI11::CLI11)

add_executable(app_millepede)
target_sources(app_millepede PRIVATE AppMille.cpp)
target_link_libraries(app_millepede PRIVATE main_lib CLI11::CLI11)

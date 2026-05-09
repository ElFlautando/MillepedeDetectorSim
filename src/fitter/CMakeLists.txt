target_sources(
    main_lib
    PRIVATE Fitter.cpp 
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES Fitter.hpp LinearModel.hpp
)

target_link_libraries(
    main_lib
    PRIVATE ROOT::Hist ROOT::MathCore
)

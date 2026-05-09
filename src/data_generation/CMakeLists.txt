target_sources(
    main_lib
    PRIVATE DataWriter.cpp 
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES DataWriter.hpp EventGenerator.hpp InitParamGenerator.hpp
)

target_link_libraries(
    main_lib
    PUBLIC Data ROOT::ROOTNTuple
    PRIVATE ROOT::Core ROOT::RIO ROOT::MathCore
)

target_sources(
    main_lib
    PRIVATE JsonIO.cpp RuntimeStructs.cpp ParamWriter.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES JsonIO.hpp  ConfigStructure.hpp RuntimeStructs.hpp ParamWriter.hpp
)

target_link_libraries(main_lib PUBLIC glaze::glaze)

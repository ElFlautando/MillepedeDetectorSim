target_sources(
    main_lib
    PRIVATE DetectorUtils.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                DetectorFwd.hpp
                DetectorTypes.hpp
                DetectorUtils.hpp
                InitDetector.hpp
)

target_link_libraries(main_lib PUBLIC magic_enum::magic_enum)

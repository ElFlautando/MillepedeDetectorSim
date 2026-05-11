if(NOT LIB_MODE)
    add_library(data SHARED)
else()
    add_library(data INTERFACE)
endif()

target_sources(
    data
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_SOURCE_DIR}/src
            FILES EventData.hpp MilleData.hpp
)

if(NOT LIB_MODE)
    if(TARGET millepede::mille)
        target_compile_definitions(data PUBLIC HAS_MILLEPEDE)
    endif()
    target_link_libraries(data PRIVATE ROOT::RIO)

    root_generate_dictionary(data_dict EventData.hpp MODULE data LINKDEF
                             DataLinkDef.hpp
    )
endif()

install(TARGETS data EXPORT mps FILE_SET HEADERS)

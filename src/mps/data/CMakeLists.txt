add_library(data SHARED)

target_sources(
    data
    PUBLIC
        FILE_SET HEADERS BASE_DIRS ${CMAKE_SOURCE_DIR}/src FILES EventData.hpp
)

if(TARGET millepede::mille)
    target_compile_definitions(data PUBLIC HAS_MILLEPEDE)
endif()
target_link_libraries(data PRIVATE ROOT::RIO)

root_generate_dictionary(data_dict EventData.hpp MODULE data LINKDEF
                         DataLinkDef.hpp
)

install(TARGETS data EXPORT mps FILE_SET HEADERS)

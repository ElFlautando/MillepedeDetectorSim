target_sources(
    main_lib
    PRIVATE RandomGenerator.cpp FileUtils.cpp DataUtils.cpp HistWriter.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES CommonAlias.hpp RandomGenerator.hpp FileUtils.hpp DataUtils.hpp HistWriter.hpp
)

target_link_libraries(main_lib PUBLIC ROOT::Core ROOT::Hist ROOT::RIO fmt::fmt Boost::headers )


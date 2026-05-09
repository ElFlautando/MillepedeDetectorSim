target_sources(
    main_lib
    PRIVATE PedeLauncher.cpp PedeResParser.cpp 
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES MillePedeAdaptor.hpp MilleFiles.hpp PedeLauncher.hpp PedeResParser.hpp
)

target_link_libraries(main_lib PUBLIC ROOT::Core ROOT::RIO millepede::mille fmt::fmt Boost::process )


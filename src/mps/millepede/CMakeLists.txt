if(NOT LIB_MODE)
    target_sources(
        mps
        PRIVATE PedeLauncher.cpp PedeResParser.cpp MillePedeAdaptor.cpp
        PUBLIC
            FILE_SET publicHeaders
                FILES
                    MilleFiles.hpp
                    MillePedeAdaptor.hpp
                    PedeLauncher.hpp
                    PedeResParser.hpp
    )
else()
    target_sources(
        mps
        PRIVATE MillePedeAdaptor.cpp
        PUBLIC FILE_SET publicHeaders FILES MillePedeAdaptor.hpp
    )
endif()

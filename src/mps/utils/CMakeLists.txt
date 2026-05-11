if(NOT LIB_MODE)
    target_sources(
        mps
        PRIVATE RandomGenerator.cpp DataUtils.cpp HistWriter.cpp
        PUBLIC
            FILE_SET publicHeaders
                FILES
                    CommonAlias.hpp
                    FileUtils.hpp
                    HistWriter.hpp
                    RandomGenerator.hpp
    )
else()
    target_sources(
        mps
        PRIVATE RandomGenerator.cpp DataUtils.cpp
        PUBLIC
            FILE_SET publicHeaders
                FILES CommonAlias.hpp RandomGenerator.hpp DataUtils.hpp
    )
endif()

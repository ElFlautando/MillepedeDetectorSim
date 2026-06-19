if(NOT LIB_MODE)
    target_sources(
        mps
        PRIVATE DataWriter.cpp
        PUBLIC
            FILE_SET publicHeaders
                FILES DataWriter.hpp EventGenerator.hpp InitParamGenerator.hpp
    )
else()
    target_sources(mps PUBLIC FILE_SET publicHeaders FILES EventGenerator.hpp InitParamGenerator.hpp)
endif()

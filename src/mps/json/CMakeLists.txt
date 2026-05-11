if(NOT LIB_MODE)
    target_sources(
        mps
        PRIVATE JsonIO.cpp RuntimeStructs.cpp ParamWriter.cpp
        PUBLIC
            FILE_SET publicHeaders
                FILES
                    JsonIO.hpp
                    ConfigStructure.hpp
                    RuntimeStructs.hpp
                    ParamWriter.hpp
    )
else()
    target_sources(
        mps
        PRIVATE RuntimeStructs.cpp
        PUBLIC
            FILE_SET publicHeaders FILES RuntimeStructs.hpp ConfigStructure.hpp
    )
endif()

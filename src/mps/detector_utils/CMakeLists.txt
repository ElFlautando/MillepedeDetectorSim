target_sources(
    mps
    PRIVATE DetectorUtils.cpp
    PUBLIC
        FILE_SET publicHeaders
            FILES
                DetectorFwd.hpp
                DetectorTypes.hpp
                DetectorUtils.hpp
                InitDetector.hpp
)

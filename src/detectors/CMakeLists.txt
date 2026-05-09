target_sources(
    main_lib
    PRIVATE Detector.cpp GeneralizedDetector.cpp SimpleDetector.cpp SinusoidalDetector.cpp ExponentialDetector.cpp QuadraticDetector.cpp  
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
            FILES
                Detector.hpp
                DetectorConcept.hpp
                GeneralizedDetector.hpp
                SimpleDetector.hpp
                SinusoidalDetector.hpp
                ExponentialDetector.hpp
                QuadraticDetector.hpp
)

target_link_libraries(main_lib PUBLIC magic_enum::magic_enum)

if(NOT LIB_MODE)
    target_sources(
        mps
        PRIVATE Fitter.cpp
        PUBLIC FILE_SET publicHeaders FILES Fitter.hpp LinearModel.hpp
    )
    target_link_libraries(mps PRIVATE ROOT::Hist ROOT::MathCore)
else()
    target_sources(
        mps
        PRIVATE Fitter.cpp
        PUBLIC FILE_SET publicHeaders FILES Fitter.hpp
    )
    find_package(GSL REQUIRED)
    target_link_libraries(mps PRIVATE GSL::gsl)
endif()

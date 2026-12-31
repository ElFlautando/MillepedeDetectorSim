#pragma once

#include "mps/detectors/Detector.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <concepts>
#include <cstddef>
#include <string_view>

namespace millepede
{
    struct MilleDataPoint;
}

namespace mps
{
    struct PedeResult;

    template <typename D>
    concept DetectorConcept =
        std::derived_from<D, Detector> &&
        requires(D detector, const D const_detector, size_t idx, double y_val, std::string_view name) {
            { detector.set_name(name) };
            { const_detector.x_response(idx) } -> std::convertible_to<double>;
            { const_detector.y_response(idx, y_val) } -> std::convertible_to<double>;
            { const_detector.get_module_position(idx) } -> std::convertible_to<double>;
            { const_detector.get_params_vec_ref() } -> std::convertible_to<PerParamModuleValue>;
            { const_detector.get_stddev_vec_ref() } -> std::convertible_to<PerParamModuleValue>;
            { const_detector.get_num_modules() } -> std::convertible_to<size_t>;
            { const_detector.get_num_params() } -> std::convertible_to<size_t>;
        };

    // template <typename D>
    // concept LinearDetector = DetectorConcept<D> && requires(const D const_detector,
    //                                                         double y_0,
    //                                                         double y_meas,
    //                                                         size_t module_idx,
    //                                                         const LocalDerivatives& loc_derivs_inner,
    //                                                         double sigma) {
    //     {
    //         const_detector.get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, sigma)
    //     } -> std::convertible_to<typename millepede::MilleDataPoint>;
    // };

    // template <typename D>
    // concept NonlinearDetector = DetectorConcept<D> && requires(const D const_detector,
    //                                                            double y_meas,
    //                                                            double y_0,
    //                                                            size_t module_idx,
    //                                                            const LocalDerivatives& loc_derivs_inner,
    //                                                            double sigma) {
    //     {
    //         const_detector.get_mille_point(y_meas, y_0, module_idx, loc_derivs_inner, sigma)
    //     } -> std::convertible_to<typename millepede::MilleDataPoint>;
    // };

    template <typename D>
    concept needsParameterTransformation =
        DetectorConcept<D> && requires(const D const_detector, const PerParamModulePair& param_stddev_pair) {
            { const_detector.get_transformed_parameters() } -> std::convertible_to<PerParamModulePair>;
            { const_detector.get_transformed_parameters(param_stddev_pair) } -> std::convertible_to<PerParamModulePair>;
            {
                const_detector.get_inverse_transformed_parameters(param_stddev_pair)
            } -> std::convertible_to<PerParamModulePair>;
        };
} // namespace mps

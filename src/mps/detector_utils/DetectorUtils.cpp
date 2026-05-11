
#include "mps/detector_utils/DetectorUtils.hpp"
#include "mps/json/ConfigStructure.hpp"
#include "mps/utils/CommonAlias.hpp"

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#ifdef HAS_CLI
#include "mps/detector_utils/DetectorTypes.hpp"

#include "magic_enum/magic_enum.hpp"
#include <optional>
#include <print>
#include <ranges>
#include <string_view>
#endif

namespace mps
{

    auto DetectorUtils::get_param_names(const DetectorSpec& spec) -> std::vector<std::string>
    {

        auto parameter_names = std::vector<std::string>{};
        parameter_names.reserve(spec.stddevs.size());
        std::ranges::transform(spec.stddevs,
                               std::back_inserter(parameter_names),
                               [](const NamedVariable<double>& stddev) { return stddev.first; });

        return parameter_names;
    }

#ifdef HAS_CLI
    namespace
    {
        constexpr auto NUM_PARAMETERS_BY_DETECTOR = { 1, 2, 2, 2, 3 };
    }

    auto DetectorUtils::get_type(std::string_view type_str) -> std::optional<DetectorType>
    {
        return magic_enum::enum_cast<DetectorType>(type_str);
    }

    void DetectorUtils::list_types()
    {

        std::println("Available detector types: \n");
        std::println("{:20} {:15} ", "Keyword", "Number of parameters");

        for (auto [type, num_params] :
             std::views::zip(magic_enum::enum_values<DetectorType>(), NUM_PARAMETERS_BY_DETECTOR))
        {
            auto type_str = magic_enum::enum_name(type);

            std::println("{:20} {:15}", type_str, num_params);
        }
    }
#endif

} // namespace mps

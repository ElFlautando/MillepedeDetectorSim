
#include "mps/detector_utils/DetectorUtils.hpp"

#ifdef HAS_CLI
#include "mps/json/ConfigStructure.hpp"
#include "mps/utils/CommonAlias.hpp"
#include <string>
#include <vector>

#include "mps/detector_utils/DetectorTypes.hpp"
#include <algorithm>
#include <iterator>

#include "magic_enum/magic_enum.hpp"
#include <optional>
#include <print>
#include <ranges>
#include <string_view>
#endif

namespace mps
{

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

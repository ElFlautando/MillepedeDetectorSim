#include "mps/MPS.hpp"
#include "mps/detector_utils/InitDetector.hpp"

auto main() -> int
{
    const auto config = mps::MPSConfig{};

    auto detector = mps::DetectorFactory::make_detector(mps::DetectorType::linear, config.detector.spec);
    return detector.visit(
        [&config](auto& det) -> auto
        {
            auto mps = mps::MPS{ config, det };
            mps.init();

            const auto& true_pars_t = mps.get_true_pars_t();

            if (true_pars_t.empty())
            {
                std::println(stderr, "transformed parameters empty!");
                return EXIT_FAILURE;
            }
            for (const auto& [key, val] : true_pars_t)
            {
                std::println("key: {}, value: {}", key, val);
            }

            for (auto _ : std::views::iota(0, 100))
            {
                auto entry_span = mps.generate_one_entry_data();
            }
            return EXIT_SUCCESS;
        });
}

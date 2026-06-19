#include "mps/MPS.hpp"

auto main() -> int
{
    const auto config = mps::MPSConfig{};

    auto mps = mps::MPS<mps::DetectorType::generalized>{ config };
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

    return 0;
}

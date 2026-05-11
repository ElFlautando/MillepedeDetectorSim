#include "mps/MPS.hpp"
#include <print>

auto main() -> int
{
    const auto config = mps::MPSConfig{};

    auto mps = mps::MPS<mps::DetectorType::generalized>{ config };
    mps.init();

    for (auto _ : std::views::iota(0, 100))
    {
        auto entry_span = mps.generate_one_entry_data();
        std::println("entry size: {}", entry_span.size());
    }

    return 0;
}

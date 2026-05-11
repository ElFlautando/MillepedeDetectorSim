#include "mps/utils/RandomGenerator.hpp"

#include <cmath>
#include <random>

namespace mps
{
    std::mt19937_64 RandomGenerator::rnd_generator_{ std::random_device{}() };

    auto RandomGenerator::sample_uniform(double lower_bound, double upper_bound) -> double
    {
        auto uniform_dist = std::uniform_real_distribution(lower_bound, upper_bound);
        return uniform_dist(rnd_generator_);
    }

    auto RandomGenerator::sample_normal(double mean, double stddev) -> double
    {
        return std::normal_distribution{ mean, stddev }(rnd_generator_);
    }

    auto RandomGenerator::sample_cos() -> double
    {
        const auto uniform_val = sample_uniform(0.0, 1.0);
        return std::asin((2 * uniform_val) - 1);
    }

    auto RandomGenerator::sample_cos_sq() -> double
    {
        while (true)
        {
            const auto uniform_sample = sample_uniform(0.0, 1.0);
            const auto sample = sample_cos();

            if (uniform_sample < std::cos(sample))
            {
                return sample;
            }
        }
    }

    auto RandomGenerator::sample_cos_sq_uni_mix(double mix) -> double
    {
        if (sample_uniform(0.0, 1.0) < mix)
        {
            return sample_cos_sq();
        }
        return sample_uniform(-M_PI_2, M_PI_2);
    }

} // namespace mps

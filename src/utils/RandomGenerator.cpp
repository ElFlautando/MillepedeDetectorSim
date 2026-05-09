#include "RandomGenerator.hpp"

#include <cmath>
#include <random>

std::mt19937_64 RandomGenerator::rnd_generator_{ std::random_device{}() };

double RandomGenerator::sample_uniform(double lower_bound, double upper_bound)
{
    auto uniform_dist = std::uniform_real_distribution(lower_bound, upper_bound);
    return uniform_dist(rnd_generator_);
}

double RandomGenerator::sample_normal(double mean, double stddev)
{
    return std::normal_distribution{ mean, stddev }(rnd_generator_);
}

double RandomGenerator::sample_cos()
{
    const auto uniform_val = sample_uniform(0.0, 1.0);
    return std::asin((2 * uniform_val) - 1);
}

double RandomGenerator::sample_cos_sq()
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

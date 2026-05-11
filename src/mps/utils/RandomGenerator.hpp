#pragma once

#include <random>

namespace mps
{
    class RandomGenerator
    {
      public:
        RandomGenerator() = default;

        static double sample_uniform(double lower_bound, double upper_bound);
        static double sample_cos();
        static double sample_cos_sq();
        static double sample_normal(double mean, double stddev);
        static auto sample_cos_sq_uni_mix(double mix) -> double;

      private:
        static std::mt19937_64 rnd_generator_;
    };
} // namespace mps

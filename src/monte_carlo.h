#ifndef OPTIONS_PRICING_MONTE_CARLO_H
#define OPTIONS_PRICING_MONTE_CARLO_H

#include <cstdint>

#include "option_inputs.h"

namespace pricing
{
    // NOTE: sample standard deviation divides by (paths - 1)
    struct AtLeastTwo
    {
        static constexpr bool is_valid(double value) noexcept
        {
            return value >= 2.0;
        }

        static constexpr char const* rule = "value must be at least 2";
    };

    // NOTE: path count and seed are both integers (I.24)
    using PathCount = StrongType<std::uint64_t, struct PathCountTag, AtLeastTwo>;
    using Seed = StrongType<std::uint64_t, struct SeedTag, Unchecked>;

    struct MonteCarloSettings
    {
        PathCount paths;
        Seed seed;
    };

    // NOTE: price and its error are returned together (F.21)
    struct MonteCarloResult
    {
        double price;
        double standard_error;
    };

    MonteCarloResult monte_carlo_call(OptionInputs const& inputs, MonteCarloSettings const& settings) noexcept;
}

#endif

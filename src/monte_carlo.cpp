#include "monte_carlo.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>

namespace pricing
{
    // NOTE: same seed and build give same result (distributions and std::exp differ between libraries)
    // TODO: give each worker stream that does not overlap (when work is split across machines)
    MonteCarloResult monte_carlo_call(OptionInputs const& inputs, MonteCarloSettings const& settings) noexcept
    {
        double const sigma = inputs.sigma.value;
        double const r = inputs.r.value;
        double const s = inputs.s.value;
        double const k = inputs.k.value;
        double const t = inputs.t.value;

        std::uint64_t const paths = settings.paths.value;

        double const total_volatility = sigma * std::sqrt(t);
        double const discount = std::exp(-r * t);

        // NOTE: if t or sigma is 0, then every path ends at s * exp(r * t)
        if (total_volatility == 0.0)
        {
            return {std::max(s - k * discount, 0.0), 0.0};
        }

        // NOTE: risk-neutral drift with Ito correction (Hull, eq. 20.17)
        double const drift = (r - (sigma * sigma) / 2.0) * t;

        std::mt19937_64 engine{settings.seed.value};
        std::normal_distribution<double> normal{0.0, 1.0};

        // NOTE: Welford update (sum of squares loses precision)
        double mean = 0.0;
        double sum_squared_deviations = 0.0;

        for (std::uint64_t i = 1; i <= paths; ++i)
        {
            double const z = normal(engine);
            double const s_t = s * std::exp(drift + total_volatility * z);
            double const payoff = std::max(s_t - k, 0.0);

            double const delta = payoff - mean;
            mean += delta / static_cast<double>(i);
            sum_squared_deviations += delta * (payoff - mean);
        }

        double const variance = sum_squared_deviations / static_cast<double>(paths - 1);
        double const standard_error = std::sqrt(variance / static_cast<double>(paths));

        // NOTE: discount scales mean and error (Hull, 20.6)
        return {discount * mean, discount * standard_error};
    }
}

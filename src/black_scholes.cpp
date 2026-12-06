#include "black_scholes.h"

#include <algorithm>
#include <cmath>
#include <numbers>

// NOTE: second file needs pricing
namespace pricing
{
    double normal_cdf(double const x) noexcept
    {
        return 0.5 * std::erfc(-x / std::numbers::sqrt2);
    }

    // TODO: batch via arrays (after benchmark)
    //       See: A Tour of C++, 17.10 [4], p. 235
    double black_scholes_call(OptionInputs const& inputs) noexcept
    {
        double const sigma = inputs.sigma.value;
        double const r = inputs.r.value;
        double const s = inputs.s.value;
        double const k = inputs.k.value;
        double const t = inputs.t.value;

        double const total_volatility = sigma * std::sqrt(t);
        double const pv_k = k * std::exp(-r * t);

        // NOTE: if t or sigma is 0, then CDF is 1 for s > pv_k
        if (total_volatility == 0.0)
        {
            return std::max(s - pv_k, 0.0);
        }

        double const d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2.0) * t);
        double const d2 = d1 - total_volatility;

        double const call_price = normal_cdf(d1) * s - normal_cdf(d2) * pv_k;
        return call_price;
    }
}

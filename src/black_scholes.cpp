#include <cmath>

const double n(const double x)
{
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

/* TODO: batch via arrays (after benchmark) */
/* TODO: fix t == 0 and sigma == 0 via math */
/* TODO: assert preconditions               */
/* TODO: add noexcept                       */

const double black_scholes(const double sigma, const double r, const double s, const double k, const double t)
{
    const double total_volatility = sigma * std::sqrt(t);
    const double d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2) * t);
    const double d2 = d1 - total_volatility;
    const double pv_k = k * std::exp(-r * t);
    
    return n(d1) * s - n(d2) * pv_k;
}

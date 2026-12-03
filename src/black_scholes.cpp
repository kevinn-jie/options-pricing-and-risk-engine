#include <cmath>

const double n(const double x)
{
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

// TODO: batch via arrays (after benchmark)
// TODO: fix t == 0 and sigma == 0 via math
// TODO: assert preconditions (s, k, t, and sigma must be positive; do not rely on errno)
// TODO: group the five double parameters into a struct (they are easy to swap by mistake)
// TODO: rename n to normal_cdf (the Greeks will also need normal_pdf)
// TODO: rename black_scholes to black_scholes_call (it prices only calls)
// TODO: add a header and a namespace (when a second file needs the pricer)
// TODO: replace std::sqrt(2.0) with std::numbers::sqrt2 (C++20 compile-time constant)
// TODO: return double, not const double (const has no effect here)

const double black_scholes(const double sigma, const double r, const double s, const double k, const double t) noexcept
{
    const double total_volatility = sigma * std::sqrt(t);
    const double d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2) * t);
    const double d2 = d1 - total_volatility;
    const double pv_k = k * std::exp(-r * t);

    const double c = n(d1) * s - n(d2) * pv_k;
    return c;
}

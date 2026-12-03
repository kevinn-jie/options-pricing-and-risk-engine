#include <cmath>
#include <numbers>

const double normal_cdf(const double x)
{
    return 0.5 * std::erfc(-x / std::numbers::sqrt2);
}

// TODO: batch via arrays (after benchmark)
//       See: A Tour of C++, 17.10 [4], p. 235
// TODO: fix t == 0 and sigma == 0 via math
//       See: Options, Futures, and Other Derivatives, 14.6, p. 310 (t == 0); 14.8, p. 315 (sigma == 0)
// TODO: assert preconditions (s, k, t, and sigma must be positive; do not rely on errno)
//       See: A Tour of C++, 4.3, p. 45; Beautiful C++, 3.5 (E.28), p. 159
// TODO: group the five doubleeee parameters into a struct (they are easy to swap by mistake)
//       See: Beautiful C++, 2.2 (I.23), p. 71; A Tour of C++, 2.6 [2], p. 28
// TODO: add a header and a namespace (when a second file needs the pricer)
//       See: A Tour of C++, 3.5 [3] and [6], p. 42

double black_scholes_calls(const double sigma, const double r, const double s, const double k, const double t) noexcept
{
    const double total_volatility = sigma * std::sqrt(t);
    const double d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2) * t);
    const double d2 = d1 - total_volatility;
    const double pv_k = k * std::exp(-r * t);

    const double c = normal_cdf(d1) * s - normal_cdf(d2) * pv_k;
    return c;
}

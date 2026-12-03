#include <cmath>

const double n(const double x)
{
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

// TODO: batch via arrays (after benchmark)
//       See: A Tour of C++, 17.10 [4], p. 235
// TODO: fix t == 0 and sigma == 0 via math
//       See: Options, Futures, and Other Derivatives, 14.6, p. 310 (t == 0); 14.8, p. 315 (sigma == 0)
// TODO: assert preconditions (s, k, t, and sigma must be positive; do not rely on errno)
//       See: A Tour of C++, 4.3, p. 45; Beautiful C++, 3.5 (E.28), p. 159
// TODO: group the five double parameters into a struct (they are easy to swap by mistake)
//       See: Beautiful C++, 2.2 (I.23), p. 71; A Tour of C++, 2.6 [2], p. 28
// TODO: rename n to normal_cdf (the Greeks will also need normal_pdf)
//       See: A Tour of C++, 1.10 [23] and [24], p. 19
// TODO: rename black_scholes to black_scholes_call (it prices only calls)
//       See: A Tour of C++, 1.10 [7], p. 19
// TODO: add a header and a namespace (when a second file needs the pricer)
//       See: A Tour of C++, 3.5 [3] and [6], p. 42
// TODO: replace std::sqrt(2.0) with std::numbers::sqrt2 (C++20 compile-time constant)
//       See: A Tour of C++, 17.9, p. 234; Beautiful C++, 4.4 (Con.5), p. 213
// TODO: return double, not const double (const has no effect here)
//       See: C++ Core Guidelines (online), F.49

const double black_scholes(const double sigma, const double r, const double s, const double k, const double t) noexcept
{
    const double total_volatility = sigma * std::sqrt(t);
    const double d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2) * t);
    const double d2 = d1 - total_volatility;
    const double pv_k = k * std::exp(-r * t);

    const double c = n(d1) * s - n(d2) * pv_k;
    return c;
}

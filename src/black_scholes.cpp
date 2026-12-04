#include <cmath>
#include <numbers>

// NOTE: Black-Scholes variables are same type (I.24)
template <typename T, typename Tag>
struct StrongType
{
    explicit constexpr StrongType(T value_) noexcept : value(value_) {}
    T value;
};

using Sigma = StrongType<double, struct SigmaTag>;
using InterestRate = StrongType<double, struct InterestRateTag>;
using SpotPrice = StrongType<double, struct SpotPriceTag>;
using StrikePrice = StrongType<double, struct StrikePriceTag>;
using ExpirationTime = StrongType<double, struct ExpirationTimeTag>;

// NOTE: black_scholes_calls takes many arguments (Beautiful C++ 71)
struct BlackScholesVariables
{
    Sigma sigma;
    InterestRate r;
    SpotPrice s;
    StrikePrice k;
    ExpirationTime t;
};

double normal_cdf(double const x) noexcept
{
    return 0.5 * std::erfc(-x / std::numbers::sqrt2);
}

// TODO: batch via arrays (after benchmark)
//       See: A Tour of C++, 17.10 [4], p. 235
// TODO: fix t == 0 and sigma == 0 via math
//       See: Options, Futures, and Other Derivatives, 14.6, p. 310 (t == 0); 14.8, p. 315 (sigma == 0)
// TODO: assert preconditions (s, k, t, and sigma must be positive; do not rely on errno)
//       See: A Tour of C++, 4.3, p. 45; Beautiful C++, 3.5 (E.28), p. 159
// TODO: add a header and a namespace (when a second file needs the pricer)
//       See: A Tour of C++, 3.5 [3] and [6], p. 42

double black_scholes_calls(BlackScholesVariables const& variables) noexcept
{
    double const sigma = variables.sigma.value;
    double const r = variables.r.value;
    double const s = variables.s.value;
    double const k = variables.k.value;
    double const t = variables.t.value;

    double const total_volatility = sigma * std::sqrt(t);
    double const d1 = (1.0 / total_volatility) * (std::log(s / k) + (r + (sigma * sigma) / 2) * t);
    double const d2 = d1 - total_volatility;
    double const pv_k = k * std::exp(-r * t);

    double const c = normal_cdf(d1) * s - normal_cdf(d2) * pv_k;
    return c;
}

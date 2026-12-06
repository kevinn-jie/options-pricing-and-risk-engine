#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

// TODO: add a header and a namespace (when a second file needs the pricer)
//       See: A Tour of C++, 3.5 [3] and [6], p. 42
// TODO: add check policy changes to project documentation

// NOTE: check policies for Black-Scholes variables
struct Positive
{
    static constexpr bool is_valid(double value) noexcept
    {
        return value > 0.0;
    }

    static constexpr char const* rule = "value must be positive"; 
};

struct NonNegative
{
    static constexpr bool is_valid(double value) noexcept
    {
        return value >= 0.0;
    }

    static constexpr char const* rule = "value must be positive"; 
};

struct Unchecked
{
    static constexpr bool is_valid(double value) noexcept
    {
        return true;
    }

    static constexpr char const* rule = ""; 
};

// NOTE: Black-Scholes variables are same type (I.24)
template <typename T, typename Tag, typename Check = Unchecked>
class StrongType
{
public:
    explicit constexpr StrongType(T const& value_) : value(value_)
    {
        if (!Check::is_valid(value_))
        {
            throw std::invalid_argument(Check::rule);
        }
    }

    T value;
};

using Sigma = StrongType<double, struct SigmaTag, NonNegative>;
using InterestRate = StrongType<double, struct InterestRateTag, Unchecked>;
using SpotPrice = StrongType<double, struct SpotPriceTag, Positive>;
using StrikePrice = StrongType<double, struct StrikePriceTag, Positive>;
using ExpirationTime = StrongType<double, struct ExpirationTimeTag, NonNegative>;

// NOTE: black_scholes_call takes many arguments (I.24)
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
double black_scholes_call(BlackScholesVariables const& variables) noexcept
{
    double const sigma = variables.sigma.value;
    double const r = variables.r.value;
    double const s = variables.s.value;
    double const k = variables.k.value;
    double const t = variables.t.value;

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

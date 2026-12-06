#ifndef OPTIONS_PRICING_OPTION_INPUTS_H
#define OPTIONS_PRICING_OPTION_INPUTS_H

#include <stdexcept>

namespace pricing
{
    // NOTE: check policies for option inputs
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

        static constexpr char const* rule = "value must be non-negative";
    };

    struct Unchecked
    {
        static constexpr bool is_valid(double value) noexcept
        {
            return true;
        }

        static constexpr char const* rule = "";
    };

    // NOTE: option inputs are same type (I.24)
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

    // NOTE: pricers take many arguments (I.24)
    // NOTE: shared by Black-Scholes and Monte Carlo pricers
    struct OptionInputs
    {
        Sigma sigma;
        InterestRate r;
        SpotPrice s;
        StrikePrice k;
        ExpirationTime t;
    };
}

#endif

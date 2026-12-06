#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <stdexcept>

#include "black_scholes.h"
#include "monte_carlo.h"

namespace
{
    int failures = 0;

    void check(bool const condition, char const* name)
    {
        std::printf("%s  %s\n", condition ? "PASS" : "FAIL", name);

        if (!condition)
        {
            ++failures;
        }
    }

    pricing::OptionInputs make_inputs(double sigma, double r, double s, double k, double t)
    {
        return {
            pricing::Sigma(sigma),
            pricing::InterestRate(r),
            pricing::SpotPrice(s),
            pricing::StrikePrice(k),
            pricing::ExpirationTime(t)
        };
    }

    template <typename Constructor>
    bool throws_invalid_argument(Constructor construct)
    {
        try
        {
            construct();
        }

        catch (std::invalid_argument const&)
        {
            return true;
        }

        return false;
    }

    // NOTE: Hull, Example 14.6, p. 315 (c = 4.76)
    void test_black_scholes_hull_14_6()
    {
        double const price = black_scholes_call(make_inputs(0.2, 0.1, 42.0, 40.0, 0.5));
        
        check(
            std::abs(price - 4.76) < 0.005,
            "black_scholes_call matches Hull Example 14.6"
        );
    }

    // NOTE: Hull, Example 20.8, p. 451 (BSM price = 4.817)
    void test_black_scholes_hull_20_8()
    {
        double const price = black_scholes_call(make_inputs(0.3, 0.05, 50.0, 50.0, 0.5));
        
        check(
            std::abs(price - 4.817) < 0.0005, 
            "black_scholes_call matches Hull Example 20.8"
        );
    }

    void test_black_scholes_degenerate()
    {
        double const zero_sigma = black_scholes_call(make_inputs(0.0, 0.05, 50.0, 45.0, 1.0));

        check(
            zero_sigma == std::max(50.0 - 45.0 * std::exp(-0.05), 0.0), 
            "black_scholes_call with sigma = 0"
        );

        double const zero_time = black_scholes_call(make_inputs(0.3, 0.05, 50.0, 45.0, 0.0));

        check(
            zero_time == 5.0, 
            "black_scholes_call with t = 0"
        );
    }

    // NOTE: 4 standard errors (1.96 fails a correct pricer 5% of the time)
    void test_monte_carlo_matches_black_scholes()
    {
        struct Case
        {
            char const* name;
            pricing::OptionInputs inputs;
        };

        Case const cases[] = {
            { "monte_carlo_call matches Black-Scholes (at the money)", make_inputs(0.3, 0.05, 50.0, 50.0, 0.5) },
            { "monte_carlo_call matches Black-Scholes (in the money)", make_inputs(0.2, 0.03, 120.0, 100.0, 1.0) },
            { "monte_carlo_call matches Black-Scholes (out of the money)", make_inputs(0.25, 0.01, 80.0, 100.0, 0.25) },
            { "monte_carlo_call matches Black-Scholes (negative rate)", make_inputs(0.5, -0.01, 100.0, 100.0, 2.0) },
        };

        for (Case const& c : cases)
        {
            double const expected = pricing::black_scholes_call(c.inputs);
            pricing::MonteCarloResult const result = monte_carlo_call(c.inputs, { pricing::PathCount{1'000'000}, pricing::Seed{42} });

            check(
                std::abs(result.price - expected) < 4.0 * result.standard_error,
                c.name
            );
        }
    }

    // NOTE: standard error falls as 1 / sqrt(paths) (Hull, 20.6)
    void test_monte_carlo_standard_error_scaling()
    {
        pricing::OptionInputs const inputs = make_inputs(0.3, 0.05, 50.0, 50.0, 0.5);
        pricing::MonteCarloResult const fewer = monte_carlo_call(inputs, { pricing::PathCount{250'000}, pricing::Seed{7} });
        pricing::MonteCarloResult const more = monte_carlo_call(inputs, { pricing::PathCount{1'000'000}, pricing::Seed{7} });

        double const ratio = fewer.standard_error / more.standard_error;

        check(
            ratio > 1.9 && ratio < 2.1,
            "monte_carlo_call standard error halves with 4x paths"
        );
    }

    void test_monte_carlo_seeds()
    {
        pricing::OptionInputs const inputs = make_inputs(0.3, 0.05, 50.0, 50.0, 0.5);
        pricing::MonteCarloResult const first = monte_carlo_call(inputs, { pricing::PathCount{100'000}, pricing::Seed{1} });
        pricing::MonteCarloResult const again = monte_carlo_call(inputs, { pricing::PathCount{100'000}, pricing::Seed{1} });
        pricing::MonteCarloResult const other = monte_carlo_call(inputs, { pricing::PathCount{100'000}, pricing::Seed{2} });

        check(
            first.price == again.price && first.standard_error == again.standard_error,
            "monte_carlo_call same seed gives same result"
        );

        check(
            first.price != other.price,
            "monte_carlo_call different seeds give different results"
        );
    }

    void test_monte_carlo_degenerate()
    {
        pricing::OptionInputs const inputs = make_inputs(0.0, 0.05, 50.0, 45.0, 1.0);
        pricing::MonteCarloResult const result = monte_carlo_call(inputs, {pricing::PathCount{2}, pricing::Seed{1}});

        check(
            result.price == black_scholes_call(inputs) && result.standard_error == 0.0,
            "monte_carlo_call with sigma = 0"
        );
    }

    void test_input_checks()
    {
        check(throws_invalid_argument([] { pricing::Sigma{-1.0}; }), "Sigma{-1} throws");
        check(throws_invalid_argument([] { pricing::SpotPrice{0.0}; }), "SpotPrice{0} throws");
        check(throws_invalid_argument([] { pricing::StrikePrice{0.0}; }), "StrikePrice{0} throws");
        check(throws_invalid_argument([] { pricing::ExpirationTime{-1.0}; }), "ExpirationTime{-1} throws");
        check(throws_invalid_argument([] { pricing::PathCount{1}; }), "PathCount{1} throws");

        check(!throws_invalid_argument([] { pricing::Sigma{0.0}; }), "Sigma{0} is valid");
        check(!throws_invalid_argument([] { pricing::ExpirationTime{0.0}; }), "ExpirationTime{0} is valid");
        check(!throws_invalid_argument([] { pricing::InterestRate{-0.01}; }), "InterestRate{-0.01} is valid");
    }
}

int main()
{
    test_black_scholes_hull_14_6();
    test_black_scholes_hull_20_8();
    test_black_scholes_degenerate();
    test_monte_carlo_matches_black_scholes();
    test_monte_carlo_standard_error_scaling();
    test_monte_carlo_seeds();
    test_monte_carlo_degenerate();
    test_input_checks();

    std::printf("\n%d check(s) failed\n", failures);
    return failures == 0 ? 0 : 1;
}

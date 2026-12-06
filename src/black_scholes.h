#ifndef OPTIONS_PRICING_BLACK_SCHOLES_H
#define OPTIONS_PRICING_BLACK_SCHOLES_H

#include "option_inputs.h"

namespace pricing
{
    double black_scholes_call(OptionInputs const& inputs) noexcept;
}

#endif

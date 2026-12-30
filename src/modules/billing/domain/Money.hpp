/**
 * @file Money.hpp
 * @brief The one integer operation money and credits are converted with.
 */

#pragma once

#include <cstdint>
#include <limits>
#include <optional>

namespace Billing {

/// value * numerator / denominator, truncated toward zero. The product is taken
/// in 128 bits, so it cannot wrap; empty when the result itself does not fit.
/// @p denominator must be positive.
inline std::optional<std::int64_t> mul_div(std::int64_t value, std::int64_t numerator, std::int64_t denominator) {
    __extension__ using Wide = __int128;
    const Wide result = static_cast<Wide>(value) * numerator / denominator;
    if (result > std::numeric_limits<std::int64_t>::max() || result < std::numeric_limits<std::int64_t>::min())
        return std::nullopt;
    return static_cast<std::int64_t>(result);
}

}  // namespace Billing

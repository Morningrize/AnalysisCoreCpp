#ifndef STATUTILS_H
#define STATUTILS_H

/// @file
/// Decimal magnitude, rounding, and comparison utilities.

#include <array>
#include <limits>
#include <optional>

namespace AnalysisCore {

constexpr int MAX_DIGITS = std::numeric_limits<double>::max_digits10;
constexpr int MAX_EXPONENT10 = std::numeric_limits<double>::max_exponent10;
constexpr int MIN_EXPONENT10 = std::numeric_limits<double>::min_exponent10;
const double ULP = std::numeric_limits<double>::denorm_min();

/// hardcoded powers of ten for performance purposes
constexpr std::array<double, 31> POWERS_OF_TEN = {
    1e-15, 1e-14, 1e-13, 1e-12, 1e-11, 1e-10, 1e-9, 1e-8, 1e-7, 1e-6, 1e-5,
    1e-4,  1e-3,  1e-2,  1e-1,  1e0,   1e1,   1e2,  1e3,  1e4,  1e5,  1e6,
    1e7,   1e8,   1e9,   1e10,  1e11,  1e12,  1e13, 1e14, 1e15};

/// Returns the base-10 order of magnitude of a finite value, or std::nullopt
/// for zero.
std::optional<int> order_of_magnitude(double val);

/// Returns 10 raised to exponent, limited to [MIN_EXPONENT10, MAX_EXPONENT10].
double power_of_ten(int exponent);

/// Rounds to decimal places (negative values round to tens, hundreds, etc.).
/// Halfway values round away from zero.

/// zero uses an order of magnitude of zero. Subnormal values have further
/// limits.
/// @throws std::domain_error for non-finite values, requests leading to
/// underflow or exceeding double precision.
/// @throws std::runtime_error for subnormal values when warnings are set to
/// ERROR.
double round_decimals(double val, int decimals);

/// Compares values rounded to decimal places, with tolerance 10^(-decimals-1).
/// Subject to the limits and exceptions of round_decimals() and power_of_ten().
bool equal_up_to(double val1, double val2, int decimals);

} // namespace AnalysisCore
#endif
#ifndef ESTIMATE_H
#define ESTIMATE_H

#include <iostream>

namespace AnalysisCore {
constexpr int DEFAULT_SIGNIFICANT_DIGITS = 2;

/// @brief Stores a central value with symmetric or asymmetric uncertainty.
/// Significant digits control the behavior of the overloader == and >>
/// operators. They do not modify the central value or the uncertainties

class Estimate {
private:
  double value_;
  double lerror_;
  double rerror_;
  int significant_digits_ = DEFAULT_SIGNIFICANT_DIGITS;

  struct RoundSpec {
    int decimals;
    int precision;
  };

  [[nodiscard]] double getRefError() const;
  [[nodiscard]] RoundSpec getRoundSpec() const;

public:
  Estimate(double val, double err);
  Estimate(double val, double lerr, double rerr);

  [[nodiscard]] double getValue() const;
  [[nodiscard]] double getLError() const;
  [[nodiscard]] double getRError() const;
  [[nodiscard]] bool isSymmetric() const;
  [[nodiscard]] int getSignificantDigits() const;

  void setSignificantDigits(int n_dig);
  bool operator==(const Estimate &other) const;

  /// @brief Checks whether the uncertainty intervals of two estimates overlap.
  /// @param other The estimate to compare with.
  /// @param sigmas A finite, non-negative multiplier applied to both estimates'
  /// lower and upper errors.
  [[nodiscard]] bool isConsistentWith(const Estimate &other,
                                      double sigmas = 1.0) const;

  friend std::ostream &operator<<(std::ostream &ost, const Estimate &verr);
};

} // namespace AnalysisCore
#endif
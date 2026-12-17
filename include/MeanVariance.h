#ifndef MEANVARIANCE_H
#define MEANVARIANCE_H

#include <cstddef>

namespace AnalysisCore {

/// @brief mean and variance online updater based on the Welford algorithm

class MeanVariance {
private:
  double mean_;
  double variance_ = 0.0;
  std::size_t n_samples_ = 1;

public:
  explicit MeanVariance(double first_value);

  [[nodiscard]] double getMean() const;
  [[nodiscard]] double getSampleVariance() const;
  [[nodiscard]] double getSigma() const;
  [[nodiscard]] std::size_t getNSamples() const;
  void update(double next_value);
};

} // namespace AnalysisCore
#endif
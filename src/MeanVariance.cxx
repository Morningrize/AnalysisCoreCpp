#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

#include "MeanVariance.h"

namespace AnalysisCore {

MeanVariance::MeanVariance(double first_value) : mean_(first_value) {
  if (!std::isfinite(first_value)) {
    throw std::invalid_argument(
        "MeanVariance::MeanVariance: value must be finite");
  }
}

double MeanVariance::getMean() const { return mean_; };
double MeanVariance::getSampleVariance() const { return variance_; }
double MeanVariance::getSigma() const { return std::sqrt(variance_); }
size_t MeanVariance::getNSamples() const { return n_samples_; }

void MeanVariance::update(double next_value) {
  if (!std::isfinite(next_value)) {
    throw std::invalid_argument(
        "MeanVariance::update: next_value must be finite");
  }
  if (n_samples_ == std::numeric_limits<std::size_t>::max()){
    throw std::overflow_error("MeanVariance::update: n_samples overflow");
  }

  const double old_mean = mean_;
  n_samples_++;
  mean_ += (next_value - mean_) / static_cast<double>(n_samples_);
  variance_ += ((next_value - mean_) * (next_value - old_mean) - variance_) /
               static_cast<double>(n_samples_ - 1);

  if (!std::isfinite(mean_)) {
    throw std::overflow_error("MeanVariance::update: mean is not finite");
  }
  if (!std::isfinite(variance_)) {
    throw std::overflow_error("MeanVariance::update: variance is not finite");
  }
}

} // namespace AnalysisCore
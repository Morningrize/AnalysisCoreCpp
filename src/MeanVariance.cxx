#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>

#include "MeanVariance.h"

namespace AnalysisCore {

double MeanVariance::getMean() const { 
  if (n_samples_==0){ 
    throw std::logic_error("MeanVariance: needs at least one value to produce mean");
  }
  return mean_;
}

double MeanVariance::getSampleVariance() const { 
  if (n_samples_<2){ 
    throw std::logic_error("MeanVariance: needs at least two values to produce variance");
  }
  return variance_; 
}

double MeanVariance::getSigma() const { 
  if (n_samples_<2){ 
    throw std::logic_error("MeanVariance: needs at least two values to produce the standard deviation");
  }
  return std::sqrt(variance_); 
}

size_t MeanVariance::getNSamples() const { return n_samples_; }

void MeanVariance::update(double value) {
  if (!std::isfinite(value)) {
    throw std::invalid_argument(
        "MeanVariance::update: value must be finite");
  }
  if (n_samples_ == std::numeric_limits<std::size_t>::max()){
    throw std::overflow_error("MeanVariance::update: n_samples overflow");
  }
  n_samples_++;

  if (n_samples_ == 1){
    mean_ = value;
    return;
  }

  const double old_mean = mean_;
  
  mean_ += (value - mean_) / static_cast<double>(n_samples_);
  variance_ += ((value - mean_) * (value - old_mean) - variance_) /
               static_cast<double>(n_samples_ - 1);

  if (!std::isfinite(mean_)) {
    throw std::overflow_error("MeanVariance::update: mean is not finite");
  }
  if (!std::isfinite(variance_)) {
    throw std::overflow_error("MeanVariance::update: variance is not finite");
  }
}

} // namespace AnalysisCore
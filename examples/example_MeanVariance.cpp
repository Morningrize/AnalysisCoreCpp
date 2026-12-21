#include <array>
#include <cstdlib>
#include <iostream>

#include "MeanVariance.h"

/// @example example_MeanVariance.cpp
/// Calculate summary statistics from observations in one pass.
/// @see AnalysisCore::MeanVariance

int main() {
  const std::array measurements{1.0, 1.1, 0.9, 1.2, 0.8};

  // Default constructed, empty. Mean, variance and sigma are undefined and
  // would throw if called. Mean is defined starting from nSamples = 1 and
  // variance and sigma from nSamples = 2.
  AnalysisCore::MeanVariance stats;
  for (auto value : measurements) {
    stats.update(value);
  }

  std::cout << "Samples: " << stats.getNSamples() << '\n'
            << "Mean: " << stats.getMean() << '\n'
            << "Sample variance: " << stats.getSampleVariance() << '\n'
            << "Sample standard deviation: " << stats.getSigma() << '\n';

  return EXIT_SUCCESS;
}
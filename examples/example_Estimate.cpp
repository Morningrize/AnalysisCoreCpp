#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>

#include "Estimate.h"
#include "MeanVariance.h"

/// @example example_Estimate.cpp
/// @see AnalysisCore::Estimate
/// This example calculates the result of repeated independent measurements
/// using gaussian errors, and introduces an estimate using pre-defined
/// asymmetric errors.

int main() {
  // construct the estimate with errors
  const std::array<double, 5> measurements{1.0, 1.1, 0.9, 1.2, 0.8};
  AnalysisCore::MeanVariance mean_variance;
  for (const auto &measurement : measurements) {
    mean_variance.update(measurement);
  }

  AnalysisCore::Estimate symmetric_estimate(mean_variance.getMean(),
                                            mean_variance.getSigma());

  // print the result:
  std::cout << "Symmetric mean and symmetric_estimate:\n";
  std::cout << symmetric_estimate << "\n";

  // print the result with more digits:
  symmetric_estimate.setSignificantDigits(4);
  std::cout << symmetric_estimate << "\n";

  // define an estimate with asymmetric errors:
  const AnalysisCore::Estimate measured_efficiency(0.9, 0.05, 0.02);
  const AnalysisCore::Estimate simulated_efficiency(0.95, 0.02, 0.01);
  std::cout << "measured_efficiency: " << measured_efficiency << "\n";
  std::cout << "simulated_efficiency: " << simulated_efficiency << "\n";

  // Check whether the two efficiencies overlap withing their respective errors
  int intervals = 1;
  while (intervals < 5 && !measured_efficiency.isConsistentWith(
                              simulated_efficiency, intervals)) {
    intervals++;
  }
  if (intervals < 5) {
    std::cout << "Consistent within " << intervals << " sigma\n";
  } else {
    std::cout << "Measured and simulated are inconsistent\n";
  }

  return EXIT_SUCCESS;
}
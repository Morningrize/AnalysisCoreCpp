#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numbers>

#include "StreamStateGuard.h"

/// @example example_StreamStateGuard.cpp
/// Change cout formating for a portion of the program and restore it
/// when the guard goes out of scope
/// @see AnalysisCore::StreamStateGuard

int main() {
  std::cout << "Default output for pi: " << std::numbers::pi << "\n";
  {
    const AnalysisCore::StreamStateGuard guard(std::cout);
    std::cout << std::fixed << std::setprecision(10)
              << "Pi with 10 decimals: " << std::numbers::pi << "\n";
  }
  std::cout << "Back to default with the guard out of scope: "
            << std::numbers::pi << "\n";
  return EXIT_SUCCESS;
}
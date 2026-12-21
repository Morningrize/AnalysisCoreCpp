#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "WarningLevel.h"

/// @example example_WarningLevel.cpp
/// Configure how warnings are reported or handled as errors.
/// @see AnalysisCore::WarningLevel

int main() {
  try {
    AnalysisCore::set_warning_level(AnalysisCore::WarningLevel::WARN);
    AnalysisCore::handle_warning("This warning is printed to std::clog");

    AnalysisCore::set_warning_level(AnalysisCore::WarningLevel::SILENT);
    AnalysisCore::handle_warning("This warning is suppressed");
    std::cout << "SILENT: warning suppressed\n";

    AnalysisCore::set_warning_level(AnalysisCore::WarningLevel::ERROR);

    try {
      AnalysisCore::handle_warning("This warning is thrown as an exception");
    } catch (const std::runtime_error &error) {
      std::cerr << "ERROR: caught warning: " << error.what() << '\n';
    }
  } catch (const std::exception &error) {
    std::cerr << "Warning-level example failed: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  AnalysisCore::set_warning_level(AnalysisCore::WarningLevel::WARN);
  return EXIT_SUCCESS;
}
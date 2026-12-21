#ifndef AnalysisCore_WARNINGS_H
#define AnalysisCore_WARNINGS_H

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

namespace AnalysisCore {

/// @brief Controls how warnings are handled.
enum class WarningLevel : std::uint8_t {
  SILENT, ///< Ignore warnings.
  WARN,   ///< Print warnings to std::clog.
  ERROR   ///< Throw std::runtime_error for warnings.
};

/// Returns a mutable reference to the current warning level.
inline WarningLevel &warning_level() {
  static WarningLevel level{WarningLevel::WARN};
  return level;
}

inline WarningLevel get_warning_level() { return warning_level(); }

inline void set_warning_level(WarningLevel level) { warning_level() = level; }

inline void handle_warning(const std::string &msg) {
  switch (get_warning_level()) {
  case WarningLevel::SILENT:
    break;
  case WarningLevel::WARN:
    std::clog << "Warning: " << msg << '\n';
    break;
  case WarningLevel::ERROR:
    throw std::runtime_error(msg);
  }
}

} // namespace AnalysisCore

#endif
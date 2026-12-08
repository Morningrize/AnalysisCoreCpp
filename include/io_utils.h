#ifndef IOUTILS_H
#define IOUTILS_H

/// @file
/// String and filesystem utilities for trimming text, reading lines, and
/// listing directory files.

#include <string>
#include <string_view>
#include <vector>

namespace AnalysisCore {
/// Returns a trimmed view; the original string must outlive the view.
std::string_view trim(const std::string &untrimmed_string);

/// Reads trimmed, nonempty lines; throws if the file cannot be opened.
std::vector<std::string> parse_lines(const std::string &input_file);

/// Lists regular files without recursion.
/// @param extension File name extension. Providing it will filter files
/// matching the extension.
std::vector<std::string> list_directory(const std::string &directory,
                                        const std::string &extension = "");

/// Either completes successfully with no effect or throws
void require_readable_regular_file(const std::string &file);

} // namespace AnalysisCore
// namespace AnalysisCore
#endif
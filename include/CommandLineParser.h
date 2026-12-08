#ifndef COMMANDLINEPARSER_H
#define COMMANDLINEPARSER_H

#include <memory>
#include <string>
#include <vector>

#include "cxxopts.hpp"

namespace AnalysisCore {

/// Controls parser requirements

struct CommandLineParserRequiredFlags {
  bool require_config = false;
  bool require_input = true;
  bool require_output = false;
};

///
/// @brief Parses common command-line options
///
/// This class adds some default command-line options often shared between
/// analysis program and is based on the cxxopts library. See the [cxxopts
/// docs](https://github.com/jarro2783/cxxopts) for details.
///
/// Built-in options:
/// @snippet src/CommandLineParser.cxx built-in-options

class CommandLineParser {
public:
  /// @param description Description displayed in the help text.
  explicit CommandLineParser(std::string description,
                             CommandLineParserRequiredFlags flags = {});
  ~CommandLineParser();

  CommandLineParser(const CommandLineParser &) = delete;
  CommandLineParser &operator=(const CommandLineParser &) = delete;
  CommandLineParser(CommandLineParser &&) = delete;
  CommandLineParser &operator=(CommandLineParser &&) = delete;

  /// Parses the arguments; call once before accessing parsed results.
  void parse(int argc, char **argv);

  /// Returns reference to cxxopts::Options for adding project-specific options
  /// using ->add_options(), before parsing.
  [[nodiscard]] cxxopts::Options &options();

  /// Returns deduplicated input file paths as strings combined from all
  /// provided sources
  [[nodiscard]] std::vector<std::string> get_input_files() const;

  [[nodiscard]] bool help_requested() const;
  [[nodiscard]] std::string help_text() const;

  /// Returns reference to cxxopts::ParseResult for project-specific queries.
  [[nodiscard]] const cxxopts::ParseResult &result() const;

  [[nodiscard]] std::string get_config_file() const;

  [[nodiscard]] std::string get_output_file() const;

private:
  std::string description_;
  std::unique_ptr<cxxopts::Options> options_;
  std::unique_ptr<cxxopts::ParseResult> result_;
  CommandLineParserRequiredFlags flags_;
};

} // namespace AnalysisCore

#endif
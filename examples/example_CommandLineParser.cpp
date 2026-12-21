#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "CommandLineParser.h"

/// @example example_CommandLineParser.cpp
/// @see AnalysisCore::CommandLineParser
/// In this example we write a program that will handle command-line arguments
/// using the CommandLineParser We require that the user provide input file(s),
/// an output file and a config file.

int main(int argc, char **argv) {
  // Here we would like to require the program call to provide an input, output
  // and a config file. By default, input is required and config and output are
  // optional parse() will throw std::invalid_argument if the program is called
  // without the required command-line options (unless called with the --help
  // option).

  const AnalysisCore::CommandLineParserRequiredFlags flags{
      .require_config = true, .require_output = true};

  // The program description and flags are passed as constructor arguments.
  AnalysisCore::CommandLineParser parser(
      "Example program using CommandLineParser", flags);
  try {
    // Parse before querying help or other parsed results.
    parser.parse(argc, argv);
  } catch (const std::exception &error) {
    std::cerr << "Argument error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  // Here we query whether the program was called with --help, and print the
  // help text if true.
  if (parser.help_requested()) {
    std::cout << parser.help_text() << '\n';
    return EXIT_SUCCESS;
  }

  // Get the config file. Will throw if the file wasn't provided, doesn't exist
  // or isn't a regular file.
  try {
    const std::string config_file = parser.get_config_file(); // NOLINT
  } catch (const std::exception &error) {
    std::cerr << "Config file error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  // Get input file(s). Will throw if a file wasn't provided, doesn't exist,
  // isn't a regular file, or isn't readable.
  try {
    const std::vector<std::string> input_files =
        parser.get_input_files(); // NOLINT
  } catch (const std::exception &error) {
    std::cerr << "Input file error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  // Get output file path. Will throw if the output file name wasn't provided.
  try {
    const std::string output_file = parser.get_output_file(); // NOLINT
  } catch (const std::exception &error) {
    std::cerr << "Output file error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
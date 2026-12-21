#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "CommandLineParser.h"
#include "StreamCapture.h"

/// @example example_StreamCapture.cpp
/// Capture output from standard streams and redirect output to an ostream,
/// stream buffer, or file. Pass --output FILE to enable the file example.
/// @see AnalysisCore::StreamCapture
/// @see AnalysisCore::StreamRedirect
/// @see AnalysisCore::CommandLineParser

int main(int argc, char **argv) {
  // We use the CommanLineParser class here to handle the output file that
  // should be provided as a command-line option (./example_StreamCapture -o
  // "filename.txt")
  AnalysisCore::CommandLineParser parser(
      "Capture and redirect standard stream output", {.require_input = false});
  try {
    parser.parse(argc, argv);
  } catch (const std::exception &error) {
    std::cerr << "Argument error: " << error.what() << '\n';
    return EXIT_FAILURE;
  }
  if (parser.help_requested()) {
    std::cout << parser.help_text() << '\n';
    return EXIT_SUCCESS;
  }

  std::string captured_cout;
  {
    const AnalysisCore::StreamCapture capture(std::cout);
    std::cout << "Output from std::cout";
    captured_cout = capture.str();
  }
  std::cout << "Captured: " << captured_cout << '\n';

  std::string captured_clog;
  {
    const AnalysisCore::StreamCapture capture(std::clog);
    std::clog << "Output from std::clog";
    captured_clog = capture.str();
  }
  std::cout << "Captured: " << captured_clog << '\n';

  std::ostringstream destination;
  {
    const AnalysisCore::StreamRedirect redirect(std::cout, destination);
    std::cout << "Redirect std::cout to an output stream";
  }
  std::cout << "Redirected: " << destination.str() << '\n';

  std::stringbuf destination_buffer;
  {
    const AnalysisCore::StreamRedirect redirect(std::clog, &destination_buffer);
    std::clog << "Redirect std::clog to a stream buffer";
  }
  std::cout << "Redirected: " << destination_buffer.str() << '\n';

  const std::string output_file = parser.get_output_file();
  if (!output_file.empty()) {
    std::ofstream file(output_file);
    if (!file) {
      std::cerr << "Could not open output file: " << output_file << '\n';
      return EXIT_FAILURE;
    }
    {
      const AnalysisCore::StreamRedirect redirect(std::cout, file);
      std::cout << "Redirect std::cout to a file\n" << std::flush;
    }
    file.close();
    if (!std::cout || !file) {
      std::cerr << "Could not write output file: " << output_file << '\n';
      return EXIT_FAILURE;
    }
    std::cout << "Redirected output to " << output_file << '\n';
  }

  return EXIT_SUCCESS;
}
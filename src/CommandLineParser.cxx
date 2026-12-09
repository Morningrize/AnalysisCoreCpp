#include "CommandLineParser.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <unordered_set>
#include <stdexcept>

#include "cxxopts.hpp"

#include "io_utils.h"

namespace AnalysisCore{

    CommandLineParser::CommandLineParser(std::string description,
                                         CommandLineParserRequiredFlags flags)
        : description_(std::move(description)),
          flags_(flags),
          options_(std::make_unique<cxxopts::Options>("", description_)) {
            options_->add_options()
            // [built-in-options]
                ("f,files", "Input files, comma separated", cxxopts::value<std::vector<std::string>>())
                ("l,list", "List of file names stored in a text file", cxxopts::value<std::string>())
                ("d,directory", "Directory holding input files", cxxopts::value<std::string>())
                ("e,extension","Filter files in directory by extension, used in conjuction with the --d option",cxxopts::value<std::string>())
                ("c,config","Provide a config file", cxxopts::value<std::string>())
                ("o,output","Provide an output file", cxxopts::value<std::string>())
                ("h,help", "Print usage");
            // [built-in-options]
          }
    
    CommandLineParser::~CommandLineParser() = default;

    cxxopts::Options& CommandLineParser::options() {
        if (result_) {
            throw std::runtime_error(
                "CommandLineParser::options: Cannot modify options after parse()");
        } 
        return *options_;
    }

    void CommandLineParser::parse(int argc, char **argv) {
        if (result_) {
            throw std::runtime_error(
                "CommandLineParser::parse: already called");
        }
        result_ = std::make_unique<cxxopts::ParseResult>(options_->parse(argc, argv));
        if (flags_.require_config && 
            result_->count("help") == 0 &&
            result_->count("config") == 0){
                throw std::invalid_argument(
                    "CommandLineParser::parse: --config is required");
            }
        if (flags_.require_input &&
            result_->count("help") == 0 &&
            result_->count("files") == 0 &&
            result_->count("list") == 0 &&
            result_->count("directory") == 0) {
            throw std::invalid_argument(
                "CommandLineParser::parse: One of --files, --list, or --directory is required");
        }
        if (flags_.require_output &&
            result_->count("help") == 0 &&
            result_->count("output") == 0) {
            throw std::invalid_argument(
                "CommandLineParser::parse: --output is required");
        }
    }

    bool CommandLineParser::help_requested() const {
        if (!result_) {
            throw std::runtime_error(
                "CommandLineParser::help_requested: parse() must be called first");
        }
        return result_->count("help") != 0U;
    }

    std::string CommandLineParser::help_text() const {
        if (!result_) {
            throw std::runtime_error(
                "CommandLineParser::help_text: parse() must be called first");
        }
        return options_->help();
    }

    std::string CommandLineParser::get_config_file() const {
        if (!result_) {
            throw std::runtime_error(
                "CommandLineParser::get_config_file: parse() must be called first");
        }
        std::string config_file;
        if (result_->count("config") != 0U) {
            config_file = (*result_)["config"].as<std::string>();
            require_readable_regular_file(config_file);
        }
        return config_file;
    }

    std::string CommandLineParser::get_output_file() const {
        if (!result_) {
            throw std::runtime_error(
                "CommandLineParser::get_output_file: parse() must be called first");
        }
        std::string output_file;
        if (result_->count("output") != 0U) {
            output_file = (*result_)["output"].as<std::string>();
            if (output_file.empty()) {
                throw std::invalid_argument(
                    "CommandLineParser::get_output_file: No output file provided");
            }
        }
        return output_file;
    }

    std::vector<std::string> CommandLineParser::get_input_files() const {
      if (!result_) {
        throw std::runtime_error(
            "CommandLineParser::get_input_files: parse() must be called first");
      }
      std::vector<std::string> file_names;
      if (result_->count("files") != 0U) {
        const auto& files = (*result_)["files"].as<std::vector<std::string>>();
        file_names.insert(file_names.end(), files.begin(), files.end());
      }
      if (result_->count("list") != 0U) {
        const auto& list_file = (*result_)["list"].as<std::string>();
        const auto& files_from_list = parse_lines(list_file);
        file_names.insert(file_names.end(), files_from_list.begin(),
                        files_from_list.end());
      }
      if (result_->count("directory") != 0U) {
        const auto& dir_name = (*result_)["directory"].as<std::string>();
        std::string extension;
        if (result_->count("extension") != 0U ){
            extension = (*result_)["extension"].as<std::string>();
        }
        const auto& files_from_dir = list_directory(dir_name, extension);
        file_names.insert(file_names.end(), files_from_dir.begin(),
                          files_from_dir.end());
      }
      std::vector<std::string> unique_file_names;
      std::unordered_set<std::string> seen;
      for (const auto& file_name : file_names){
        if (seen.insert(file_name).second){
            require_readable_regular_file(file_name);
            unique_file_names.push_back(file_name);
        }
      }
      if (unique_file_names.empty()) {
        throw std::invalid_argument(
            "CommandLineParser::get_input_files: No input files provided");
      }

      return unique_file_names;
    }

    const cxxopts::ParseResult& CommandLineParser::result() const {
        if (!result_) {
            throw std::runtime_error(
                "CommandLineParser::result: parse() must be called first");
        }
        return *result_;
    }
}
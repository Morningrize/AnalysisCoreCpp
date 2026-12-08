#include <filesystem>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "CommandLineParser.h"
#include "TemporaryDirectory.h"

namespace {

struct FakeArgs {
  std::vector<std::string> args;
  std::vector<char *> argv;
  FakeArgs(std::initializer_list<std::string> string_list) : args(string_list) {
    for (auto &string : args) {
      argv.push_back(string.data());
    }
  }
  [[nodiscard]] int argc() const { return static_cast<int>(argv.size()); }
};

} // namespace

TEST(CommandLineParserTest, OptionsAccessibleBeforeParse) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  EXPECT_NO_THROW(static_cast<void>(parser.options()));
}

TEST(CommandLineParserTest, ThrowsOptionsAfterParse) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.options()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsOnDoubleParse) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(parser.parse(args.argc(), args.argv.data()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsHelpRequestedBeforeParse) {
  const AnalysisCore::CommandLineParser parser{"Fake program description",
                                               {.require_input = false}};
  EXPECT_THROW(static_cast<void>(parser.help_requested()), std::runtime_error);
  EXPECT_THROW(static_cast<void>(parser.help_text()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsGetInputFilesBeforeParse) {
  const AnalysisCore::CommandLineParser parser{"Fake program description",
                                               {.require_input = false}};
  EXPECT_THROW(static_cast<void>(parser.get_input_files()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsResultBeforeParse) {
  const AnalysisCore::CommandLineParser parser{"Fake program description",
                                               {.require_input = false}};
  EXPECT_THROW(static_cast<void>(parser.result()), std::runtime_error);
}

TEST(CommandLineParserTest, ResultAccessibleAfterParse) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_NO_THROW(static_cast<void>(parser.result()));
}

TEST(CommandLineParserTest, CustomOptionsAdded) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name", "--verbose"};
  parser.options().add_options()("verbose,v", "Enable verbose output");
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.result().count("verbose"), 1);
}

TEST(CommandLineParserTest, HelpRequestedReturnsFalseWithoutHelpFlag) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_FALSE(parser.help_requested());
}

TEST(CommandLineParserTest, HelpRequestedReturnsTrueWithHelpFlag) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name", "--help"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_TRUE(parser.help_requested());
}

TEST(CommandLineParserTest, HelpRequestedText) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name", "--help"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_NE(parser.help_text().find("Fake program description"),
            std::string::npos);
}

TEST(CommandLineParserTest, ReturnsFilesFromFilesFlag) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto file1 = tmp_dir.create_file("file1.root");
  const auto file2 = tmp_dir.create_file("file2.root");
  FakeArgs args{"program_name", "--files",
                file1.string() + "," + file2.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 2U);
}

TEST(CommandLineParserTest, DeduplicatesFiles) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto file = tmp_dir.create_file("file1.root");
  FakeArgs args{"program_name", "--files", file.string() + "," + file.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 1U);
}

TEST(CommandLineParserTest, ThrowsIfNoFilesProvided) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.get_input_files()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsForMissingInputFile) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto missing_file = (tmp_dir.path() / "missing.root").string();
  FakeArgs args{"program_name", "--files", missing_file};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.get_input_files()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsWhenInputPathIsDirectory) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  FakeArgs args{"program_name", "--files", tmp_dir.path().string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.get_input_files()), std::runtime_error);
}

TEST(CommandLineParserTest, ReturnsFilesFromListFlag) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto file1 = tmp_dir.create_file("file1.root");
  const auto file2 = tmp_dir.create_file("file2.root");
  const auto tmp_file = tmp_dir.create_file(
      "file_list.txt", file1.string() + "\n" + file2.string() + "\n");
  FakeArgs args{"program_name", "--list", tmp_file.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 2U);
}

TEST(CommandLineParserTest, ExtensionWithoutDirectoryIsIgnored) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto file = tmp_dir.create_file("file1.root");
  FakeArgs args{"program_name", "--files", file.string(), "--extension",
                ".root"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 1U);
}

TEST(CommandLineParserTest, ReturnsFilesFromDirectoryFlag) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  tmp_dir.create_file("file1.root");
  tmp_dir.create_file("file2.root");
  FakeArgs args{"program_name", "--directory", tmp_dir.path().string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 2U);
}

TEST(CommandLineParserTest, ReturnsFilesFromDirectoryMatchingExtension) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  tmp_dir.create_file("file1.root");
  tmp_dir.create_file("file2.txt");
  FakeArgs args{"program_name", "--directory", tmp_dir.path().string(),
                "--extension", ".root"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 1U);
}

TEST(CommandLineParserTest, ReturnsFilesFromVariousSources) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  tmp_dir.create_file("file1.root");
  tmp_dir.create_file("file2.root");
  const auto file3 = tmp_dir.create_file("file3.root");
  const auto file4 = tmp_dir.create_file("file4.root");
  const auto file5 = tmp_dir.create_file("file5.root");
  const auto file_list = tmp_dir.create_file(
      "file_list.txt", file3.string() + "\n" + file4.string() + "\n ");
  FakeArgs args{"program_name",     "--directory", tmp_dir.path().string(),
                "--extension",      ".root",       "--list",
                file_list.string(), "--files",     file5.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 5U);
}

TEST(CommandLineParserTest, DeduplicatesFilesAcrossSources) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto file = tmp_dir.create_file("file1.root");
  const auto file_list =
      tmp_dir.create_file("file_list.txt", file.string() + "\n");
  FakeArgs args{"program_name", "--list", file_list.string(), "--files",
                file.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_input_files().size(), 1U);
}

// Required flag defaults
TEST(CommandLineParserTest, InputRequiredByDefault) {
  AnalysisCore::CommandLineParser parser{"Fake program description"};
  FakeArgs args{"program_name"};
  EXPECT_THROW(parser.parse(args.argc(), args.argv.data()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ConfigOptionalByDefault) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.result().count("config"), 0U);
  EXPECT_TRUE(parser.get_config_file().empty());
}

TEST(CommandLineParserTest, OutputOptionalByDefault) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_TRUE(parser.get_output_file().empty());
}

// Required flag validation
TEST(CommandLineParserTest, ThrowsForRequiredConfigMissing) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  FakeArgs args{"program_name"};
  EXPECT_THROW(parser.parse(args.argc(), args.argv.data()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsWhenRequiredInputIsMissing) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_input = true, .require_output = true}};
  FakeArgs args{"program_name", "--output", "result.root"};
  EXPECT_THROW(parser.parse(args.argc(), args.argv.data()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsWhenRequiredOutputIsMissing) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_input = true, .require_output = true}};
  FakeArgs args{"program_name", "--files", "input.root"};
  EXPECT_THROW(parser.parse(args.argc(), args.argv.data()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, AcceptsAllRequiredOptions) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_input = true, .require_output = true}};
  FakeArgs args{"program_name", "--files", "input.root", "--output",
                "result.root"};
  EXPECT_NO_THROW(parser.parse(args.argc(), args.argv.data()));
}

// Help bypasses required flags
TEST(CommandLineParserTest, HelpRequestedMissingRequiredConfig) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  FakeArgs args{"program_name", "--help"};
  ASSERT_NO_THROW(parser.parse(args.argc(), args.argv.data()));
  EXPECT_TRUE(parser.help_requested());
}

TEST(CommandLineParserTest, HelpBypassesRequiredInputAndOutput) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_input = true, .require_output = true}};
  FakeArgs args{"program_name", "--help"};
  ASSERT_NO_THROW(parser.parse(args.argc(), args.argv.data()));
  EXPECT_TRUE(parser.help_requested());
}

// Config and output accessors
TEST(CommandLineParserTest, ThrowsForEmptyStringConfig) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  FakeArgs args{"program_name", "--config", ""};
  EXPECT_NO_THROW(parser.parse(args.argc(), args.argv.data()));
  EXPECT_THROW(static_cast<void>(parser.get_config_file()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsForEmptyStringOutput) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name", "--output", ""};
  EXPECT_NO_THROW(parser.parse(args.argc(), args.argv.data()));
  EXPECT_THROW(static_cast<void>(parser.get_output_file()),
               std::invalid_argument);
}

TEST(CommandLineParserTest, ThrowsGetConfigFileBeforeParse) {
  const AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  EXPECT_THROW(static_cast<void>(parser.get_config_file()), std::runtime_error);
}

TEST(CommandLineParserTest, GetConfigReturnsConfigFile) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto config_file = tmp_dir.create_file("config.toml");
  FakeArgs args{"program_name", "--config", config_file.string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_config_file(), config_file.string());
}

TEST(CommandLineParserTest, ThrowsForMissingConfigFile) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  const TemporaryDirectory tmp_dir;
  const auto config_file = (tmp_dir.path() / "missing.toml").string();
  FakeArgs args{"program_name", "--config", config_file};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.get_config_file()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsForConfigPathThatIsDirectory) {
  AnalysisCore::CommandLineParser parser{
      "Fake program description",
      {.require_config = true, .require_input = false}};
  const TemporaryDirectory tmp_dir;
  FakeArgs args{"program_name", "--config", tmp_dir.path().string()};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_THROW(static_cast<void>(parser.get_config_file()), std::runtime_error);
}

TEST(CommandLineParserTest, ThrowsGetOutputFileBeforeParse) {
  const AnalysisCore::CommandLineParser parser{"Fake program description",
                                               {.require_input = false}};
  EXPECT_THROW(static_cast<void>(parser.get_output_file()), std::runtime_error);
}

TEST(CommandLineParserTest, GetOutputReturnsOutputFile) {
  AnalysisCore::CommandLineParser parser{"Fake program description",
                                         {.require_input = false}};
  FakeArgs args{"program_name", "--output", "result.root"};
  parser.parse(args.argc(), args.argv.data());
  EXPECT_EQ(parser.get_output_file(), "result.root");
}

#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "TemporaryDirectory.h"
#include "io_utils.h"

class IOUtilsTest : public ::testing::Test {
protected:
  TemporaryDirectory tmp_dir;
};

// ----------------------
// trim
// ----------------------

TEST(TrimStringTest, TrimsLeadingTrailingWhitespace) {
  const std::string test_string = "\t I need a trim ";
  EXPECT_EQ(AnalysisCore::trim(test_string), "I need a trim");
}

TEST(TrimStringTest, WhitespaceOnlyTrimsToEmpty) {
  const std::string test_string = "\t \n \t";
  EXPECT_TRUE(AnalysisCore::trim(test_string).empty());
}

TEST(TrimStringTest, TrimEmptyString) {
  const std::string test_string;
  EXPECT_TRUE(AnalysisCore::trim(test_string).empty());
}

// ----------------------
// parse_lines
// ----------------------

TEST_F(IOUtilsTest, ParseLinesThrowsForMissingFile) {
  EXPECT_THROW(
      AnalysisCore::parse_lines((tmp_dir.path() / "missing.txt").string()),
      std::runtime_error);
}

TEST_F(IOUtilsTest, ParseLinesReturnsEmptyForEmptyFile) {
  const auto tmp_file = tmp_dir.create_file("test_parse_lines.txt");
  EXPECT_TRUE(AnalysisCore::parse_lines(tmp_file.string()).empty());
}

TEST_F(IOUtilsTest, ParseLinesReturnsLinesFromFile) {
  const auto tmp_file =
      tmp_dir.create_file("test_parse_lines.txt", "line1\nline2\nline3\n");
  const auto lines = AnalysisCore::parse_lines(tmp_file.string());
  EXPECT_EQ(lines.size(), 3U);
  EXPECT_EQ(lines[0], "line1");
  EXPECT_EQ(lines[2], "line3");
}

TEST_F(IOUtilsTest, ParseLinesSkipsEmptyLines) {
  const auto tmp_file =
      tmp_dir.create_file("test_parse_lines.txt", "line1\n\nline2\n");
  const auto lines = AnalysisCore::parse_lines(tmp_file.string());
  EXPECT_EQ(lines.size(), 2U);
  EXPECT_EQ(lines[1], "line2");
}

TEST_F(IOUtilsTest, ParseLinesTrimsLeadingTrailingWhitespace) {
  const auto tmp_file =
      tmp_dir.create_file("test_parse_lines.txt", "\tline1\n\nline2 \n \n");
  const auto lines = AnalysisCore::parse_lines(tmp_file.string());
  EXPECT_EQ(lines.size(), 2U);
  EXPECT_EQ(lines[0], "line1");
  EXPECT_EQ(lines[1], "line2");
}

// ----------------------
// list_directory
// ----------------------

TEST_F(IOUtilsTest, ListDirectoryThrowsForMissingDirectory) {
  EXPECT_THROW(
      AnalysisCore::list_directory((tmp_dir.path() / "missing").string()),
      std::runtime_error);
}

TEST_F(IOUtilsTest, ListDirectoryReturnsEmptyForEmptyDirectory) {
  EXPECT_TRUE(AnalysisCore::list_directory(tmp_dir.path().string()).empty());
}

TEST_F(IOUtilsTest, ListDirectoryReturnsEmptyWhenNoMatchingExtension) {
  tmp_dir.create_file("file1.txt");
  EXPECT_TRUE(
      AnalysisCore::list_directory(tmp_dir.path().string(), ".root").empty());
}

TEST_F(IOUtilsTest, ListDirectoryListsAllFilesWhenExtensionUnspecified) {
  tmp_dir.create_file("file1.txt");
  tmp_dir.create_file("file2.root");

  const auto files = AnalysisCore::list_directory(tmp_dir.path().string());
  EXPECT_EQ(files.size(), 2U);
}

TEST_F(IOUtilsTest, ListDirectoryFiltersFilesByExtension) {
  tmp_dir.create_file("file1.txt");
  const auto root_file = tmp_dir.create_file("file2.root");

  const auto files =
      AnalysisCore::list_directory(tmp_dir.path().string(), ".root");
  EXPECT_EQ(files, std::vector<std::string>{root_file.string()});
}

// ----------------------
// require_readable_regular_file
// ----------------------

TEST_F(IOUtilsTest, RequireReadableRegularFileAcceptsReadableFile) {
  const auto file = tmp_dir.create_file("readable.txt", "contents");
  EXPECT_NO_THROW(AnalysisCore::require_readable_regular_file(file.string()));
}

TEST_F(IOUtilsTest, RequireReadableRegularFileThrowsForMissingFile) {
  const auto file = (tmp_dir.path() / "missing.txt").string();
  EXPECT_THROW(AnalysisCore::require_readable_regular_file(file),
               std::runtime_error);
}

TEST_F(IOUtilsTest, RequireReadableRegularFileThrowsForDirectory) {
  EXPECT_THROW(
      AnalysisCore::require_readable_regular_file(tmp_dir.path().string()),
      std::runtime_error);
}

TEST_F(IOUtilsTest, RequireReadableRegularFileThrowsForEmptyPath) {
  EXPECT_THROW(AnalysisCore::require_readable_regular_file(""),
               std::invalid_argument);
}
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "Estimate.h"
#include "StreamCapture.h"
#include "WarningLevel.h"

TEST(EstimateTest, SymmetricConstructorStoresValues) {
  const AnalysisCore::Estimate estimate(12.3, 0.4);

  EXPECT_DOUBLE_EQ(estimate.getValue(), 12.3);
  EXPECT_DOUBLE_EQ(estimate.getLError(), 0.4);
  EXPECT_DOUBLE_EQ(estimate.getRError(), 0.4);
  EXPECT_TRUE(estimate.isSymmetric());
  EXPECT_EQ(estimate.getSignificantDigits(),
            AnalysisCore::DEFAULT_SIGNIFICANT_DIGITS);
}

TEST(EstimateTest, AsymmetricConstructorStoresValues) {
  const AnalysisCore::Estimate estimate(12.3, 0.1, 0.2);

  EXPECT_DOUBLE_EQ(estimate.getValue(), 12.3);
  EXPECT_DOUBLE_EQ(estimate.getLError(), 0.1);
  EXPECT_DOUBLE_EQ(estimate.getRError(), 0.2);
  EXPECT_FALSE(estimate.isSymmetric());
}

TEST(EstimateTest, ConstructorRejectsNonFiniteInputs) {
  EXPECT_THROW(AnalysisCore::Estimate(std::numeric_limits<double>::quiet_NaN(),
                                      0.1, 0.2),
               std::invalid_argument);
  EXPECT_THROW(
      AnalysisCore::Estimate(std::numeric_limits<double>::infinity(), 0.1, 0.2),
      std::invalid_argument);
  EXPECT_THROW(AnalysisCore::Estimate(
                   1.0, std::numeric_limits<double>::quiet_NaN(), 0.2),
               std::invalid_argument);
  EXPECT_THROW(
      AnalysisCore::Estimate(1.0, 0.1, std::numeric_limits<double>::infinity()),
      std::invalid_argument);
}

TEST(EstimateTest, ConstructorRejectsNegativeErrors) {
  EXPECT_THROW(AnalysisCore::Estimate(1.0, -0.1, 0.2), std::invalid_argument);
  EXPECT_THROW(AnalysisCore::Estimate(1.0, 0.1, -0.2), std::invalid_argument);
}

TEST(EstimateTest, SetSignificantDigitsValidatesRange) {
  AnalysisCore::Estimate estimate(1.23, 0.11);

  EXPECT_THROW(estimate.setSignificantDigits(0), std::invalid_argument);
  EXPECT_THROW(estimate.setSignificantDigits(1000), std::invalid_argument);

  EXPECT_NO_THROW(estimate.setSignificantDigits(4));
  EXPECT_EQ(estimate.getSignificantDigits(), 4);
}

TEST(EstimateTest, EqualityUsesRoundedComparison) {
  const AnalysisCore::Estimate lhs(1.2345, 0.1234);
  const AnalysisCore::Estimate rhs_close(1.2346, 0.1235);
  const AnalysisCore::Estimate rhs_far(1.2399, 0.1299);

  EXPECT_TRUE(lhs == rhs_close);
  EXPECT_FALSE(lhs == rhs_far);
}

TEST(EstimateTest, IsConsistentWithChecksIntervals) {
  const AnalysisCore::Estimate center(10.0, 0.5);
  const AnalysisCore::Estimate overlapping(10.7, 0.3);
  const AnalysisCore::Estimate disjoint(12.0, 0.2);

  EXPECT_TRUE(center.isConsistentWith(overlapping));
  EXPECT_FALSE(center.isConsistentWith(disjoint));
  EXPECT_TRUE(center.isConsistentWith(disjoint, 10.0));
}

TEST(EstimateTest, IsConsistentWithRejectsInvalidSigmas) {
  const AnalysisCore::Estimate estimate(1.0, 0.1);
  const AnalysisCore::Estimate other(1.0, 0.1);

  EXPECT_THROW(static_cast<void>(estimate.isConsistentWith(other, -1.0)),
               std::invalid_argument);
  EXPECT_THROW(static_cast<void>(estimate.isConsistentWith(
                   other, std::numeric_limits<double>::quiet_NaN())),
               std::invalid_argument);
}

TEST(EstimateTest, ConstructorWarnsOnSubnormalInput) {
  auto old_warning_level = AnalysisCore::get_warning_level();
  AnalysisCore::set_warning_level(AnalysisCore::WarningLevel::WARN);
  const double subnormal = std::numeric_limits<double>::denorm_min();
  const AnalysisCore::StreamCapture test_stream(std::clog);
  EXPECT_NO_THROW(AnalysisCore::Estimate(subnormal, 0.1));
  EXPECT_NE(
      test_stream.str().find("Estimate: constructed using subnormal input"),
      std::string::npos);
  AnalysisCore::set_warning_level(old_warning_level);
}

TEST(EstimateTest, StreamOutputUsesExpectedFormat) {
  AnalysisCore::Estimate symmetric(12.345, 0.67);
  AnalysisCore::Estimate asymmetric(12.345, 0.67, 0.89);
  symmetric.setSignificantDigits(3);
  asymmetric.setSignificantDigits(3);

  std::ostringstream sym_stream;
  std::ostringstream asym_stream;
  sym_stream << symmetric;
  asym_stream << asymmetric;

  EXPECT_NE(sym_stream.str().find("\xC2\xB1"), std::string::npos);
  EXPECT_NE(asym_stream.str().find(" - "), std::string::npos);
  EXPECT_NE(asym_stream.str().find(" + "), std::string::npos);
}

TEST(EstimateTest, StreamOutputDoesNotLeakCallerFormatting) {
  const AnalysisCore::Estimate estimate(12.345, 0.67);
  std::ostringstream stream;
  stream << std::scientific << std::setprecision(7);

  const auto original_flags = stream.flags();
  const auto original_precision = stream.precision();

  stream << estimate;

  EXPECT_EQ(stream.flags(), original_flags);
  EXPECT_EQ(stream.precision(), original_precision);
}
#include <cmath>
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

#include "MeanVariance.h"

TEST(MeanVarianceTest, EmptyAtConstruction) {
  const AnalysisCore::MeanVariance data;
  EXPECT_THROW(static_cast<void>(data.getMean()), std::logic_error);
  EXPECT_THROW(static_cast<void>(data.getSampleVariance()), std::logic_error);
  EXPECT_THROW(static_cast<void>(data.getSigma()), std::logic_error);
  EXPECT_EQ(data.getNSamples(), 0);
}

TEST(MeanVarianceTest, UpdateThrowsOnNonFiniteNextValue) {
  AnalysisCore::MeanVariance data;
  EXPECT_THROW(data.update(std::numeric_limits<double>::quiet_NaN()),
               std::invalid_argument);
  EXPECT_THROW(data.update(std::numeric_limits<double>::infinity()),
               std::invalid_argument);
  EXPECT_THROW(data.update(-std::numeric_limits<double>::infinity()),
               std::invalid_argument);
  EXPECT_THROW(static_cast<void>(data.getMean()), std::logic_error);
  EXPECT_EQ(data.getNSamples(), 0);
}

TEST(MeanVarianceTest, FirstUpdateInitializesMean) {
  AnalysisCore::MeanVariance data;
  data.update(1.0);

  EXPECT_DOUBLE_EQ(data.getMean(), 1.0);
  EXPECT_THROW(static_cast<void>(data.getSampleVariance()), std::logic_error);
  EXPECT_THROW(static_cast<void>(data.getSigma()), std::logic_error);
  EXPECT_EQ(data.getNSamples(), 1);
}

TEST(MeanVarianceTest, UpdateSucceeds) {
  AnalysisCore::MeanVariance data;
  data.update(1.0);
  data.update(2.0);
  EXPECT_DOUBLE_EQ(data.getMean(), 1.5);
  EXPECT_DOUBLE_EQ(data.getSampleVariance(), 0.5);
  EXPECT_DOUBLE_EQ(data.getSigma(), std::sqrt(0.5));
  EXPECT_EQ(data.getNSamples(), 2);

  data.update(1.5);
  EXPECT_DOUBLE_EQ(data.getMean(), 1.5);
  EXPECT_DOUBLE_EQ(data.getSampleVariance(), 0.25);
  EXPECT_DOUBLE_EQ(data.getSigma(), 0.5);
  EXPECT_EQ(data.getNSamples(), 3);
}

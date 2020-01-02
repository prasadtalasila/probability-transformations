#include <gtest/gtest.h>

#include "pt/experiments/experiment.cpp"
#include "pt/generators/std/binomial.cpp"

TEST(Experiment, CreateExperimentTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::Experiment experiment(binomial);
  ASSERT_NE(&experiment, nullptr);
}

TEST(Experiment, RunOneExperimentTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::Experiment experiment(binomial);
  ASSERT_NO_THROW(experiment.runOnce());
}

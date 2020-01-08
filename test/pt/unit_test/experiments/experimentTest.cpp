#include <cmath>
#include <gtest/gtest.h>

#include "pt/dedup/dedup.hpp"
#include "pt/dedup/table.cpp"
#include "pt/experiments/experiment.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"

TEST(Experiment, CreateExperimentTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::Experiment experiment(binomial);
  ASSERT_NE(&experiment, nullptr);
}

TEST(Experiment, BinomialExperimentWithOneBlockTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::Experiment experiment(binomial);
  unsigned int Nblocks = 1;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_NE(&deduptable, nullptr);
  ASSERT_EQ(deduptable.entries(), (unsigned int)1);
}

TEST(Experiment, BinomialExperimentWithMultipleBlockTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::Experiment experiment(binomial);
  unsigned int Nblocks = 10;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_GE(deduptable.entries(), (unsigned int)9);
}

TEST(Experiment, GeometricExperimentWithOneBlockTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::experiments::Experiment experiment(geom);
  unsigned int Nblocks = 1;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_NE(&deduptable, nullptr);
  ASSERT_EQ(deduptable.entries(), (unsigned int)1);
}

TEST(Experiment, IncrementalBinomialExperimentTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::dedup::Table deduptable;
  pt::experiments::Experiment experiment {binomial, deduptable};
  unsigned int Nblocks = 10;
  auto deduptable_run = experiment.run(Nblocks);
  auto deduptable_exp = experiment.table();
  ASSERT_TRUE(deduptable_run == deduptable_exp);
}

TEST(Experiment, IncrementalGeometricExperimentTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table deduptable;
  auto experiment_ptr = new pt::experiments::Experiment {geom, deduptable};
  unsigned int Nblocks = 10;
  auto deduptable2 = experiment_ptr->run(Nblocks);
  delete experiment_ptr;

  experiment_ptr = new pt::experiments::Experiment {geom, deduptable2};
  Nblocks = std::pow(Nblocks, 5);
  auto deduptable_exp = experiment_ptr->run(Nblocks);
  delete experiment_ptr;

  ASSERT_FALSE(deduptable2 == deduptable_exp);
}

TEST(Experiment, RunVectorTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table deduptable;
  std::vector<unsigned long long int> vec_Nblocks {1000, 1000};
  std::vector<pt::dedup::Table> v, v_exp;

  auto experiment_ptr = new pt::experiments::Experiment {geom, deduptable};
  v_exp.push_back(experiment_ptr->run(vec_Nblocks[1]));
  v_exp.push_back(experiment_ptr->run(vec_Nblocks[2]));
  delete experiment_ptr;

  experiment_ptr = new pt::experiments::Experiment {geom, deduptable};
  v = experiment_ptr->run(vec_Nblocks);
  delete experiment_ptr;

  ASSERT_TRUE(v.size() == v_exp.size());
}

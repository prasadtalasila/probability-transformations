#include <cmath>
#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"
#include "pt/experiments/single_experiment.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"

TEST(single_experiment, create) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::single_experiment experiment(binomial);
  ASSERT_NE(&experiment, nullptr);
}

TEST(single_experiment, binomial_with_one_block) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::single_experiment experiment(binomial);
  unsigned int Nblocks = 1;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_NE(&deduptable, nullptr);
  ASSERT_EQ(deduptable.entries(), (unsigned int)1);
}

TEST(single_experiment, binomial_with_multiple_blocks) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::experiments::single_experiment experiment(binomial);
  unsigned int Nblocks = 10;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_GE(deduptable.entries(), (unsigned int)9);
}

TEST(single_experiment, geometric_with_one_block) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::experiments::single_experiment experiment(geom);
  unsigned int Nblocks = 1;
  auto deduptable = experiment.run(Nblocks);
  ASSERT_NE(&deduptable, nullptr);
  ASSERT_EQ(deduptable.entries(), (unsigned int)1);
}

TEST(single_experiment, binomial_incremental) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::dedup::Table deduptable;
  pt::experiments::single_experiment experiment {binomial, deduptable};
  unsigned int Nblocks = 10;
  auto deduptable_run = experiment.run(Nblocks);
  auto deduptable_exp = experiment.run();
  ASSERT_TRUE(deduptable_run == deduptable_exp);
}

TEST(single_experiment, geometric_incremental) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table deduptable;
  auto experiment_ptr = new pt::experiments::single_experiment {geom, deduptable};
  unsigned int Nblocks = 10;
  auto deduptable2 = experiment_ptr->run(Nblocks);
  delete experiment_ptr;

  experiment_ptr = new pt::experiments::single_experiment {geom, deduptable2};
  Nblocks = std::pow(Nblocks, 5);
  auto deduptable_exp = experiment_ptr->run(Nblocks);
  delete experiment_ptr;

  ASSERT_FALSE(deduptable2 == deduptable_exp);
}

TEST(single_experiment, run_vector) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table deduptable;
  std::vector<unsigned long long int> vec_Nblocks {1000, 1000};
  std::vector<pt::dedup::Table> v, v_exp;

  auto experiment_ptr = new pt::experiments::single_experiment {geom, deduptable};
  v_exp.push_back(experiment_ptr->run(vec_Nblocks[1]));
  v_exp.push_back(experiment_ptr->run(vec_Nblocks[2]));
  delete experiment_ptr;

  experiment_ptr = new pt::experiments::single_experiment {geom, deduptable};
  v = experiment_ptr->run(vec_Nblocks);
  delete experiment_ptr;

  ASSERT_TRUE(v.size() == v_exp.size());
}

TEST(single_experiment, set_and_check_deduptable) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  pt::dedup::Table table_exp;
  table_exp.insert(19);
  pt::experiments::single_experiment experiment { geom };

  experiment.set_table(table_exp);
  auto table = experiment.run();
  ASSERT_TRUE(table == table_exp);
}

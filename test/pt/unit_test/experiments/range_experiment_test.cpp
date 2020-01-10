#include <cmath>
#include <functional>
#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"

TEST(range_experiment, create_without_table) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_NE(&range_experiment, nullptr);
}

TEST(range_experiment, create_fail_without_any_generator) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;

  ASSERT_DEATH((pt::experiments::range_experiment {gen}),
    "Not even one generator provided for RangeExperiment");
}

TEST(range_experiment, create_with_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table table1, table2;
  table1.insert(10);
  table2.insert(20);
  std::vector<pt::dedup::Table> deduptables = { table1, table2 };

  pt::experiments::range_experiment range_experiment {gen, deduptables};

  ASSERT_NE(&range_experiment, nullptr);
}

TEST(range_experiment, create_fail_with_unequal_vectors) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table table;
  table.insert(10);
  std::vector<pt::dedup::Table> deduptables = { table };

  ASSERT_DEATH((pt::experiments::range_experiment {gen, deduptables}),
    "Unequal number of generators and deduptables \
     provided for RangeExperiment");
}

TEST(range_experiment, create_with_common_table) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table common_table;
  common_table.insert(10);
  common_table.insert(20);

  pt::experiments::range_experiment range_experiment {gen, common_table};

  ASSERT_NE(&range_experiment, nullptr);
}

TEST(range_experiment, fetch_tables) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::dedup::Table table1, table2;
  table1.insert(10);
  table2.insert(20);
  std::vector<pt::dedup::Table> deduptables = { table1, table2 };

  pt::experiments::range_experiment range_experiment {gen, deduptables};
  auto deduptables_exp = range_experiment.run();

  ASSERT_TRUE(compare_tables(deduptables, deduptables_exp));
}

#include <cmath>
#include <functional>
#include <gtest/gtest.h>

#include "pt/dedup/table.cpp"
#include "pt/experiments/range_experiment.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"

TEST(range_experiment, create) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::generators::std::GeometricDist geom {0, 0.5};
  gen.push_back(binomial);
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_NE(&range_experiment, nullptr);
}

TEST(range_experiment, createwithtables) {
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

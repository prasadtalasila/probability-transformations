#include <cmath>
#include <tuple>
#include <vector>

#include <gtest/gtest.h>

#include "pt/experiments/generation_size.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"
#include "pt/generators/std/increment.cpp"

TEST(generation_size_table, invalid_input) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  range_experiment.run(10);

  ASSERT_DEATH(generation_size(range_experiment, 1, 100), "Invalid arguments");
}

TEST(generation_size_table, insufficient_Nblocks_limit) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
    ASSERT_DEATH(generation_size(range_experiment, 15, 10),
      "Not possible to attain the necessary table size limit within \
the given Nblocks_limit");
}

TEST(generation_size_table, small_table_with_incremental) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  ASSERT_EQ(generation_size(range_experiment, 10, 100), (unsigned int) 10);
}

TEST(generation_size_table, small_table_with_binomial) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  ASSERT_GE(generation_size(range_experiment, 10, 100), (unsigned int) 10);
}

TEST(generation_size_table, large_table_with_incremental) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  ASSERT_GE(generation_size(range_experiment, 1000, std::pow(10,4)),
    (unsigned int) 1000);
}

TEST(generation_size_table, large_table_with_binomial) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 1000, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  ASSERT_GE(generation_size(range_experiment, 100, std::pow(10,6)),
    (unsigned int) 2000);
}

TEST(generation_size_cg_classic, binomial) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 1000, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_GE(generation_size_cg_classic(range_experiment),
    (unsigned long long int)10000);
}

TEST(generation_size_cg_classic, geometric) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::GeometricDist geom {0, (float) std::pow(10,-3)};
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_GE(generation_size_cg_classic(range_experiment),
    (unsigned long long int) 9*std::pow(10,5));
}

TEST(generation_size_cg_classic, increment) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};

  ASSERT_GE(generation_size_cg_classic(range_experiment, 0.5),
    (unsigned long long int) 1);
}

#include <gtest/gtest.h>

#include "pt/experiments/calculators/calculator_cd.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"
#include "pt/generators/std/increment.cpp"

TEST(calculator_cd, create) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);
  pt::experiments::range_experiment range_experiment {gen};

  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};
  ASSERT_NE(&calc_cd, nullptr);
}

TEST(calculator_table_size, insufficient_Nblocks_limit) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};

  ASSERT_DEATH(calc_cd.table_size(15, 10),
      "Not possible to attain the necessary table size limit within \
the given Nblocks_limit");
}


TEST(calculator_table_size, small_table_with_incremental) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};

  ASSERT_EQ(calc_cd.table_size(10, 100), (unsigned int) 10);
}

TEST(calculator_table_size, small_table_with_binomial) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};

  ASSERT_GE(calc_cd.table_size(10, 100), (unsigned int) 10);
}

TEST(calculator_table_size, large_table_with_incremental) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};

  ASSERT_GE(calc_cd.table_size(1000, std::pow(10,4)),
    (unsigned int) 1000);
}

TEST(calculator_table_size, large_table_with_binomial) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 1000, 0.5};
  gen.push_back(binomial);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};

  ASSERT_GE(calc_cd.table_size(100, std::pow(10,6)),
    (unsigned int) 2000);
}

TEST(calculator_cd, compression_gain_binomial) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);
  pt::experiments::range_experiment range_experiment {gen};

  pt::experiments::calculators::calculator_cd calc_cd
    {range_experiment};
  ASSERT_GE(calc_cd.blocks(), (unsigned long long int)4400);
}

TEST(calculator_cd, compression_gain_geometric) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::GeometricDist geom {0, (float) std::pow(10,-1)};
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

  ASSERT_GE(calc_cd.blocks(), (unsigned long long int) 8000);
}

TEST(calculator_cd, compression_gain_increment) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

  ASSERT_GE(calc_cd.blocks(1), (unsigned long long int) 0);
}

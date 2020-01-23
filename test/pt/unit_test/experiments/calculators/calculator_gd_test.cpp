#include <gtest/gtest.h>

#include "pt/experiments/calculators/calculator_gd.cpp"

//TODO: change the generators to those of generalized deduplication

#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/geom.cpp"
#include "pt/generators/std/increment.cpp"

TEST(calculator_gd, create) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);
  pt::experiments::range_experiment range_experiment {gen};

  pt::experiments::calculators::calculator_gd calc_gd
    {range_experiment};
  ASSERT_NE(&calc_gd, nullptr);
}

TEST(calculator_gd, compression_gain_binomial) {
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen;
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  gen.push_back(binomial);
  pt::experiments::range_experiment range_experiment {gen};

  pt::experiments::calculators::calculator_gd calc_gd
    {range_experiment};
  ASSERT_GE(calc_gd.blocks(), (unsigned long long int)4400);
}

TEST(calculator_gd, compression_gain_geometric) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::GeometricDist geom {0, (float) std::pow(10,-1)};
  gen.push_back(geom);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

  ASSERT_GE(calc_gd.blocks(), (unsigned long long int) 8000);
}

TEST(calculator_gd, compression_gain_increment) {
  std::vector<std::reference_wrapper<
  pt::generators::std::Distribution>> gen;
  pt::generators::std::increment_distribution increment_dist {1,5};
  gen.push_back(increment_dist);

  pt::experiments::range_experiment range_experiment {gen};
  pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

  ASSERT_GE(calc_gd.blocks(1), (unsigned long long int) 0);
}

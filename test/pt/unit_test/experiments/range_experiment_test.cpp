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

  std::vector<unsigned long long int> Nblocks;
  Nblocks.push_back(1000);
  Nblocks.push_back(5000);

  pt::experiments::range_experiment range_experiment {gen, Nblocks};

  ASSERT_NE(&range_experiment, nullptr);
}

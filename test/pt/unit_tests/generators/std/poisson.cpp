#include <gtest/gtest.h>

#include "pt/generators/std/poisson.cpp"

TEST(poisson_distribution, create) {
  pt::generators::std::PoissonDist poisson {0, 1};
  ASSERT_NE(&poisson, nullptr);
}

TEST(poisson_distribution, single_run) {
  pt::generators::std::PoissonDist poisson {0, 5};
  auto result = poisson();
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(poisson_distribution, reset) {
  pt::generators::std::PoissonDist poisson {0, 5};

  auto initial = poisson(10);
  poisson.reset();
  auto second = poisson(10);

  ASSERT_EQ(initial, (unsigned int) 6);
  ASSERT_EQ(second, (unsigned int) 6);
}

TEST(poisson_distribution, small_run) {
  pt::generators::std::PoissonDist poisson {0, 10};
  auto result = poisson(100);
  ASSERT_EQ(result, (unsigned int) 4);
}

TEST(poisson_distribution, large_run_test) {
  pt::generators::std::PoissonDist poisson {0, 15};
  auto result = poisson(1000);
  ASSERT_EQ(result, (unsigned int) 16);
}

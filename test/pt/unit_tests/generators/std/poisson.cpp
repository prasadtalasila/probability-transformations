#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(poisson_dist, create) {
  pt::generators::std::poisson_dist poisson {0, 1};
  ASSERT_NE(&poisson, nullptr);
}

TEST(poisson_dist, equality) {
  pt::generators::std::poisson_dist poisson {0, 1};
  pt::generators::std::poisson_dist poisson2 {1, 1};
  pt::generators::std::poisson_dist poisson3 {0, 2};
  pt::generators::std::poisson_dist poisson4 {0, 1};

  ASSERT_FALSE(poisson == poisson2);
  ASSERT_FALSE(poisson == poisson3);
  ASSERT_TRUE(poisson == poisson4);
}

TEST(poisson_dist, single_run) {
  pt::generators::std::poisson_dist poisson {0, 5};
  auto result = poisson();
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(poisson_dist, reset) {
  pt::generators::std::poisson_dist poisson {0, 5};

  auto initial = poisson(10);
  poisson.reset();
  auto second = poisson(10);

  ASSERT_EQ(initial, (unsigned int) 6);
  ASSERT_EQ(second, (unsigned int) 6);
}

TEST(poisson_dist, small_run) {
  pt::generators::std::poisson_dist poisson {0, 10};
  auto result = poisson(100);
  ASSERT_EQ(result, (unsigned int) 4);
}

TEST(poisson_dist, large_run_test) {
  pt::generators::std::poisson_dist poisson {0, 15};
  auto result = poisson(1000);
  ASSERT_EQ(result, (unsigned int) 16);
}

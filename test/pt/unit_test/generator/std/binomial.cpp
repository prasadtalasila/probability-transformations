#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(binomial_dist, create) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};
  ASSERT_NE(&binomial, nullptr);
}

TEST(binomial_dist, single_run) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};
  auto result = binomial();
  ASSERT_EQ(result, (unsigned int) 49);
}

TEST(binomial_dist, reset) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};

  auto initial = binomial(10);
  binomial.reset();
  auto second = binomial(10);

  ASSERT_EQ(initial, (unsigned int) 53);
  ASSERT_EQ(second, (unsigned int) 53);
}

TEST(binomial_dist, equality) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};
  pt::generators::std::binomial_dist binomial_exp {0, 100, 0.5};
  pt::generators::std::binomial_dist binomial_exp2 {0, 100, 0.1};
  pt::generators::std::binomial_dist binomial_exp3 {0, 10, 0.5};
  ASSERT_TRUE(binomial == binomial_exp);
  ASSERT_FALSE(binomial == binomial_exp2);
  ASSERT_FALSE(binomial == binomial_exp3);

  auto initial = binomial(10);
  auto initial_exp = binomial_exp(10);
  ASSERT_EQ(initial, initial_exp);
  ASSERT_TRUE(binomial == binomial_exp);

  binomial(20);
  ASSERT_TRUE(binomial == binomial_exp);
}

TEST(binomial_dist, small_run) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 48);
}

TEST(binomial_dist, large_run) {
  pt::generators::std::binomial_dist binomial {0, 100, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 44);
}

TEST(binomial_dist, large_range) {
  pt::generators::std::binomial_dist binomial {0, 10000, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 5014);
}

TEST(binomial_dist, large_range_large_run) {
  pt::generators::std::binomial_dist binomial {0, 10000, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 5066);
}

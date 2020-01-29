#include <gtest/gtest.h>

#include "pt/generators/std/binomial.cpp"

TEST(binomial_distribution, create) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  ASSERT_NE(&binomial, nullptr);
}

TEST(binomial_distribution, single_run) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial();
  ASSERT_EQ(result, (unsigned int) 49);
}

TEST(binomial_distribution, reset) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};

  auto initial = binomial(10);
  binomial.reset();
  auto second = binomial(10);

  ASSERT_EQ(initial, (unsigned int) 53);
  ASSERT_EQ(second, (unsigned int) 53);
}

TEST(binomial_distribution, small_run) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 48);
}

TEST(binomial_distribution, large_run) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 44);
}

TEST(binomial_distribution, large_range) {
  pt::generators::std::BinomialDist binomial {0, 10000, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 5014);
}

TEST(binomial_distribution, large_range_large_run) {
  pt::generators::std::BinomialDist binomial {0, 10000, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 5066);
}

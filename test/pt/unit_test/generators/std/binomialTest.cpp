#include <limits>
#include <gtest/gtest.h>

#include "pt/generators/std/binomial.cpp"

TEST(BinomialDist, CreateTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  ASSERT_NE(&binomial, nullptr);
}

TEST(BinomialDist, SingleRunTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial();
  ASSERT_EQ(result, (unsigned int) 49);
}

TEST(BinomialDist, ResetTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};

  auto initial = binomial(10);
  binomial.reset();
  auto second = binomial(10);

  ASSERT_EQ(initial, (unsigned int) 53);
  ASSERT_EQ(second, (unsigned int) 53);
}

TEST(BinomialDist, SmallRunTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 48);
}

TEST(BinomialDist, LargeRunTest) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 44);
}

TEST(BinomialDist, LargeRangeTest) {
  pt::generators::std::BinomialDist binomial {0, 10000, 0.5};
  auto result = binomial(100);
  ASSERT_EQ(result, (unsigned int) 5014);
}

TEST(BinomialDist, LargeRangeLargeRunTest) {
  pt::generators::std::BinomialDist binomial {0, 10000, 0.5};
  auto result = binomial(1000);
  ASSERT_EQ(result, (unsigned int) 5066);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

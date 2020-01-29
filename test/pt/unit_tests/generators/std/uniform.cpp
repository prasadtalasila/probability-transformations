#include <limits>
#include <gtest/gtest.h>

#include "pt/generators/std/uniform.cpp"

TEST(uniform_distribution, create) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  ASSERT_NE(&uniform, nullptr);
}

TEST(uniform_distribution, single_run) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform();
  ASSERT_EQ(result, (unsigned int) 16);
}

TEST(uniform_distribution, reset) {
  pt::generators::std::UniformDist uniform {0, 0, 100};

  auto initial = uniform(10);
  uniform.reset();
  auto second = uniform(10);

  ASSERT_EQ(initial, (unsigned int) 91);
  ASSERT_EQ(second, (unsigned int) 91);
}

TEST(uniform_distribution, small_run) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 81);
}

TEST(uniform_distribution, large_run) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 74);
}

TEST(uniform_distribution, large_range) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::UniformDist uniform {0, min, max};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 1388520715);
}

TEST(uniform_distribution, large_range_large_run) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::UniformDist uniform {0, min, max};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 1294273235);
}

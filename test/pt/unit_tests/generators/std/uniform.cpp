#include <limits>
#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(uniform_dist, create) {
  pt::generators::std::uniform_dist uniform {0, 0, 100};
  ASSERT_NE(&uniform, nullptr);
}

TEST(uniform_dist, single_run) {
  pt::generators::std::uniform_dist uniform {0, 0, 100};
  auto result = uniform();
  ASSERT_EQ(result, (unsigned int) 16);
}

TEST(uniform_dist, reset) {
  pt::generators::std::uniform_dist uniform {0, 0, 100};

  auto initial = uniform(10);
  uniform.reset();
  auto second = uniform(10);

  ASSERT_EQ(initial, (unsigned int) 91);
  ASSERT_EQ(second, (unsigned int) 91);
}

TEST(uniform_dist, small_run) {
  pt::generators::std::uniform_dist uniform {0, 0, 100};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 81);
}

TEST(uniform_dist, large_run) {
  pt::generators::std::uniform_dist uniform {0, 0, 100};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 74);
}

TEST(uniform_dist, large_range) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::uniform_dist uniform {0, min, max};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 1388520715);
}

TEST(uniform_dist, large_range_large_run) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::uniform_dist uniform {0, min, max};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 1294273235);
}

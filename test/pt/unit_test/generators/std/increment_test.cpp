#include <gtest/gtest.h>

#include "pt/generators/std/increment.cpp"

TEST(increment_distribution, create) {
  pt::generators::std::increment_distribution increment_dist1 {0, 1};
  pt::generators::std::increment_distribution increment_dist2 {0};
  ASSERT_NE(&increment_dist1, nullptr);
  ASSERT_NE(&increment_dist2, nullptr);
}

TEST(increment_distribution, single_run) {
  pt::generators::std::increment_distribution increment_dist1 {1,5};
  auto increment_dist2 = pt::generators::std::increment_distribution {1};
  ASSERT_EQ(increment_dist1(), (unsigned int) 6);
  ASSERT_EQ(increment_dist2(), (unsigned int) 2);
}

TEST(increment_distribution, reset) {
  pt::generators::std::increment_distribution increment_dist {5, 2};

  ASSERT_EQ(increment_dist(10), (unsigned int) 25);
  increment_dist.reset();
  ASSERT_EQ(increment_dist(5), (unsigned int) 15);
}

TEST(increment_distribution, small_run) {
  pt::generators::std::increment_distribution increment_dist {10};
  ASSERT_EQ(increment_dist(100), (unsigned int) 110);
}

TEST(increment_distribution, large_run) {
  pt::generators::std::increment_distribution increment_dist {50, 2};
  ASSERT_EQ(increment_dist(10000), (unsigned int) 20050);
}

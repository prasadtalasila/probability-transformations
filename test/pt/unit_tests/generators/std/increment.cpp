#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(increment_dist, create) {
  pt::generators::std::increment_dist increment_dist1 {0, 1};
  pt::generators::std::increment_dist increment_dist2 {0};
  ASSERT_NE(&increment_dist1, nullptr);
  ASSERT_NE(&increment_dist2, nullptr);
}

TEST(increment_dist, equality) {
  pt::generators::std::increment_dist increment_dist1 {0, 1};
  pt::generators::std::increment_dist increment_dist2 {0};
  pt::generators::std::increment_dist increment_dist3 {1};
  pt::generators::std::increment_dist increment_dist4 {0,4};
  ASSERT_TRUE(increment_dist1 == increment_dist2);
  ASSERT_FALSE(increment_dist1 == increment_dist3);
  ASSERT_FALSE(increment_dist1 == increment_dist4);
}

TEST(increment_dist, single_run) {
  pt::generators::std::increment_dist increment_dist1 {1,5};
  auto increment_dist2 = pt::generators::std::increment_dist {1};
  ASSERT_EQ(increment_dist1(), (unsigned int) 6);
  ASSERT_EQ(increment_dist2(), (unsigned int) 2);
}

TEST(increment_dist, reset) {
  pt::generators::std::increment_dist increment_dist {5, 2};

  ASSERT_EQ(increment_dist(10), (unsigned int) 25);
  increment_dist.reset();
  ASSERT_EQ(increment_dist(5), (unsigned int) 15);
}

TEST(increment_dist, small_run) {
  pt::generators::std::increment_dist increment_dist {10};
  ASSERT_EQ(increment_dist(100), (unsigned int) 110);
}

TEST(increment_dist, large_run) {
  pt::generators::std::increment_dist increment_dist {50, 2};
  ASSERT_EQ(increment_dist(10000), (unsigned int) 20050);
}

#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(const_dist, create) {
  pt::generators::std::const_dist const_dist {0};
  ASSERT_NE(&const_dist, nullptr);
}

TEST(const_dist, single_run) {
  pt::generators::std::const_dist const_dist {1};
  ASSERT_EQ(const_dist(), (unsigned int) 1);
}

TEST(const_dist, reset) {
  pt::generators::std::const_dist const_dist {5};

  ASSERT_EQ(const_dist(10), (unsigned int) 5);
  const_dist.reset();
  ASSERT_EQ(const_dist(10), (unsigned int) 5);
}

TEST(const_dist, equality) {
  pt::generators::std::const_dist const_dist {5};
  pt::generators::std::const_dist const_dist_exp {5};
  pt::generators::std::const_dist const_dist_exp2 {10};
  ASSERT_TRUE(const_dist == const_dist_exp);
  ASSERT_FALSE(const_dist == const_dist_exp2);
}

TEST(const_dist, small_run) {
  pt::generators::std::const_dist const_dist {10};
  ASSERT_EQ(const_dist(100), (unsigned int) 10);
}

TEST(const_dist, large_run) {
  pt::generators::std::const_dist const_dist {50};
  ASSERT_EQ(const_dist(10000), (unsigned int) 50);
}

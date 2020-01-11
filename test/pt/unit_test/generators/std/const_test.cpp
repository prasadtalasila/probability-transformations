#include <gtest/gtest.h>

#include "pt/generators/std/const.cpp"

TEST(const_distribution, create) {
  pt::generators::std::const_distribution const_dist {0};
  ASSERT_NE(&const_dist, nullptr);
}

TEST(const_distribution, single_run) {
  pt::generators::std::const_distribution const_dist {1};
  ASSERT_EQ(const_dist(), (unsigned int) 1);
}

TEST(const_distribution, reset) {
  pt::generators::std::const_distribution const_dist {5};

  ASSERT_EQ(const_dist(10), (unsigned int) 5);
  const_dist.reset();
  ASSERT_EQ(const_dist(10), (unsigned int) 5);
}

TEST(const_distribution, small_run) {
  pt::generators::std::const_distribution const_dist {10};
  ASSERT_EQ(const_dist(100), (unsigned int) 10);
}

TEST(const_distribution, LargeRunTest) {
  pt::generators::std::const_distribution const_dist {50};
  ASSERT_EQ(const_dist(10000), (unsigned int) 50);
}

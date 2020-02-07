#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(geometric_dist, create) {
  pt::generators::std::geometric_dist geom {0, 0.5};
  ASSERT_NE(&geom, nullptr);
}

TEST(geometric_dist, equality) {
  pt::generators::std::geometric_dist geom {0, 0.5};
  pt::generators::std::geometric_dist geom_exp {0, 0.5};
  pt::generators::std::geometric_dist geom_exp2 {0, 0.9};
  ASSERT_TRUE(geom == geom_exp);
  ASSERT_FALSE(geom == geom_exp2);
}

TEST(geometric_dist, single_run) {
  pt::generators::std::geometric_dist geom {0, 0.5};
  auto result = geom();
  ASSERT_EQ(result, (unsigned int) 0);
}

TEST(geometric_dist, reset) {
  pt::generators::std::geometric_dist geom {0, 0.5};

  auto initial = geom(10);
  geom.reset();
  auto second = geom(10);

  ASSERT_EQ(initial, (unsigned int) 3);
  ASSERT_EQ(second, (unsigned int) 3);
}

TEST(geometric_dist, small_run) {
  pt::generators::std::geometric_dist geom {0, 0.5};
  auto result = geom(100);
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(geometric_dist, large_run) {
  pt::generators::std::geometric_dist geom {0, 0.5};
  auto result = geom(1000);
  ASSERT_EQ(result, (unsigned int) 1);
}

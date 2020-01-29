#include <gtest/gtest.h>

#include "pt/generators/std/geom.cpp"

TEST(geometric_distribution, create) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  ASSERT_NE(&geom, nullptr);
}

TEST(geometric_distribution, single_run) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom();
  ASSERT_EQ(result, (unsigned int) 0);
}

TEST(geometric_distribution, reset) {
  pt::generators::std::GeometricDist geom {0, 0.5};

  auto initial = geom(10);
  geom.reset();
  auto second = geom(10);

  ASSERT_EQ(initial, (unsigned int) 3);
  ASSERT_EQ(second, (unsigned int) 3);
}

TEST(geometric_distribution, small_run) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom(100);
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(geometric_distribution, large_run) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom(1000);
  ASSERT_EQ(result, (unsigned int) 1);
}

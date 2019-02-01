#include <gtest/gtest.h>
#include <tuple>

#include "pt/generators/std/geom.cpp"

TEST(GeometricDist, CreateTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  ASSERT_NE(&geom, nullptr);
}

TEST(GeometricDist, SingleRunTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom();
  ASSERT_EQ(result, (unsigned int) 0);
}

TEST(GeometricDist, ResetTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};

  auto initial = geom(10);
  geom.reset();
  auto second = geom(10);

  ASSERT_EQ(initial, (unsigned int) 3);
  ASSERT_EQ(second, (unsigned int) 3);
}

TEST(GeometricDist, SmallRunTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom(100);
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(GeometricDist, LargeRunTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto result = geom(1000);
  ASSERT_EQ(result, (unsigned int) 1);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

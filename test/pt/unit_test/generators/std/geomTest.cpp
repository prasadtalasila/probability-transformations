#include <gtest/gtest.h>

#include "pt/generators/std/geom.cpp"

TEST(GeometricDist, CreateTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  auto dedupTable = geom.result();
  ASSERT_TRUE(dedupTable.entries() == 0);
}

TEST(GeometricDist, SmallRunTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  geom.run(10);
  auto dedupTable = geom.result();
  printf("%d\n", dedupTable.entries());
  ASSERT_TRUE(dedupTable.entries() == 5);
}

TEST(GeometricDist, LargeRunTest) {
  pt::generators::std::GeometricDist geom {0, 0.5};
  geom.run(1000);
  auto dedupTable = geom.result();
  ASSERT_TRUE(dedupTable.entries() == 10);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

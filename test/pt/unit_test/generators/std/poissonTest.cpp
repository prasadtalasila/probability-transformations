#include <gtest/gtest.h>

#include "pt/generators/std/poisson.cpp"

TEST(PoissonDist, CreateTest) {
  pt::generators::std::PoissonDist poisson {0, 1};
  ASSERT_NE(&poisson, nullptr);
}

TEST(PoissonDist, SingleRunTest) {
  pt::generators::std::PoissonDist poisson {0, 5};
  auto result = poisson();
  ASSERT_EQ(result, (unsigned int) 2);
}

TEST(PoissonDist, ResetTest) {
  pt::generators::std::PoissonDist poisson {0, 5};

  auto initial = poisson(10);
  poisson.reset();
  auto second = poisson(10);

  ASSERT_EQ(initial, (unsigned int) 6);
  ASSERT_EQ(second, (unsigned int) 6);
}

TEST(PoissonDist, SmallRunTest) {
  pt::generators::std::PoissonDist poisson {0, 10};
  auto result = poisson(100);
  ASSERT_EQ(result, (unsigned int) 4);
}

TEST(PoissonDist, LargeRunTest) {
  pt::generators::std::PoissonDist poisson {0, 15};
  auto result = poisson(1000);
  ASSERT_EQ(result, (unsigned int) 16);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

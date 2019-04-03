#include <limits>
#include <gtest/gtest.h>

#include "pt/generators/std/uniform.cpp"

TEST(UniformDist, CreateTest) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  ASSERT_NE(&uniform, nullptr);
}

TEST(UniformDist, SingleRunTest) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform();
  ASSERT_EQ(result, (unsigned int) 16);
}

TEST(UniformDist, ResetTest) {
  pt::generators::std::UniformDist uniform {0, 0, 100};

  auto initial = uniform(10);
  uniform.reset();
  auto second = uniform(10);

  ASSERT_EQ(initial, (unsigned int) 91);
  ASSERT_EQ(second, (unsigned int) 91);
}

TEST(UniformDist, SmallRunTest) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 81);
}

TEST(UniformDist, LargeRunTest) {
  pt::generators::std::UniformDist uniform {0, 0, 100};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 74);
}

TEST(UniformDist, LargeRangeTest) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::UniformDist uniform {0, min, max};
  auto result = uniform(100);
  ASSERT_EQ(result, (unsigned int) 1388520715);
}

TEST(UniformDist, LargeRangeLargeRunTest) {
  auto min = std::numeric_limits<unsigned int>::min();
  auto max = std::numeric_limits<unsigned int>::max();
  pt::generators::std::UniformDist uniform {0, min, max};
  auto result = uniform(1000);
  ASSERT_EQ(result, (unsigned int) 1294273235);
}



int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

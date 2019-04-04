#include <utility>

#include <gtest/gtest.h>

#include "pt/transforms/std/GolombRice.cpp"

TEST(GolombRice, CreateTest) {
  pt::transforms::std::GolombRice gr {1};
  ASSERT_NE(&gr, nullptr);
}

TEST(GolombRice, DecodeTest) {
  pt::transforms::std::GolombRice gr {1};
  auto num = (unsigned int) 10;
  auto result = gr.decode(num);
  std::pair<unsigned int, unsigned int> expected {0, num};
  ASSERT_EQ(result, expected);
}

TEST(GolombRice, DecodeLargeNumberTest) {
  pt::transforms::std::GolombRice gr {1};
  auto num = (unsigned int) 100000;
  auto result = gr.decode(num);
  std::pair<unsigned int, unsigned int> expected {99840, 160};
  ASSERT_EQ(result, expected);
}

TEST(GolombRice, EncodeTest) {
  pt::transforms::std::GolombRice gr {2};
  unsigned int expected = 10;
  std::pair<unsigned int, unsigned int> pair {expected, expected};
  auto result = gr.encode(pair);
  ASSERT_EQ(result, expected);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

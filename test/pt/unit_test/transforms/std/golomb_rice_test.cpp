#include <utility>

#include <gtest/gtest.h>

#include "pt/transforms/std/golomb_rice.cpp"

TEST(golomb_rice, CreateTest) {
  pt::transforms::std::golomb_rice gr {1};
  ASSERT_NE(&gr, nullptr);
}

TEST(golomb_rice, decode) {
  pt::transforms::std::golomb_rice gr {1};
  auto num = (unsigned int) 10;
  auto result = gr.decode(num);
  std::pair<unsigned int, unsigned int> expected {0, num};
  ASSERT_EQ(result, expected);
}

TEST(golomb_rice, decode_large_number) {
  pt::transforms::std::golomb_rice gr {1};
  auto num = (unsigned int) 100000;
  auto result = gr.decode(num);
  std::pair<unsigned int, unsigned int> expected {99840, 160};
  ASSERT_EQ(result, expected);
}

TEST(golomb_rice, encode) {
  pt::transforms::std::golomb_rice gr {2};
  unsigned int expected = 10;
  std::pair<unsigned int, unsigned int> pair {expected, expected};
  auto result = gr.encode(pair);
  ASSERT_EQ(result, expected);
}

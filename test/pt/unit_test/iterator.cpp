#include "pt/unit_test/test_double/mock_iterator.hpp"

#include <gtest/gtest.h>

#include <string>

using ::testing::AtLeast;
using ::testing::Return;

TEST(iterator_if, begin_method) {
  test::mock_iterator<double> double_iterator {};

  EXPECT_CALL(double_iterator, begin());

  double_iterator.begin();
}

TEST(iterator_if, has_next_method) {
  test::mock_iterator<int> int_iterator {};

  EXPECT_CALL(int_iterator, has_next()).
    Times(2).
    WillOnce(Return(true)).
    WillOnce(Return(false));

  ASSERT_EQ(int_iterator.has_next(), true);
  ASSERT_EQ(int_iterator.has_next(), false);
}

TEST(iterator_if, next_method) {
  test::mock_iterator<std::string> str_iterator {};

  std::string str {"hello"};
  EXPECT_CALL(str_iterator, next()).
    Times(AtLeast(5)).
    WillRepeatedly(Return(str));

  for (int i = 0; i < 10; i++) {
    ASSERT_EQ(str_iterator.next(), str);
  }
}


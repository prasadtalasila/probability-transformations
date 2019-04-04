#include <gtest/gtest.h>

#include "gr_deduplication/util.hpp"

class ExperimentsUtilTest : public ::testing::Test {
};

TEST_F(ExperimentsUtilTest, DigitsTest) {
  ASSERT_EQ(digits(5), 1);
  ASSERT_EQ(digits(500), 3);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

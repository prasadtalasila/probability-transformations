#include <gtest/gtest.h>

#include "pt/dedup/dedup.hpp"

class DedupTest : public ::testing::Test {
};

TEST_F(DedupTest, CompressionGainTest) {
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int Sdt = 5;
  int f=1;
  int N = 1000;
  float CGd;

  CGd = pt::dedup::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 142.823, 0.5);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

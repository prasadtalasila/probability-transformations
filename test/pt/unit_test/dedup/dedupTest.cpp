#include <gtest/gtest.h>

#include "pt/dedup/dedup.hpp"

class DedupTest : public ::testing::Test {
};

TEST_F(DedupTest, CompressionGainTest) {
  int m = 1024;
  int Smd = 40;
  int N = 1000;
  int Si = 2;
  int Sdt = 5;
  int f=1;
  float CGd;

  CGd = pt::dedup::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 142.823, 0.5);
}

TEST_F(DedupTest, CompressionGainGDTest) {
  int m = 1024;
  int Smd = 40;
  int N = 1000;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 2;
  int Sgdt = 24;
  int f=1;
  float CGgd;

  CGgd = pt::dedup::compression_gain_gd(m, Smd, N,
                                        Spi, Sp, Sd, Sgdt, f);
  ASSERT_NEAR(CGgd, 35.78, 0.5);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

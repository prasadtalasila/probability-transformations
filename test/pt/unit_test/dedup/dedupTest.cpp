#include <math.h>
#include <gtest/gtest.h>

#include "pt/dedup/dedup.hpp"

class DedupTest : public ::testing::Test {
};

TEST_F(DedupTest, CompressionGainTest) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 1000;
  int Si = 2;
  int Sdt = 5;
  int f=1;
  double CGd;

  CGd = pt::dedup::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 142.823, 0.5);
}

TEST_F(DedupTest, CompressionGainGDTest) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 1000;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 2;
  int Sgdt = 24;
  int f=1;
  double CGgd;

  CGgd = pt::dedup::compression_gain_gd(m, Smd, N,
                                        Spi, Sp, Sd, Sgdt, f);
  ASSERT_NEAR(CGgd, 35.78, 0.5);
}

TEST_F(DedupTest, CompressionGainLongTest) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = pow(10,13);
  int Si = 2;
  int Sdt = 351*pow(10,5);
  int f=1;
  double CGd;

  CGd = pt::dedup::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 511.0797, 0.01);
}

TEST_F(DedupTest, CompressionGainGDLongTest) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = pow(10,13);
  int Spi = 2;
  int Sp = 1023;
  int Sd = 1;
  int Sgdt = 24;
  int f=1;
  double CGgd;

  CGgd = pt::dedup::compression_gain_gd(m, Smd, N,
                                        Spi, Sp, Sd, Sgdt, f);
  ASSERT_NEAR(CGgd, 341.33, 0.01);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

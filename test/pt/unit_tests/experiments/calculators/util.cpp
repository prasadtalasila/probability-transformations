#include <math.h>
#include <gtest/gtest.h>

#include "pt/experiments/calculators/calculator.hpp"

TEST(util, compression_gain) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 1000;
  int Si = 2;
  int Sdt = 5;
  int f=1;
  double CGd;

  CGd = pt::experiments::calculators::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 142.823, 0.5);
}

TEST(util, compression_gain_gd) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 1000;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 2;
  int Sgdt = 24;
  int f=1;
  double CGgd;

  CGgd = pt::experiments::calculators::compression_gain_gd(m, Smd, N,
    Spi, Sp, Sd, Sgdt, f);
  ASSERT_NEAR(CGgd, 35.78, 0.5);
}

TEST(util, compression_gain_long) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = pow(10,13);
  int Si = 2;
  int Sdt = 351*pow(10,5);
  int f=1;
  double CGd;

  CGd = pt::experiments::calculators::compression_gain(m, Smd, N, Si, Sdt, f);
  ASSERT_NEAR(CGd, 511.0797, 0.01);
}

TEST(util, compression_gain_gd_long) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = pow(10,13);
  int Spi = 2;
  int Sp = 1023;
  int Sd = 1;
  int Sgdt = 24;
  int f=1;
  double CGgd;

  CGgd = pt::experiments::calculators::compression_gain_gd(m, Smd, N,
    Spi, Sp, Sd, Sgdt, f);
  ASSERT_NEAR(CGgd, 341.33, 0.01);
}

TEST(util, table_size) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 1000;
  int Si = 2;
  int f=1;
  double CG = 100;
  int Sdt;

  Sdt = pt::experiments::calculators::table_size(m, Smd, N, Si, CG, f);
  ASSERT_EQ(Sdt, 8);
}

TEST(util, table_size_gd) {
  int m = 1024;
  int Smd = 40;
  unsigned long long N = 10000;
  int Spi = 2;
  int Sp = 1022;
  int Sd = 2;
  int f=1;
  double CGgd = 23.8;
  int Sgdt;

  Sgdt = pt::experiments::calculators::table_size_gd(
    m, Smd, N, Spi, Sp, Sd, CGgd, f);
  ASSERT_EQ(Sgdt, 381);
}

#include <gtest/gtest.h>

#include "pt/generators/std/distribution.hpp"

TEST(log_dist, create) {
  pt::generators::std::log_dist log_dist1 {5};
  pt::generators::std::log_dist log_dist2 {10};
  ASSERT_NE(&log_dist1, nullptr);
  ASSERT_NE(&log_dist2, nullptr);
}

TEST(log_dist, invalid_base) {
  ASSERT_DEATH((pt::generators::std::log_dist {0}),
    "Invalid base value for log generator");
}

TEST(log_dist, equality) {
  pt::generators::std::log_dist log_dist1 {5};
  pt::generators::std::log_dist log_dist2 {5};
  pt::generators::std::log_dist log_dist3 {10};
  for (int i = 0; i <= 10; i++) {
    log_dist1();
  }
  ASSERT_TRUE(log_dist1 == log_dist2);
  ASSERT_FALSE(log_dist1 == log_dist3);
}

TEST(log_dist, reset) {
  pt::generators::std::log_dist log {5};
  auto initial = log(10);
  log.reset();
  auto second = log(10);

  ASSERT_EQ(initial, second);
}

TEST(log_dist, base_2) {
  pt::generators::std::log_dist log {2};

  std::vector<int> vint_exp(10), vint(10);
  for (int i = 0; i <= 10; i++) {
    vint_exp.push_back(std::pow(2,i));
    vint.push_back(log());
  }

  ASSERT_EQ(vint, vint_exp);
}

TEST(log_dist, base_10) {
  pt::generators::std::log_dist log {10};

  std::vector<int> vint_exp(27), vint(27);
  for (int p = 0; p <= 2; p++) {
    for (int m = 1; m <= 9; m++) {
      vint_exp.push_back(m*std::pow(10,p));
      vint.push_back(log());
    }
  }

  ASSERT_EQ(vint, vint_exp);
}

TEST(log_dist, n_steps) {
  pt::generators::std::log_dist log {10};

  log(10);
  ASSERT_EQ(log(), (unsigned int) 20);
}

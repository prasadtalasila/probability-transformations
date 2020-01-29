#include <gtest/gtest.h>

#include "pt/generators/std/log.cpp"

TEST(log_distribution, create) {
  pt::generators::std::log_distribution log_dist1 {5};
  pt::generators::std::log_distribution log_dist2 {10};
  ASSERT_NE(&log_dist1, nullptr);
  ASSERT_NE(&log_dist2, nullptr);
}

TEST(log_distribution, invalid_base) {
  ASSERT_DEATH((pt::generators::std::log_distribution {0}),
    "Invalid base value for log generator");
}

TEST(log_distribution, base_2) {
  pt::generators::std::log_distribution log {2};

  std::vector<int> vint_exp(10), vint(10);
  for (int i = 0; i <= 10; i++) {
    vint_exp.push_back(std::pow(2,i));
    vint.push_back(log());
  }

  ASSERT_EQ(vint, vint_exp);
}

TEST(log_distribution, base_10) {
  pt::generators::std::log_distribution log {10};

  std::vector<int> vint_exp(27), vint(27);
  for (int p = 0; p <= 2; p++) {
    for (int m = 1; m <= 9; m++) {
      vint_exp.push_back(m*std::pow(10,p));
      vint.push_back(log());
    }
  }

  ASSERT_EQ(vint, vint_exp);
}

TEST(log_distribution, n_steps) {
  pt::generators::std::log_distribution log {10};

  log(10);
  ASSERT_EQ(log(), (unsigned int) 20);
}

#include <gtest/gtest.h>

#include "gr_wrapper.cpp"
#include "pt/generators/std/binomial.cpp"
#include "pt/generators/std/const.cpp"

TEST(gr_wrapper, create) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::transforms::std::golomb_rice gr {1};

  paper_results::gr_wrapper gr_wrapper {binomial, gr};

  ASSERT_NE(&gr_wrapper, nullptr);
}

TEST(gr_wrapper, binomial_single_run) {
  pt::generators::std::BinomialDist binomial {0, 100, 0.5};
  pt::transforms::std::golomb_rice gr {1};
  paper_results::gr_wrapper gr_wrapper {binomial, gr};

  auto result = gr_wrapper();

  ASSERT_EQ(result, (unsigned int) 0);
}

TEST(gr_wrapper, binomial_large_run) {
  pt::generators::std::BinomialDist binomial {100, 100, 0.5};
  pt::transforms::std::golomb_rice gr {1};
  paper_results::gr_wrapper gr_wrapper {binomial, gr};

  auto result = gr_wrapper(100);

  ASSERT_EQ(result, (unsigned int) 0);
}

TEST(gr_wrapper, uniform_large_run) {
  pt::generators::std::const_distribution const_dist {1000};
  pt::transforms::std::golomb_rice gr {1};
  paper_results::gr_wrapper gr_wrapper {const_dist, gr};
  auto result = gr_wrapper();
  ASSERT_EQ(result, (unsigned int) 768);
}

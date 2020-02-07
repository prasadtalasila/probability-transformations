#include <algorithm>
#include <fstream>
#include <tuple>

#include <gtest/gtest.h>

#include "gen_size/classic/gs_classic.hpp"
#include "pt/util.hpp"
#include "paper_results/integration_tests/gen_size/util.hpp"

TEST(binomial, create) {
  paper_results::gen_size::classic::binomial binomial;
  ASSERT_NE(&binomial, nullptr);
}

TEST(binomial, small_run) {
  [[maybe_unused]] paper_results::gen_size::classic::binomial binomial;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/classic/data/binomial.out");
  auto vec_exp = split_string_vector(strv_exp);

  auto strv = binomial.estimate();
  auto vec = split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

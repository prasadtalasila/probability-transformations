#include "deduplication/classic/cd_deduplication.hpp"
#include "logger.hpp"
#include "paper_results/integration_tests/test_doubles/collector.hpp"
#include "pt/util.hpp"

#include <gtest/gtest.h>
#include <iostream>

TEST(dedup_classic_binomial, create) {
  collector::clear();
  paper_results::dedup::cd::binomial_dedup binomial;

  ASSERT_NE(&binomial, nullptr);
}
TEST(dedup_classic_binomial, small_run) {
  collector::clear();
  paper_results::dedup::cd::binomial_dedup binomial;

  std::string path_prefix {"test/paper_results/integration_tests/"};
  std::string filename = path_prefix +
    "deduplication/classic/data/binomial.out";
  auto strv_exp = pt::read_from_file(filename);

  binomial.run();
  auto strv = collector::get();
  collector::clear();

  ASSERT_TRUE(strv == strv_exp);
}

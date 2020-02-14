#include "deduplication/gr/gd_deduplication.hpp"
#include "logger.hpp"
#include "paper_results/integration_tests/test_doubles/collector.hpp"
#include "pt/util.hpp"

#include <gtest/gtest.h>

#include <iostream>

void small_run_gd (paper_results::dedup::deduplication& dedup_exp,
  std::string data_filename);
std::string path_prefix_gd
  {"test/paper_results/integration_tests/deduplication/gr/data/"};

TEST(dedup_gd_binomial, create) {
  collector::clear();
  paper_results::dedup::gd::binomial_dedup binomial;

  ASSERT_NE(&binomial, nullptr);
}

TEST(dedup_gd_binomial, small_run) {
  collector::clear();
  paper_results::dedup::gd::binomial_dedup binomial;
  std::string data_filename = "binomial.out";

  small_run_gd(std::ref(binomial), data_filename);
}

TEST(dedup_gd_geom, create) {
  collector::clear();
  paper_results::dedup::gd::geom_dedup geom;

  ASSERT_NE(&geom, nullptr);
}

TEST(dedup_gd_geom, small_run) {
  collector::clear();
  paper_results::dedup::gd::geom_dedup geom;
  std::string data_filename = "geom.out";

  small_run_gd(std::ref(geom), data_filename);
}

TEST(dedup_gd_poisson, create) {
  collector::clear();
  paper_results::dedup::gd::poisson_dedup poisson;

  ASSERT_NE(&poisson, nullptr);
}

TEST(dedup_gd_poisson, small_run) {
  collector::clear();
  paper_results::dedup::gd::poisson_dedup poisson;
  std::string data_filename = "poisson.out";

  small_run_gd(std::ref(poisson), data_filename);
}

TEST(dedup_gd_uniform, create) {
  collector::clear();
  paper_results::dedup::gd::uniform_dedup uniform;

  ASSERT_NE(&uniform, nullptr);
}

TEST(dedup_gd_uniform, small_run) {
  collector::clear();
  paper_results::dedup::gd::uniform_dedup uniform;
  std::string data_filename = "uniform.out";

  small_run_gd(std::ref(uniform), data_filename);
}

void small_run_gd(paper_results::dedup::deduplication& dedup_exp,
  std::string data_filename) {
  std::string filename = path_prefix_gd + data_filename;
  auto strv_exp = pt::read_from_file(filename);

  dedup_exp.run();
  auto strv = collector::get();
  collector::clear();

  ASSERT_TRUE(strv == strv_exp);
}

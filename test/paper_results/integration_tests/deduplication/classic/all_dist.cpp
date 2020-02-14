#include "deduplication/classic/cd_deduplication.hpp"
#include "logger.hpp"
#include "paper_results/integration_tests/test_doubles/collector.hpp"
#include "pt/util.hpp"

#include <gtest/gtest.h>

void small_run_classic (paper_results::dedup::deduplication& dedup_exp,
  std::string data_filename);
std::string path_prefix_classic
  {"test/paper_results/integration_tests/deduplication/classic/data/"};

TEST(dedup_classic_binomial, create) {
  collector::clear();
  paper_results::dedup::cd::binomial_dedup binomial;

  ASSERT_NE(&binomial, nullptr);
}

TEST(dedup_classic_binomial, small_run) {
  collector::clear();
  paper_results::dedup::cd::binomial_dedup binomial;
  std::string data_filename = "binomial.out";

  small_run_classic(std::ref(binomial), data_filename);
}

TEST(dedup_classic_geom, create) {
  collector::clear();
  paper_results::dedup::cd::geom_dedup geom;

  ASSERT_NE(&geom, nullptr);
}

TEST(dedup_classic_geom, small_run) {
  collector::clear();
  paper_results::dedup::cd::geom_dedup geom;
  std::string data_filename = "geom.out";

  small_run_classic(std::ref(geom), data_filename);
}

TEST(dedup_classic_poisson, create) {
  collector::clear();
  paper_results::dedup::cd::poisson_dedup poisson;

  ASSERT_NE(&poisson, nullptr);
}

TEST(dedup_classic_poisson, small_run) {
  collector::clear();
  paper_results::dedup::cd::poisson_dedup poisson;
  std::string data_filename = "poisson.out";

  small_run_classic(std::ref(poisson), data_filename);
}

TEST(dedup_classic_uniform, create) {
  collector::clear();
  paper_results::dedup::cd::uniform_dedup uniform;

  ASSERT_NE(&uniform, nullptr);
}

TEST(dedup_classic_uniform, small_run) {
  collector::clear();
  paper_results::dedup::cd::uniform_dedup uniform;
  std::string data_filename = "uniform.out";

  small_run_classic(std::ref(uniform), data_filename);
}

void small_run_classic(paper_results::dedup::deduplication& dedup_exp,
  std::string data_filename) {
  std::string filename = path_prefix_classic + data_filename;
  auto strv_exp = pt::read_from_file(filename);

  dedup_exp.run();
  auto strv = collector::get();
  collector::clear();

  ASSERT_TRUE(strv == strv_exp);
}

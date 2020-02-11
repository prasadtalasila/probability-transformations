#include <algorithm>
#include <fstream>
#include <tuple>

#include <gtest/gtest.h>

#include "gen_size/classic/gs_classic.hpp"
#include "pt/util.hpp"

TEST(classic_binomial, create) {
  paper_results::gen_size::classic::binomial binomial;
  ASSERT_NE(&binomial, nullptr);
}

TEST(classic_binomial, small_run) {
  paper_results::gen_size::classic::binomial binomial;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/classic/data/binomial.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = binomial.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(classic_geom, create) {
  paper_results::gen_size::classic::geom geom;
  ASSERT_NE(&geom, nullptr);
}

TEST(classic_geom, small_run) {
  paper_results::gen_size::classic::geom geom;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/classic/data/geom.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = geom.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(classic_poisson, create) {
  paper_results::gen_size::classic::poisson poisson;
  ASSERT_NE(&poisson, nullptr);
}

TEST(classic_poisson, complete_run) {
  paper_results::gen_size::classic::poisson poisson;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/classic/data/poisson.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = poisson.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(classic_uniform, create) {
  paper_results::gen_size::classic::uniform uniform;
  ASSERT_NE(&uniform, nullptr);
}

TEST(classic_uniform, complete_run) {
  paper_results::gen_size::classic::uniform uniform;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/classic/data/uniform.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = uniform.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

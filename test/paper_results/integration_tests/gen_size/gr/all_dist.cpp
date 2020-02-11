#include <algorithm>
#include <fstream>
#include <tuple>

#include <gtest/gtest.h>

#include "gen_size/gr/gs_gr.hpp"
#include "pt/util.hpp"

TEST(gr_binomial, create) {
  paper_results::gen_size::gr::binomial binomial;
  ASSERT_NE(&binomial, nullptr);
}

TEST(gr_binomial, small_run) {
  paper_results::gen_size::gr::binomial binomial;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/gr/data/binomial.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = binomial.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(gr_geom, create) {
  paper_results::gen_size::gr::geom geom;
  ASSERT_NE(&geom, nullptr);
}

TEST(gr_geom, small_run) {
  paper_results::gen_size::gr::geom geom;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/gr/data/geom.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = geom.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(gr_poisson, create) {
  paper_results::gen_size::gr::poisson poisson;
  ASSERT_NE(&poisson, nullptr);
}

TEST(gr_poisson, small_run) {
  paper_results::gen_size::gr::poisson poisson;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/gr/data/poisson.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = poisson.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

TEST(gr_uniform, create) {
  paper_results::gen_size::gr::uniform uniform;
  ASSERT_NE(&uniform, nullptr);
}

TEST(gr_uniform, small_run) {
  paper_results::gen_size::gr::uniform uniform;

  auto strv_exp = pt::read_from_file(
    "test/paper_results/integration_tests/gen_size/gr/data/uniform.out");
  auto vec_exp = pt::split_string_vector(strv_exp);

  auto strv = uniform.estimate();
  auto vec = pt::split_string_vector(strv);

  ASSERT_TRUE(strv[1] == strv_exp[1]);    //header match
  ASSERT_TRUE(vec == vec_exp);
}

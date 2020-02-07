#include <fstream>

#include <gtest/gtest.h>

#include <sstream>

#include "pt/util.hpp"

TEST(util, read_non_existing_file) {
  ASSERT_DEATH(pt::read_from_file("nofile.txt"), "file does not exist");
}

TEST(util, read_small_file) {
  std::ifstream infile_exp(
    "test/pt/integration_tests/data/small_exp.out");
  std::vector<std::string> str_vec_exp;
  std::string str;

  while(std::getline(infile_exp, str)) {
    str_vec_exp.push_back(str);
  }

  auto str_vec = pt::read_from_file(
    "test/pt/integration_tests/data/small.out");

  ASSERT_TRUE(str_vec == str_vec_exp);
}

TEST(util, read_large_file) {
  std::ifstream infile_exp(
    "test/pt/integration_tests/data/large_exp.out");
  std::vector<std::string> str_vec_exp;
  std::string str;

  while(std::getline(infile_exp, str)) {
    str_vec_exp.push_back(str);
  }

  auto str_vec = pt::read_from_file(
    "test/pt/integration_tests/data/large.out");

  ASSERT_TRUE(str_vec == str_vec_exp);
}

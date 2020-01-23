#include <gtest/gtest.h>

//#include <cstdio>
#include <stdio.h>

#include "pt/util.hpp"

TEST(UtilTest, DigitsTest) {
  ASSERT_EQ(pt::digits(5), 1);
  ASSERT_EQ(pt::digits(500), 3);
}

TEST(UtilTest, TruncateTest) {
  std::string str_out, str_expected;
  std::ostringstream ss;

  str_expected.assign("0.01");
  ss << pt::truncate_n_digits(0.014568, 1);
  str_out.assign(ss.str());
  ASSERT_EQ(str_out, str_expected);

  str_expected.assign("0.246");
  ss.str("");   //clear ostringstream
  ss << pt::truncate_n_digits(0.24678, 3);
  str_out.assign(ss.str());
  ASSERT_EQ(str_out, str_expected);
}

TEST(UtilTest, StringifyTest) {
  std::ostringstream oss;
  oss << "0.1,0.2" << std::endl;
  std::vector<float> v;
  v.insert(v.end(), 0.1);
  v.insert(v.end(), 0.2);

  std::string str = pt::stringify_vector(v);
  ASSERT_EQ(str, oss.str());
}

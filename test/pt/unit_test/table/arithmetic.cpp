#include "pt/helper/create.hpp"
#include "pt/table/arithmetic.hpp"
#include "pt/unit_test/test_double/table/mock_table.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::IsTrue;
using ::testing::Return;

namespace test {
TEST(table_arithmetic, DISABLED_merge_same_table) {
  auto freq_map = test::create_freq_map();
  test::mock_table mock_table {freq_map};
  std::vector<double> freq_exp;
  for (auto itr = freq_map.begin(); itr != freq_map.end(); itr++) {
    freq_exp.push_back(2*(itr->second));
  }

  pt::table::arithmetic::merge(mock_table, mock_table);
  auto freq = mock_table.frequencies();

  ASSERT_EQ(freq, freq_exp);
  std::cout << freq[0] << "," << freq[1] << "," << freq[2] << std::endl;
  //ASSERT_THAT(freq, ElementsAre(freq_exp));
}

}
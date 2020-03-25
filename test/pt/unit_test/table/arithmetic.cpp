#include "pt/helper/create.hpp"
#include "pt/table/arithmetic.hpp"
#include "pt/helper/test_double/table/mock_table.hpp"

#include <gtest/gtest.h>

#include <cstddef>

using ::testing::AtMost;
using ::testing::Eq;
using ::testing::IsFalse;
using ::testing::IsTrue;
using ::testing::Return;

namespace test {
TEST(table_arithmetic_unit, merge_same_table) {
  auto freq_map = test::create_freq_map();
  test::mock_table mock_table {freq_map};
  std::vector<double> freq_exp;
  for (auto itr = freq_map.begin(); itr != freq_map.end(); itr++) {
    freq_exp.push_back(2*(itr->second));
  }
  auto keys = mock_table.keys();

  EXPECT_CALL(mock_table, begin())
    .WillOnce(Return());
  EXPECT_CALL(mock_table, has_next())
    .WillOnce(Return(true))
    .WillOnce(Return(true))
    .WillOnce(Return(true))
    .WillRepeatedly(Return(false));
  EXPECT_CALL(mock_table, next())
    .WillOnce(Return(keys[0]))
    .WillOnce(Return(keys[1]))
    .WillOnce(Return(keys[2]));

  EXPECT_CALL(mock_table, blocks_stored())
    .Times(3)
    .WillRepeatedly(Return(false));

  auto status = pt::table_merge(mock_table, mock_table);
  auto freq = mock_table.frequencies();

  ASSERT_THAT(freq, Eq(freq_exp));
  ASSERT_THAT(status, IsTrue());
}

TEST(table_arithmetic_unit, merge_different_tables) {
  auto base_freq_map = test::create_freq_map();
  test::mock_table base_table {base_freq_map};

  std::map<std::string, double> merge_freq_map;
  merge_freq_map.insert({"ef46db3751d8e994", 1});
  merge_freq_map.insert({"ef46db3751d8e995", 2});
  test::mock_table merge_table {merge_freq_map};

  auto freq_map_exp = test::create_freq_map();
  freq_map_exp.merge(merge_freq_map);
  std::vector<double> freq_exp;
  for (auto itr = freq_map_exp.begin(); itr != freq_map_exp.end(); itr++) {
    freq_exp.push_back(itr->second);
  }

  auto merge_keys = merge_table.keys();

  EXPECT_CALL(merge_table, begin())
    .WillOnce(Return());
  EXPECT_CALL(merge_table, has_next())
    .WillOnce(Return(true))
    .WillOnce(Return(true))
    .WillRepeatedly(Return(false));
  EXPECT_CALL(merge_table, next())
    .WillOnce(Return(merge_keys[0]))
    .WillOnce(Return(merge_keys[1]));

  EXPECT_CALL(base_table, blocks_stored())
    .WillOnce(Return(false));
  EXPECT_CALL(merge_table, blocks_stored())
    .Times(2)
    .WillRepeatedly(Return(false));

  auto status = pt::table_merge(base_table, merge_table);
  auto freq = base_table.frequencies();

  ASSERT_THAT(freq, Eq(freq_exp));
  ASSERT_THAT(status, IsTrue());
}


TEST(table_arithmetic_unit, merge_different_tables_with_blocks_stored) {
  std::map<std::string, double> base_map, merge_map;
  base_map.insert({"ef46db3751d8e994", 1});
  merge_map.insert({"ef46db3751d8e995", 2});
  test::mock_table base_table {base_map};
  test::mock_table merge_table {merge_map};

  std::map<std::string, double> map_exp;
  map_exp.merge(base_map);
  map_exp.merge(merge_map);

  std::vector<double> freq_exp;
  for (auto itr = map_exp.begin(); itr != map_exp.end(); itr++) {
    freq_exp.push_back(itr->second);
  }

  auto merge_keys = merge_table.keys();
  std::vector<uint8_t> empty_data;

  EXPECT_CALL(base_table, blocks_stored())
    .WillOnce(Return(true));
  EXPECT_CALL(merge_table, blocks_stored())
    .Times(2)
    .WillRepeatedly(Return(true));

  EXPECT_CALL(merge_table, begin())
    .WillOnce(Return());
  EXPECT_CALL(merge_table, has_next())
    .WillOnce(Return(true))
    .WillRepeatedly(Return(false));
  EXPECT_CALL(merge_table, next())
    .WillOnce(Return("ef46db3751d8e995"));

  EXPECT_CALL(merge_table, get("ef46db3751d8e995", empty_data))
    .WillOnce(Return(true));
  std::pair put_return = {true, "ef46db3751d8e995"};
  EXPECT_CALL(base_table, put(empty_data, 2))
    .WillOnce(Return(put_return));

  pt::table_merge(base_table, merge_table);
}

TEST(table_arithmetic_unit, merge_incompatible_tables) {
  auto base_freq_map = test::create_freq_map();
  test::mock_table base_table {base_freq_map};
  test::mock_table merge_table {base_freq_map};

  EXPECT_CALL(base_table, blocks_stored())
    .WillOnce(Return(true));
  EXPECT_CALL(merge_table, blocks_stored())
    .Times(2)
    .WillRepeatedly(Return(false));

  auto status = pt::table_merge(base_table, merge_table);

  ASSERT_THAT(status, IsFalse());
}

TEST(table_arithmetic_unit, equal_tables) {
  auto freq_map = test::create_freq_map();
  test::mock_table mock_table {freq_map};

  auto equality = pt::table_equality(mock_table, mock_table);

  ASSERT_THAT(equality, IsTrue());
}

TEST(table_arithmetic_unit, unequal_tables_with_different_sizes) {
  auto freq_map = test::create_freq_map();
  test::mock_table mock_table1 {freq_map};

  freq_map.insert({"ef46db3751d8e994", 1});
  freq_map.insert({"ef46db3751d8e995", 2});
  test::mock_table mock_table2 {freq_map};
  
  auto equality = pt::table_equality(mock_table1, mock_table2);

  ASSERT_THAT(equality, IsFalse());
}

TEST(table_arithmetic_unit, unequal_tables_with_different_frequencies) {
  std::map<std::string, double> ref_map;
  std::map<std::string, double> verify_map;
  ref_map.insert({"ef46db3751d8e994", 1});
  verify_map.insert({"ef46db3751d8e994", 2});
  test::mock_table ref_table {ref_map};
  test::mock_table verify_table {verify_map};
  
  EXPECT_CALL(ref_table,begin());
  EXPECT_CALL(ref_table,has_next())
    .Times(AtMost(2))
    .WillOnce(Return(true))
    .WillOnce(Return(false));
  EXPECT_CALL(ref_table,next())
    .WillOnce(Return("ef46db3751d8e994"));

  auto equality = pt::table_equality(ref_table, verify_table);

  ASSERT_THAT(equality, IsFalse());
}

TEST(table_arithmetic_unit, invalid_demerge) {
  std::map<std::string, double> base_map;
  std::map<std::string, double> demerge_map;
  base_map.insert({"ef46db3751d8e994", 1});
  demerge_map.insert({"ef46db3751d8e994", 2});

  test::mock_table base_table {base_map};
  test::mock_table demerge_table {demerge_map};

  EXPECT_CALL(demerge_table,begin());
  EXPECT_CALL(demerge_table,has_next())
    .Times(1)
    .WillOnce(Return(true));
  EXPECT_CALL(demerge_table,next())
    .WillOnce(Return("ef46db3751d8e994"));

  auto status = pt::table_demerge(base_table, demerge_table);

  ASSERT_THAT(status, IsFalse());
}

TEST(table_arithmetic_unit, valid_demerge) {
  std::map<std::string, double> base_map;
  std::map<std::string, double> demerge_map;
  base_map.insert({"ef46db3751d8e994", 2});
  demerge_map.insert({"ef46db3751d8e994", 1});

  test::mock_table base_table {base_map};
  test::mock_table demerge_table {demerge_map};

  EXPECT_CALL(demerge_table,begin())
    .Times(2);
  EXPECT_CALL(demerge_table,has_next())
    //.Times(4)
    .WillOnce(Return(true))
    .WillOnce(Return(false))
    .WillOnce(Return(true))
    .WillOnce(Return(false));
  EXPECT_CALL(demerge_table,next())
    .WillRepeatedly(Return("ef46db3751d8e994"));

  auto status = pt::table_demerge(base_table, demerge_table);

  ASSERT_THAT(status, IsTrue());
}

}
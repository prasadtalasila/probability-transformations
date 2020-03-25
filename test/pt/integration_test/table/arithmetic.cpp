#include "pt/helper/create.hpp"
#include "pt/storage/ram_storage.hpp"
#include "pt/table/table.hpp"
#include "pt/table/arithmetic.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Eq;
using ::testing::IsFalse;
using ::testing::IsTrue;

namespace test {
TEST(table_arithmetic_integration, merge_same_table) {
  pt::ram_storage ram_storage {};
  pt::table table {ram_storage};

  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  double count = 1000;
  double total_count = 0;

  auto result = table.put(data, count);

  auto merge_status = pt::table_merge(table, table);

  auto get_status = table.get(hash_str_exp, total_count);

  ASSERT_THAT(result.first, IsTrue());
  ASSERT_THAT(result.second, Eq(hash_str_exp));
  ASSERT_THAT(merge_status, IsTrue());
  ASSERT_THAT(total_count, Eq(2*count));
  ASSERT_THAT(get_status, IsTrue());
}

TEST(table_arithmetic_integration, merge_different_tables) {
  pt::ram_storage base_storage {};
  pt::table base_table {base_storage};
  pt::ram_storage merge_storage {};
  pt::table merge_table {merge_storage};

  size_t data_size = 1024;
  auto base_data = test::create_data(data_size);
  auto base_hash_exp = pt::hash(base_data, pt::hash_type::xxhash64);
  auto merge_data = test::create_data(data_size + 1);
  auto merge_hash_exp = pt::hash(merge_data, pt::hash_type::xxhash64);
  double count = 1000;
  std::vector<double> freq_exp;
  freq_exp.push_back(2*count);
  freq_exp.push_back(count);

  base_table.put(base_data, count);
  merge_table.put(merge_data, 2*count);

  auto status = pt::table_merge(base_table, merge_table);
  auto freq = base_table.frequencies();

  ASSERT_THAT(status, IsTrue());
  ASSERT_THAT(freq, Eq(freq_exp));
}

}
#include "pt/helper/create.hpp"
#include "pt/storage/hash.hpp"
#include "pt/table/table.hpp"
#include "pt/helper/test_double/storage/mock_storage.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <tuple>

using ::testing::AtLeast;
using ::testing::Eq;
using ::testing::FloatNear;
using ::testing::IsFalse;
using ::testing::IsTrue;
using ::testing::Return;
using ::testing::ReturnNew;
using ::testing::UnorderedElementsAre;

TEST(table, create) {
  test::mock_storage mock_storage {};

  pt::table table {mock_storage};

  ASSERT_NE(&table, nullptr);
}


TEST(ram_storage, create_with_invalid_config) {
  auto config_invalid_hash = test::create_config("sha5");
  pt::config config_no_pdf_entries {"config/default/test.json"};
  nlohmann::json json {};
  json["hash_type"] = pt::hash_type::xxhash64;
  json["store_data"] = true;
  config_no_pdf_entries.load(json);

  ASSERT_ANY_THROW(pt::ram_storage ram_storage {config_invalid_hash});
  ASSERT_ANY_THROW(pt::ram_storage ram_storage {config_no_pdf_entries});
}

TEST(table, empty_size) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};

  EXPECT_CALL(mock_storage, size())
    .WillOnce(Return(0));

  ASSERT_TRUE(table.size() == 0);
}

TEST(table, remove) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::string hash_string = "dummy_hash_string";
  double count = 10;

  EXPECT_CALL(mock_storage, remove(hash_string, count))
    .WillOnce(Return(true));
  ASSERT_THAT(table.remove(hash_string, count), IsTrue());
}

TEST(table, put_empty_data) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::vector<uint8_t> data;
  auto result_exp = std::pair {false, std::string {}};
  double count = 1;

  EXPECT_CALL(mock_storage, put(data, count))
    .WillOnce(Return(result_exp));
  EXPECT_CALL(mock_storage, size())
    .WillOnce(Return(0));

  auto result = table.put(data);
  ASSERT_FALSE(result.first);
  ASSERT_TRUE(table.size() == 0);
}

TEST(table, put_one_byte_data_check_size) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::vector<uint8_t> data;
  data.push_back(1);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  auto result_exp = std::pair {true, hash_str_exp};
  double count = 1;

  EXPECT_CALL(mock_storage, put(data, count))
    .WillOnce(Return(result_exp));
  EXPECT_CALL(mock_storage, size())
    .WillOnce(Return(1));

  auto result = table.put(data);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);
  ASSERT_EQ(table.size(), 1);
}

TEST(table, put_1KB_data_1KB_times_and_check_data_size) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  auto result_exp = std::pair {true, hash_str_exp};
  double count_exp = 1000;
  double count = 0;

  EXPECT_CALL(mock_storage, put(data, count_exp))
    .WillOnce(Return(result_exp));
  EXPECT_CALL(mock_storage, size())
    .WillOnce(Return(1));
  mock_storage.put(hash_str_exp, count_exp);

  auto result = table.put(data, count_exp);
  auto status = table.get(hash_str_exp, count);

  ASSERT_THAT(result.first, IsTrue());
  ASSERT_THAT(result.second, Eq(hash_str_exp));
  ASSERT_THAT(count, Eq(count_exp));
  ASSERT_THAT(table.size(), Eq(1));
  ASSERT_THAT(status, IsTrue());
}

TEST(table, keys_of_nonempty_storage) {
  auto freq_map = test::create_freq_map();
  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};

  std::vector<std::string> keys_exp;
  keys_exp.push_back("ef46db3751d8e997");
  keys_exp.push_back("ef46db3751d8e998");
  keys_exp.push_back("ef46db3751d8e999");

  auto keys = table.keys(); 

  ASSERT_EQ(keys, keys_exp);
}

TEST(table, get_frequency_existing_element) {
  auto freq_map = test::create_freq_map();
  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};
  double frequency5 = 0;
  double frequency7 = 0;
  double frequency9 = 0;

  auto status5 = table.get("ef46db3751d8e995", frequency5);
  auto status7 = table.get("ef46db3751d8e997", frequency7);
  auto status9 = table.get("ef46db3751d8e999", frequency9);

  ASSERT_FALSE(status5);
  ASSERT_TRUE(status7);
  ASSERT_TRUE(status9);
  ASSERT_EQ(frequency7, 7);
  ASSERT_EQ(frequency9, 9);
}

TEST(table, get_data_existing_element) {
  std::map<std::string, double> freq_map;
  freq_map.insert({"ef46db3751d8e997", 7});

  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};
  std::vector<uint8_t> data_exp;
  data_exp.push_back(1);
  std::vector<uint8_t> data;

  auto status5 = table.get("ef46db3751d8e995", data);
  auto status7 = table.get("ef46db3751d8e997", data);

  ASSERT_FALSE(status5);
  ASSERT_TRUE(status7);
  ASSERT_EQ(data, data_exp);
}

TEST(table, iterator_of_non_empty_storage) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::string hash_str1 = "ef46db3751d8e997";
  std::string hash_str2 = "ef46db3751d8e998";
 
  EXPECT_CALL(mock_storage, begin())
    .WillOnce(Return());
  EXPECT_CALL(mock_storage, has_next())
    .Times(3)
    .WillOnce(Return(true))
    .WillOnce(Return(true))
    .WillRepeatedly(Return(false));
  EXPECT_CALL(mock_storage, next())
    .WillOnce(Return(hash_str1))
    .WillOnce(Return(hash_str2));

  table.begin();
  ASSERT_TRUE(table.has_next());
  ASSERT_EQ(table.next(), hash_str1);
  ASSERT_TRUE(table.has_next());
  ASSERT_EQ(table.next(), hash_str2);
  ASSERT_FALSE(table.has_next());
}

TEST(table, empty_frequencies) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::vector<double> freq_exp;

  auto freq = table.frequencies();

  ASSERT_EQ(freq, freq_exp);
}

TEST(table, non_empty_frequencies) {
  auto freq_map = test::create_freq_map();
  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};
  std::vector<double> freq_exp;
  freq_exp.push_back(9);
  freq_exp.push_back(8);
  freq_exp.push_back(7);

  auto freq = table.frequencies();

  ASSERT_THAT(freq, Eq(freq_exp));
}

TEST(table, non_empty_original_pdf) {
  auto freq_map = test::create_freq_map();
  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};

  auto pdf = table.original_pdf();

  ASSERT_THAT(pdf.size(), Eq(3));
  ASSERT_THAT(pdf[0], FloatNear(0.291, 0.05));
  ASSERT_THAT(pdf[1], FloatNear(0.333, 0.05));
  ASSERT_THAT(pdf[2], FloatNear(0.375, 0.05));
}

TEST(table, empty_pdf) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};

  auto pdf = table.pdf();

  ASSERT_THAT(pdf.size(), 0);
}

TEST(table, non_empty_pdf) {
  auto freq_map = test::create_freq_map();
  test::mock_storage mock_storage {freq_map};
  pt::table table {mock_storage};

  auto pdf = table.pdf();

  ASSERT_THAT(pdf.size(), Eq(3));
  ASSERT_THAT(pdf[0], FloatNear(0.375, 0.05));
  ASSERT_THAT(pdf[1], FloatNear(0.3333, 0.05));
  ASSERT_THAT(pdf[2], FloatNear(0.2917, 0.05));
}

TEST(table, increment_frequency) {
  test::mock_storage mock_storage {};
  pt::table table {mock_storage};
  std::string hash_string = "dummy_hash_string";
  double count = 0;
  double count_exp = 10;

  table.put(hash_string, count_exp);
  ASSERT_THAT(mock_storage.get(hash_string, count), IsTrue());
  ASSERT_THAT(count, Eq(count_exp));
}

#include "pt/helper/create.hpp"
#include "pt/storage/ram_storage.hpp"

#include<gmock/gmock.h>
#include <gtest/gtest.h>

#include <cmath>

using ::testing::Eq;
using ::testing::IsFalse;
using ::testing::IsTrue;

TEST(ram_storage, create_with_default_arguments) {
  pt::ram_storage ram_storage {};

  ASSERT_NE(&ram_storage, nullptr);
}

TEST(ram_storage, create) {
  pt::config config {"config/default/test.json"};

  pt::ram_storage ram_storage {config};

  ASSERT_NE(&ram_storage, nullptr);
}

TEST(ram_storage, create_with_invalid_hash_in_config) {
  auto config = test::create_config("sha5");

  ASSERT_ANY_THROW(pt::ram_storage ram_storage {config});
}

TEST(ram_storage, create_with_no_store_data_in_config) {
  pt::config config {"config/default/test.json"};
  nlohmann::json json {};
  json["hash_type"] = "xxhash64";
  config.load(json);

  ASSERT_ANY_THROW(pt::ram_storage ram_storage {config});
}

TEST(ram_storage, empty_size) {
  pt::ram_storage ram_storage {};

  ASSERT_TRUE(ram_storage.size() == 0);
}

TEST(ram_storage, put_empty_data) {
  pt::ram_storage ram_storage {};
  std::vector<uint8_t> data;

  auto result = ram_storage.put(data);
  ASSERT_FALSE(result.first);
  ASSERT_TRUE(ram_storage.size() == 0);
}

TEST(ram_storage, put_one_byte_data_check_size) {
  std::vector<uint8_t> data;
  data.push_back(1);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  auto ram_storage = test::create_ram_storage("xxhash64");

  auto result = ram_storage.put(data);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_same_one_byte_data_twice_and_check_size) {
  std::vector<uint8_t> data;
  data.push_back(1);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  auto ram_storage = test::create_ram_storage("xxhash64");

  auto result = ram_storage.put(data);
  auto size = ram_storage.size();
  auto result2 = ram_storage.put(data);
  auto size2 = ram_storage.size();

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);
  ASSERT_EQ(size, 1);

  ASSERT_TRUE(result2.first);
  ASSERT_EQ(result2.second, hash_str_exp);
  ASSERT_EQ(size2, 1);
}

TEST(ram_storage, put_1MB_data_twice_and_check_size) {
  pt::ram_storage ram_storage {};

  size_t data_size = std::pow(2,24);
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  double count = 0;
  double count_exp = 2;

  auto put_result = ram_storage.put(data, count_exp);
  auto get_status = ram_storage.get(hash_str_exp, count);

  ASSERT_TRUE(put_result.first);
  ASSERT_EQ(put_result.second, hash_str_exp);
  ASSERT_EQ(ram_storage.size(), 1);
  ASSERT_THAT(get_status, IsTrue());
}


TEST(ram_storage, put_fresh_hash_and_check_size) {
  pt::ram_storage ram_storage {};

  size_t data_size = std::pow(2,24);
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  double count = 0;
  double count_exp = 100;

  auto put_status = ram_storage.put(hash_str_exp, count_exp);
  auto get_status = ram_storage.get(hash_str_exp, count);

  ASSERT_THAT(put_status, IsTrue());
  ASSERT_THAT(get_status, IsTrue());
  ASSERT_THAT(count, Eq(count_exp));
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_known_hash_and_check_size) {
  pt::ram_storage ram_storage {};

  size_t data_size = std::pow(2,24);
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  double count = 0;
  double count_exp = 100;

  ram_storage.put(hash_str_exp, count_exp);
  auto put_status = ram_storage.put(hash_str_exp, count_exp);
  auto get_status = ram_storage.get(hash_str_exp, count);

  ASSERT_THAT(put_status, IsTrue());
  ASSERT_THAT(get_status, IsTrue());
  ASSERT_THAT(count, Eq(2*count_exp));
}

TEST(ram_storage, get_multiple_count_for_one_block) {
  pt::ram_storage ram_storage {};

  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  std::pair<bool, std::string> result;
    double count = 0;
    double count_exp = 1024;

  for (size_t i = 0; i < data_size; i++) {
    result = ram_storage.put(data);
    ASSERT_TRUE(result.first);
    ASSERT_EQ(result.second, hash_str_exp);
  }

  auto get_status = ram_storage.get(hash_str_exp, count);

  ASSERT_EQ(ram_storage.size(), 1);
  ASSERT_THAT(get_status, IsTrue());
  ASSERT_THAT(count, Eq(count_exp));
}

TEST(ram_storage, keys_of_empty_storage) {
  pt::ram_storage ram_storage {};

  auto keys = ram_storage.keys(); 
  ASSERT_TRUE(keys.size() == 0);
}

TEST(ram_storage, keys_of_nonempty_storage) {
  pt::ram_storage ram_storage {};

  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);

  ram_storage.put(data);

  auto keys = ram_storage.keys(); 
  ASSERT_TRUE(keys.size() == 1);
  ASSERT_EQ(keys[0], hash_str_exp);
}

TEST(ram_storage, get_frequency_non_existing_element) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str = pt::hash(data, htype);

  pt::ram_storage ram_storage {};
  double frequency_exp = 0;
  double frequency = 0;

  ASSERT_FALSE(ram_storage.get(hash_str, frequency));
  ASSERT_EQ(frequency, frequency_exp);
}

TEST(ram_storage, get_frequency_existing_element) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  double frequency_exp = 10;
  double frequency = 0;

  size_t data_size = 1024;
  auto data = test::create_data(data_size);
  auto hash_str = pt::hash(data, pt::hash_type::xxhash64);
  for (unsigned int i = 0; i < frequency_exp; i++) {
    ram_storage.put(data);
  }

  auto status = ram_storage.get(hash_str, frequency);

  ASSERT_TRUE(status);
  ASSERT_EQ(frequency, frequency_exp);
}

TEST(ram_storage, get_non_existing_data_send_empty_arg) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  std::vector<uint8_t> data, data_exp;

  auto data_temp = test::create_data(data_size);
  auto hash_str = pt::hash(data_temp, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, data));
  ASSERT_EQ(data, data_exp);
}

TEST(ram_storage, get_non_existing_data_send_non_empty_arg) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  std::vector<uint8_t> data_exp;

  auto data = test::create_data(data_size);
  auto hash_str = pt::hash(data, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, data));
}

TEST(ram_storage, get_existing_data_with_data_store_disabled) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  double frequency = 10;
  std::vector<uint8_t> data, data_exp;
  pt::ram_storage ram_storage {};

  data_exp = test::create_data(data_size);
  auto hash_str = pt::hash(data_exp, htype);

  for (unsigned int i = 0; i < frequency; i++) {
    ram_storage.put(data_exp);
  }
  
  ram_storage.get(hash_str, data);
  ASSERT_FALSE(ram_storage.get(hash_str, data));
}

TEST(ram_storage, get_existing_data_with_data_store_enabled) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hash_str = pt::hash(data_exp, pt::hash_type::xxhash64);

  ram_storage.put(data_exp);

  ASSERT_TRUE(ram_storage.get(hash_str, data));
  ASSERT_EQ(data, data_exp);
}

TEST(ram_storage, iterator_of_empty_storage) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  ASSERT_NO_THROW(ram_storage.begin());
  ASSERT_FALSE(ram_storage.has_next());
}

TEST(ram_storage, iterator_of_non_empty_storage) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hstring_exp = pt::hash(data_exp, pt::hash_type::xxhash64);

  ram_storage.put(data_exp);
  ram_storage.begin();
  auto has_next_status = ram_storage.has_next();
  auto hstring = ram_storage.next();

  ASSERT_TRUE(has_next_status);
  ASSERT_EQ(hstring, hstring_exp);
}
/*
TEST(ram_storage, increment_frequency_existing_element) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hstring = pt::hash(data_exp, pt::hash_type::xxhash64);
  ram_storage.put(data_exp);

  double frequency_exp = 10;
  double frequency = 9;
  auto inc_status = ram_storage.increment_frequency(hstring, frequency);
  frequency = 0;
  auto get_status = ram_storage.get(hstring, frequency);

  ASSERT_THAT(inc_status, IsTrue());
  ASSERT_THAT(get_status, IsTrue());
  ASSERT_THAT(frequency, Eq(frequency_exp));
}

TEST(ram_storage, increment_frequency_non_existing_element) {
  auto ram_storage = test::create_ram_storage("xxhash64");
   auto hstring = "dummy_hash_string";

  double frequency = 9;
  auto inc_status = ram_storage.increment_frequency(hstring, frequency);
  auto get_status = ram_storage.get(hstring, frequency);

  ASSERT_THAT(inc_status, IsFalse());
  ASSERT_THAT(get_status, IsFalse());
}

TEST(ram_storage, decrement_frequency_existing_element) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hstring = pt::hash(data_exp, pt::hash_type::xxhash64);
  ram_storage.put(data_exp);

  double frequency_exp = 10;
  double inc_frequency = 19;
  double dec_frequency = 10;
  ram_storage.increment_frequency(hstring, inc_frequency);
  auto dec_status = ram_storage.decrement_frequency(hstring, dec_frequency);
  double frequency = 0;
  ram_storage.get(hstring, frequency);

  ASSERT_THAT(dec_status, IsTrue());
  ASSERT_THAT(frequency, Eq(frequency_exp));
}

TEST(ram_storage, decrement_frequency_invalid_operation) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hstring = pt::hash(data_exp, pt::hash_type::xxhash64);
  ram_storage.put(data_exp);

  double dec_frequency = 10;
  auto negative_status = ram_storage.decrement_frequency(hstring, dec_frequency);

  auto dummy_hstring = "dummy_hash_string";
  auto unknown_status = ram_storage.decrement_frequency(dummy_hstring, dec_frequency);

  ASSERT_THAT(negative_status, IsFalse());
  ASSERT_THAT(unknown_status, IsFalse());
}
*/
TEST(ram_storage, remove_single) {
  auto ram_storage = test::create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = test::create_data(data_size);
  auto hstring = pt::hash(data_exp, pt::hash_type::xxhash64);
  ram_storage.put(data_exp);
  double frequency = 0;

  ASSERT_THAT(ram_storage.remove(hstring), IsTrue());
  ASSERT_THAT(ram_storage.get(hstring, frequency), IsFalse());
}

TEST(ram_storage, remove_multiple) {
  pt::ram_storage ram_storage {};

  size_t data_size = std::pow(2,24);
  auto data = test::create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  double count = 0;
  double count_exp = 1024;
  ram_storage.put(data, 2*count_exp);

  auto remove_status = ram_storage.remove(hash_str_exp, count_exp);
  ram_storage.get(hash_str_exp, count);

  ASSERT_THAT(remove_status, IsTrue());
  ASSERT_THAT(count, Eq(count_exp));
}

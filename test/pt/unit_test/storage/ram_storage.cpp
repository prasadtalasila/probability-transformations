#
#include "pt/storage/ram_storage.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <iostream>

std::vector<uint8_t> create_data(const size_t data_size);
pt::config create_config(std::string hash_type);
pt::ram_storage create_ram_storage(std::string hash_type);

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
  auto config = create_config("sha5");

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
  auto ram_storage = create_ram_storage("xxhash64");

  auto result = ram_storage.put(data);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_same_one_byte_data_twice_and_check_size) {
  std::vector<uint8_t> data;
  data.push_back(1);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  auto ram_storage = create_ram_storage("xxhash64");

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

TEST(ram_storage, put_1MB_chunk_twice_and_data_size) {
  pt::ram_storage ram_storage {};

  size_t data_size = std::pow(2,24);
  auto data = create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);

  auto result = ram_storage.put(data);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_1KB_chunk_1KB_times_and_data_size) {
  pt::ram_storage ram_storage {};

  size_t data_size = 1024;
  auto data = create_data(data_size);
  auto hash_str_exp = pt::hash(data, pt::hash_type::xxhash64);
  std::pair<bool, std::string> result;

  result = ram_storage.put(data);
  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, hash_str_exp);

  for (size_t i = 1; i < data_size; i++) {
    result = ram_storage.put(data);
    ASSERT_TRUE(result.first);
    ASSERT_EQ(result.second, hash_str_exp);
  }
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, keys_of_empty_storage) {
  pt::ram_storage ram_storage {};

  auto keys = ram_storage.keys(); 
  ASSERT_TRUE(keys.size() == 0);
}

TEST(ram_storage, keys_of_nonempty_storage) {
  pt::ram_storage ram_storage {};

  size_t data_size = 1024;
  auto data = create_data(data_size);

  ram_storage.put(data);

  auto keys = ram_storage.keys(); 
  ASSERT_TRUE(keys.size() == 1);
}

TEST(ram_storage, get_frequency_non_existing_element) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  auto data = create_data(data_size);
  auto hash_str = pt::hash(data, htype);

  pt::ram_storage ram_storage {};
  double frequency_exp = 0;
  double frequency = 0;

  ASSERT_FALSE(ram_storage.get(hash_str, frequency));
  ASSERT_EQ(frequency, frequency_exp);
}

TEST(ram_storage, get_frequency_existing_element) {
  auto ram_storage = create_ram_storage("xxhash64");
 
  double frequency_exp = 10;
  double frequency = 0;

  size_t data_size = 1024;
  auto data = create_data(data_size);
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

  auto data_temp = create_data(data_size);
  auto hash_str = pt::hash(data_temp, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, data));
  ASSERT_EQ(data, data_exp);
}

TEST(ram_storage, get_non_existing_data_send_non_empty_arg) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  std::vector<uint8_t> data_exp;

  auto data = create_data(data_size);
  auto hash_str = pt::hash(data, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, data));
}

TEST(ram_storage, get_existing_data_with_chunk_store_disabled) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t data_size = 1024;
  double frequency = 10;
  std::vector<uint8_t> data, data_exp;
  pt::ram_storage ram_storage {};

  data_exp = create_data(data_size);
  auto hash_str = pt::hash(data_exp, htype);

  for (unsigned int i = 0; i < frequency; i++) {
    ram_storage.put(data_exp);
  }
  
  ram_storage.get(hash_str, data);
  ASSERT_FALSE(ram_storage.get(hash_str, data));
}

TEST(ram_storage, get_existing_data_with_data_store_enabled) {
  auto ram_storage = create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = create_data(data_size);
  auto hash_str = pt::hash(data_exp, pt::hash_type::xxhash64);

  ram_storage.put(data_exp);

  ASSERT_TRUE(ram_storage.get(hash_str, data));
  ASSERT_EQ(data, data_exp);
}

TEST(ram_storage, remove_exception) {
  pt::ram_storage ram_storage {};

  ASSERT_ANY_THROW(ram_storage.remove(std::string {}));
}

TEST(ram_storage, iterator_of_empty_storage) {
  auto ram_storage = create_ram_storage("xxhash64");
 
  ASSERT_NO_THROW(ram_storage.begin());
  ASSERT_FALSE(ram_storage.has_next());
}

TEST(ram_storage, iterator_of_non_empty_storage) {
  auto ram_storage = create_ram_storage("xxhash64");
 
  std::vector<uint8_t> data;
  size_t data_size = 1024;
  auto data_exp = create_data(data_size);
  auto hstring_exp = pt::hash(data_exp, pt::hash_type::xxhash64);

  ram_storage.put(data_exp);
  ram_storage.begin();
  auto has_next_status = ram_storage.has_next();
  auto hstring = ram_storage.next();

  ASSERT_TRUE(has_next_status);
  ASSERT_EQ(hstring, hstring_exp);
}

std::vector<uint8_t> create_data(const size_t data_size) {
  std::vector<uint8_t> data;
  uint8_t element = 0;
  for (size_t i = 0; i < data_size; i++) {
    data.push_back(element++);
  }
  return data;
}
pt::config create_config(std::string hash_type) {
  pt::config config {"config/default/test.json"};
  nlohmann::json json {};
  json["hash_type"] = hash_type;
  json["store_data"] = true;
  config.load(json);

  return config;
}

pt::ram_storage create_ram_storage(std::string hash_type) {
  pt::config config = create_config(hash_type);
  pt::ram_storage ram_storage {config};

  return ram_storage;
}

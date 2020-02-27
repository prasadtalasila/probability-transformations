#include "pt/storage/hash.hpp"

#include <gtest/gtest.h>

/*
Ref: some of the tests have been derived from the source of xxhash
available at
https://raw.githubusercontent.com/easyaspi314/xxhash-clean/master/xxhash64-ref.c
*/

TEST(hash, hex_string_element) {
  uint64_t hash = 0xEF46DB3751D8E999ULL;

  ASSERT_TRUE( pt::hex_string(hash) == "ef46db3751d8e999");
}

TEST(hash, hex_string_vector) {
  std::vector<uint64_t> hash_vector;
  hash_vector.push_back(0xEF46DB3751D8E999ULL);
  hash_vector.push_back(0xAC75FDA2929B17EFULL);
  hash_vector.push_back(0x4FCE394CC88952D8ULL);
  hash_vector.push_back(0x739840CB819FA723ULL);

  std::string str_exp {"ef46db3751d8e999"};
  str_exp.append("ac75fda2929b17ef");
  str_exp.append("4fce394cc88952d8");
  str_exp.append("739840cb819fa723");

  ASSERT_TRUE( pt::hex_string(hash_vector) == str_exp);
}

TEST(hash, empty_vector_xxhash) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  std::vector<uint8_t> uint8_data;

  auto hash_str = pt::hash(uint8_data, htype);

  ASSERT_TRUE(hash_str == "ef46db3751d8e999");
}

TEST(hash, small_vector_xxhash) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  std::vector<uint8_t> uint8_data;
  uint8_data.push_back(1);

  auto hash_str = pt::hash(uint8_data, htype);

  ASSERT_TRUE(hash_str == "8a4127811b21e730");
}

TEST(hash, 1KB_vector_xxhash) {
  size_t data_size = 1024;
  pt::hash_type htype = pt::hash_type::xxhash64;
  std::vector<uint8_t> uint8_data;

  uint8_t element = 0;
  for (size_t i = 0; i < data_size; i++) {
    uint8_data.push_back(element++);
  }

  auto hash_str = pt::hash(uint8_data, htype);
  ASSERT_TRUE(hash_str == "6f3914f18fe4df57");
}

TEST(hash, unimplemented_hash) {
  size_t data_size = 1024;
  pt::hash_type htype = pt::hash_type::sha1;
  std::vector<uint8_t> uint8_data;

  uint8_t element = 0;
  for (size_t i = 0; i < data_size; i++) {
    uint8_data.push_back(element++);
  }

  auto hash_str = pt::hash(uint8_data, htype);

  ASSERT_TRUE(hash_str == "");
}

TEST(string_to_hash, valid_hash_string) {
  std::string hash_type_str = "sha1";
  pt::hash_type hash_type_exp = pt::hash_type::sha1;

  auto hash_type = pt::string_to_hash(hash_type_str);

  ASSERT_EQ(hash_type, hash_type_exp);
}

TEST(string_to_hash, invalid_hash_string) {
  std::string hash_type_str = "sha5";

  ASSERT_ANY_THROW(pt::string_to_hash(hash_type_str));
}
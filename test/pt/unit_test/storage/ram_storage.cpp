#include "pt/storage/hash.hpp"
#include "pt/storage/ram_storage.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <iostream>

std::vector<uint8_t> create_chunk(const size_t chunk_size);

TEST(ram_storage, create_with_default_arguments) {
  pt::ram_storage ram_storage {};

  ASSERT_NE(&ram_storage, nullptr);
}

TEST(ram_storage, create) {
  pt::hash_type hash_type = pt::hash_type::xxhash64;
  bool store_chunks = false;

  pt::ram_storage ram_storage {hash_type, store_chunks};

  ASSERT_NE(&ram_storage, nullptr);
}

TEST(ram_storage, empty_size) {
  pt::ram_storage ram_storage {};

  ASSERT_TRUE(ram_storage.size() == 0);
}

TEST(ram_storage, put_empty_chunk) {
  pt::ram_storage ram_storage {};
  std::vector<uint8_t> chunk;

  ASSERT_FALSE(ram_storage.put(chunk));
  ASSERT_TRUE(ram_storage.size() == 0);
}

TEST(ram_storage, put_one_byte_chunk_check_size) {
  pt::ram_storage ram_storage {};
  std::vector<uint8_t> chunk;
  chunk.push_back(1);

  ASSERT_TRUE(ram_storage.put(chunk));
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_same_one_byte_chunk_twice_and_check_size) {
  pt::ram_storage ram_storage {};
  std::vector<uint8_t> chunk;
  chunk.push_back(1);

  ASSERT_TRUE(ram_storage.put(chunk));
  ASSERT_FALSE(ram_storage.put(chunk));
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_1MB_chunk_twice_and_check_size) {
  pt::ram_storage ram_storage {};

  size_t chunk_size = std::pow(2,24);
  auto chunk = create_chunk(chunk_size);

  ASSERT_TRUE(ram_storage.put(chunk));
  ASSERT_FALSE(ram_storage.put(chunk));
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, put_1KB_chunk_1KB_times_and_check_size) {
  pt::ram_storage ram_storage {};

  size_t chunk_size = 1024;
  auto chunk = create_chunk(chunk_size);

  ASSERT_TRUE(ram_storage.put(chunk));
  for (size_t i = 1; i < chunk_size; i++) {
    ASSERT_FALSE(ram_storage.put(chunk));
  }
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, store_1KB_chunk) {
  pt::ram_storage ram_storage {};

  size_t chunk_size = 1024;
  auto chunk = create_chunk(chunk_size);

  ASSERT_TRUE(ram_storage.put(chunk));
  ASSERT_EQ(ram_storage.size(), 1);
}

TEST(ram_storage, get_frequency_non_existing_element) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t chunk_size = 1024;
  auto chunk = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk, htype);

  pt::ram_storage ram_storage {};
  double frequency_exp = 0;
  double frequency = 0;

  ASSERT_FALSE(ram_storage.get(hash_str, frequency));
  ASSERT_EQ(frequency, frequency_exp);
}

TEST(ram_storage, get_frequency_existing_element) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t chunk_size = 1024;
  auto chunk = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk, htype);

  bool store_chunks = true;
  pt::ram_storage ram_storage {htype, store_chunks};
  double frequency_exp = 10;
  double frequency = 0;
 
  for (unsigned int i = 0; i < frequency_exp; i++) {
    ram_storage.put(chunk);
    ram_storage.get(hash_str, frequency);
  }
  auto status = ram_storage.get(hash_str, frequency);
  ASSERT_TRUE(status);
  ASSERT_EQ(frequency, frequency_exp);
}

TEST(ram_storage, get_non_existing_chunk_send_empty_arg) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t chunk_size = 1024;
  std::vector<uint8_t> chunk, chunk_exp;

  auto chunk_temp = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk_temp, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, chunk));
  ASSERT_EQ(chunk, chunk_exp);
}

TEST(ram_storage, get_non_existing_chunk_send_non_empty_arg) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t chunk_size = 1024;
  std::vector<uint8_t> chunk_exp;

  auto chunk = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk, htype);

  pt::ram_storage ram_storage {};
  
  ASSERT_FALSE(ram_storage.get(hash_str, chunk));
}

TEST(ram_storage, get_existing_chunk_with_chunk_store_disabled) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  size_t chunk_size = 1024;
  double frequency = 10;
  std::vector<uint8_t> chunk, chunk_exp;
  pt::ram_storage ram_storage {};

  chunk_exp = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk_exp, htype);

  for (unsigned int i = 0; i < frequency; i++) {
    ram_storage.put(chunk_exp);
  }
  
  ram_storage.get(hash_str, chunk);
  ASSERT_FALSE(ram_storage.get(hash_str, chunk));
}

TEST(ram_storage, get_existing_chunk_with_chunk_store_enabled) {
  pt::hash_type htype = pt::hash_type::xxhash64;
  bool store_chunks = true;
  pt::ram_storage ram_storage {pt::hash_type::xxhash64, store_chunks};
  std::vector<uint8_t> chunk;

  size_t chunk_size = 1024;
  auto chunk_exp = create_chunk(chunk_size);
  auto hash_str = pt::hash(chunk_exp, htype);

  ram_storage.put(chunk_exp);

  ASSERT_TRUE(ram_storage.get(hash_str, chunk));
  ASSERT_EQ(chunk, chunk_exp);
}

TEST(ram_storage, remove_exception) {
  pt::ram_storage ram_storage {};

  ASSERT_ANY_THROW(ram_storage.remove(std::string {}));
}

std::vector<uint8_t> create_chunk(const size_t chunk_size) {
  std::vector<uint8_t> chunk;
  uint8_t element = 0;
  for (size_t i = 0; i < chunk_size; i++) {
    chunk.push_back(element++);
  }
  return chunk;
}

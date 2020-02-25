#include "pt/storage/hash.hpp"
#include "include/json.hpp"

#include <gtest/gtest.h>

#include <fstream>
#include <iostream>
#include <map>
#include <tuple>

TEST(nlohmann_json, create) {
  nlohmann::json json;

  ASSERT_NE(&json, nullptr);
}

TEST(nlohmann_json, read_config) {
  std::ifstream infile("test/include/data/config.json");
  nlohmann::json json;
  infile >> json;
  pt::hash_type htype_exp = pt::hash_type::xxhash64;

  auto htype_str = json["hash_type"].get<std::string>();
  auto element = pt::string_to_hash_type_map.find(htype_str);
  pt::hash_type htype = element->second;

  ASSERT_TRUE(htype == htype_exp);
}

#include "pt/config.hpp"

#include <gtest/gtest.h>

TEST(config, create_with_config_file) {
  std::string config_file = "config/default/test.json";

  pt::config config {config_file};

  ASSERT_NE(&config, nullptr);
}

TEST(config, create_with_default_config_file) {
  pt::config config {};

  ASSERT_NE(&config, nullptr);
}

TEST(config, get_existing_parameter) {
  pt::config config {};
  std::string param_name = "hash_type";
  std::string htype_str_exp = "xxhash64";

  auto result = config.get<std::string>(param_name);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, htype_str_exp);
}

TEST(config, get_non_existing_parameter) {
  pt::config config {};
  std::string param_name = "no_parameter";
  
  auto result = config.get<std::string>(param_name);

  ASSERT_FALSE(result.first);
}
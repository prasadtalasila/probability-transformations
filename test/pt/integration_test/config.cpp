#include "pt/config.hpp"

#include <gtest/gtest.h>

TEST(config, create_with_config_file) {
  std::string config_file = "config/default/test.json";

  pt::config config {config_file};

  ASSERT_NE(&config, nullptr);
}

TEST(config, create_with_default_config_file) {
  pt::config config {"test/pt/integration_test/data/config.json"};

  ASSERT_NE(&config, nullptr);
}

TEST(config, get_existing_parameter_string_type) {
  pt::config config {"test/pt/integration_test/data/config.json"};
  std::string param_name = "hash_type";
  std::string htype_str_exp = "xxhash64";

  auto result = config.get<std::string>(param_name);

  ASSERT_TRUE(result.first);
  ASSERT_EQ(result.second, htype_str_exp);
}

TEST(config, get_existing_parameter_bool_type) {
  pt::config config {"test/pt/integration_test/data/config.json"};
  std::string param_name = "store_data";

  auto result = config.get<bool>(param_name);

  ASSERT_TRUE(result.first);
  ASSERT_TRUE(result.second);
}

TEST(config, get_non_existing_parameter) {
  pt::config config {"test/pt/integration_test/data/config.json"};
  std::string param_name = "no_parameter";
  
  auto result = config.get<std::string>(param_name);

  ASSERT_FALSE(result.first);
}

TEST(config, load_empty_json_config) {
  pt::config config {"test/pt/integration_test/data/config.json"};
  
  ASSERT_NO_THROW(config.load(nlohmann::json {}));
}

TEST(config, fetch_after_loading_empty_json_config) {
  pt::config config {};
  config.load(nlohmann::json {});

  auto result = config.get<std::string>("hash_type");
  
  ASSERT_FALSE(result.first);
}

TEST(config, fetch_known_parameter_after_json_config) {
  pt::config config {};
  nlohmann::json json {};
  std::string hash_type_exp = "xxhash64";
  json["hash_type"] = hash_type_exp;
  config.load(json);

  auto result = config.get<std::string>("hash_type");
  ASSERT_TRUE(result.first);
  ASSERT_TRUE(result.second == hash_type_exp);
}

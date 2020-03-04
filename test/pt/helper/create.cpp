#include "create.hpp"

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

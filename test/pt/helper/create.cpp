#include "create.hpp"

namespace test {
pt::config create_config(std::string hash_type) {
  pt::config config {"config/default/test.json"};
  nlohmann::json json {};
  json["hash_type"] = hash_type;
  json["store_data"] = true;
  config.load(json);

  return config;
}

std::vector<uint8_t> create_data(const size_t data_size) {
  std::vector<uint8_t> data;
  uint8_t element = 0;
  for (size_t i = 0; i < data_size; i++) {
    data.push_back(element++);
  }
  return data;
}

std::map<std::string, double> create_freq_map() {
  std::map<std::string, double> freq_map;
  freq_map.insert({"ef46db3751d8e997", 7});
  freq_map.insert({"ef46db3751d8e998", 8});
  freq_map.insert({"ef46db3751d8e999", 9});
  return freq_map;
}

pt::ram_storage create_ram_storage(std::string hash_type) {
  pt::config config = create_config(hash_type);
  pt::ram_storage ram_storage {config};

  return ram_storage;
}
}

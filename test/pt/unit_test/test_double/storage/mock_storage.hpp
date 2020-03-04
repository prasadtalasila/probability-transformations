#ifndef TEST_PT_MOCK_STORAGE_H_
#define TEST_PT_MOCK_STORAGE_H_

#include "pt/storage/storage_if.hpp"

#include <gmock/gmock.h>

#include <tuple>

namespace test {
  class mock_storage : public pt::storage_if {
    public:
      mock_storage(std::map<std::string, double> freq_map);
      mock_storage() { };
      ~mock_storage() { };
      MOCK_METHOD((std::pair<bool, std::string>), put, (std::vector<uint8_t>& data), (override));
      MOCK_METHOD(double, size, (), (override));
      MOCK_METHOD(void, begin, (), (override));
      MOCK_METHOD(bool, has_next, (), (override));
      MOCK_METHOD(std::string, next, (), (override));
      bool remove(std::string hash_string) override;
      std::vector<std::string> keys() override;
      bool get(std::string hash_string, double& frequency) override;
      bool get(std::string hash_string, std::vector<uint8_t>& data) override;

    private:
      std::map<std::string, double> m_freq_map;
  };

mock_storage::mock_storage(std::map<std::string, double> freq_map) : 
m_freq_map(freq_map) { };

bool mock_storage::remove([[maybe_unused]] std::string hash_string) {
  throw "unimplemented pt::ram_storage.remove() method.";
}

std::vector<std::string> mock_storage::keys() {
  std::vector<std::string> keys;
  for (auto itr = m_freq_map.begin(); itr != m_freq_map.end(); itr++) {
    keys.push_back(itr->first);
  }
  return keys;
}

bool mock_storage::get(std::string hash_string, double& frequency) {
  bool status = false;
  auto itr = m_freq_map.find(hash_string);
  if (itr != m_freq_map.end()) {
    status = true;
    frequency = itr->second;
  }
  return status;
}

bool mock_storage::get(std::string hash_string, std::vector<uint8_t>& data) {
  bool status = false;
  std::vector<uint8_t> dummy_data;
  dummy_data.push_back(1);

  auto itr = m_freq_map.find(hash_string);
  if (itr != m_freq_map.end()) {
    status = true;
    data = dummy_data;
  }
  return status;
}

}

#endif
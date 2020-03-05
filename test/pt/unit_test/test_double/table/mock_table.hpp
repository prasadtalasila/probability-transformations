#ifndef TEST_PT_MOCK_TABLE_H_
#define TEST_PT_MOCK_TABLE_H_

#include "pt/table/table_if.hpp"

#include<gmock/gmock.h>

namespace test {
  class mock_table : public pt::table_if {
    public:
      mock_table(std::map<std::string, double> freq_map);
      MOCK_METHOD(void, begin, (), (override));
      MOCK_METHOD(bool, has_next, (), (override));
      MOCK_METHOD(std::string, next, (), (override));
      MOCK_METHOD(bool, get, (std::string hash_string, 
        std::vector<uint8_t>& data), (override));
      MOCK_METHOD((std::pair<bool, std::string>), put, 
        (std::vector<uint8_t>& data), (override));
      MOCK_METHOD(bool, remove, (std::string hash_string), (override));
      MOCK_METHOD(double, size, (), (override));
      MOCK_METHOD(std::vector<float>, pdf, (), (override));
      MOCK_METHOD(std::vector<float>, original_pdf, (), (override));
      std::vector<double> frequencies() override;
      std::vector<std::string> keys() override;
      bool get(std::string hash_string, double& frequency) override;

    private:
      std::map<std::string, double> m_freq_map;
  };

mock_table::mock_table(std::map<std::string, double> freq_map) : 
m_freq_map(freq_map) { };

std::vector<double> mock_table::frequencies() {
  std::vector<double> freq_vec;
  for (auto itr = m_freq_map.begin(); itr != m_freq_map.end(); itr++) {
    freq_vec.push_back(itr->second);
  }
  return freq_vec;
}

std::vector<std::string> mock_table::keys() {
  std::vector<std::string> keys;
  for (auto itr = m_freq_map.begin(); itr != m_freq_map.end(); itr++) {
    keys.push_back(itr->first);
  }
  return keys;
}

bool mock_table::get(std::string hash_string, double& frequency) {
  bool status = false;
  auto itr = m_freq_map.find(hash_string);
  if (itr != m_freq_map.end()) {
    status = true;
    frequency = itr->second;
  }
  return status;
}

}

#endif
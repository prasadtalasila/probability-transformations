#include "mock_storage.hpp"

namespace test {

mock_storage::mock_storage(std::map<std::string, double> freq_map) : 
m_freq_map(freq_map) { };

bool mock_storage::put(std::string hash_string, double count) {
  auto itr = m_freq_map.find(hash_string);
  if (itr != m_freq_map.end()) {
    itr->second = itr->second + count;
  } else {
    m_freq_map.insert({hash_string, count});
  }
  return true;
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

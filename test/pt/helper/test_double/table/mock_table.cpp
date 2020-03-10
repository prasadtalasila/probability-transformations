#include "mock_table.hpp"

namespace test {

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

bool mock_table::put(std::string hash_string, double count) {
  auto status = false;
  auto itr = m_freq_map.find(hash_string);
  if (itr != m_freq_map.end()) {
    itr->second = itr->second + count;
    status = true;
  } else {
    std::tie(std::ignore, status) = m_freq_map.insert({hash_string, count});
  }
  return status;
}


}

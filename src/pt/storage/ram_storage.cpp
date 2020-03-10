#include "pt/iterator_if.hpp"
#include "ram_storage.hpp"

#include <cassert>
#include <functional>
#include <string>
#include <tuple>

namespace pt {

ram_storage::ram_storage(pt::config config_arg) {
  auto hash_config = config_arg.get<std::string>("hash_type");
  if (hash_config.first) {
    m_hash_type = string_to_hash(hash_config.second);
  } else {
    throw "invalid config provided to constructor of ram_storage class.";
  }

  auto store_config = config_arg.get<bool>("store_data");
  if (store_config.first) {
    m_store_data = store_config.second;
  } else {
    throw "invalid config provided to constructor of ram_storage class.";
  }
}

bool ram_storage::get(std::string hash_string, double& frequency) {
  bool status = false;

  auto search = m_hstring_map.find(hash_string);
  if (search != m_hstring_map.end()) {
    frequency = search->second;
    status = true;
  }

  return status;
}

bool ram_storage::get(std::string hash_string, std::vector<uint8_t>& data) {
  bool status = false;

  auto search = m_data_map.find(hash_string);
  if (m_store_data && search != m_data_map.end()) {
    data = search->second;
    status = true;
  }

  return status;
}

std::vector<std::string> ram_storage::keys() {
  std::vector<std::string> keys;
  for(auto itr = m_hstring_map.begin(); itr != m_hstring_map.end(); itr++) {
    keys.push_back(itr->first);
  }
  return keys;
}

std::pair<bool, std::string> ram_storage::put(std::vector<uint8_t>& data, double count) {
  std::pair<bool, std::string> result;

  if (data.size() == 0) {
    result.first = false;
  } else {
    result = m_store_in_maps(data, count);
  }
  
  return result;
}

bool ram_storage::put(std::string hash_string, double count) {
  bool status = false;

  if (hash_string.size() != 0 && !m_store_data) {
    auto itr = m_hstring_map.find(hash_string);
    if (itr != m_hstring_map.end()) {
      itr->second = itr->second + count;
      status = true;
    } else {
      std::tie(std::ignore, status) =
        m_hstring_map.insert({hash_string, count});
    }
  }
  
  return status;
}

bool ram_storage::remove(std::string hash_string, double count) {
  bool status = false;

  auto search = m_hstring_map.find(hash_string);
  if (search != m_hstring_map.end()) {
    auto diff = search->second - count;
    if (diff > 0) {
      search->second = diff;
      status = true;
    }
    if (diff == 0) {
      auto h_itr = m_hstring_map.find(hash_string);
      m_hstring_map.erase(h_itr);

      if(m_store_data) {
        auto d_itr = m_data_map.find(hash_string);
        m_data_map.erase(d_itr);
      }
      status = true;
    }
  }
  return status;
}

double ram_storage::size() {
  return m_hstring_map.size();
}

bool ram_storage::blocks_stored() {
  return m_store_data;
}

std::pair<bool, std::string> 
  ram_storage::m_store_in_maps(std::vector<uint8_t>& data, double count) {
  bool str_status, data_status;

  auto hstring = pt::hash(data, m_hash_type);
  auto search = m_hstring_map.find(hstring);
  if (search == m_hstring_map.end()) {
    std::tie(std::ignore, str_status) =
      m_hstring_map.insert({hstring, count});

    if (m_store_data) {
      std::tie(std::ignore, data_status) =
        m_data_map.insert({hstring, data});
      assert(data_status == str_status &&
        "unrecoverable error in pt::ram_storage.put() method");
    }
  } else {
    search -> second = search -> second + count;
    str_status = true;
  }
  std::pair<bool, std::string> result {str_status, hstring};

  return result;
}

void ram_storage::begin() {
  m_itr = m_hstring_map.begin();
}

bool ram_storage::has_next() {
  return m_itr != m_hstring_map.end();
}

std::string ram_storage::next() {
  auto key = m_itr->first;
  m_itr++;
  return key;
}

}

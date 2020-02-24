#include "hash.hpp"
#include "ram_storage.hpp"

#include <cassert>
#include <functional>
#include <iostream>
#include <tuple>

namespace pt {
ram_storage::ram_storage(pt::hash_type hash_type, bool store_chunks) :
  m_hash_type(hash_type), m_store_chunks(store_chunks) { }

bool ram_storage::get(std::string hash_string, double& frequency) {
  bool status = false;

  auto search = m_hstring_map.find(hash_string);
  if (search != m_hstring_map.end()) {
    frequency = search->second;
    status = true;
  }

  return status;
}

bool ram_storage::get(std::string hash_string, 
  std::vector<uint8_t>& chunk) {
  bool status = false;

  auto search = m_chunk_map.find(hash_string);
  if (m_store_chunks && search != m_chunk_map.end()) {
    chunk = search->second;
    status = true;
  }

  return status;
}

bool ram_storage::put(std::vector<uint8_t>& chunk) {
  bool status;

  if (chunk.size() == 0) {
    status = false;
  } else {
    status = m_store_in_maps(chunk);
  }

  return status;
}

bool ram_storage::remove([[maybe_unused]] std::string hash_string) {
  throw "unimplemented pt::ram_storage.remove() method.";
}

double ram_storage::size() {
  return m_hstring_map.size();
}

bool ram_storage::m_store_in_maps(std::vector<uint8_t>& chunk) {
  bool str_status, chunk_status;

  unsigned int frequency = 1;
  auto hstring = pt::hash(chunk, m_hash_type);
  auto search = m_hstring_map.find(hstring);
  if (search == m_hstring_map.end()) {
    std::tie(std::ignore, str_status) =
      m_hstring_map.insert({hstring, frequency});

    if (m_store_chunks) {
      std::tie(std::ignore, chunk_status) =
        m_chunk_map.insert({hstring, chunk});
      assert(chunk_status == str_status &&
        "unrecoverable error in pt::ram_storage.put() method");
    }
  } else {
    frequency = search -> second;
    search -> second = ++frequency;
    str_status = false;
  }

  return str_status;
}
}

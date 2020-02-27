#include "hash.hpp"

#include <include/xxhash.hpp>

namespace {
  std::map<std::string, pt::hash_type> string_to_hash_type_map = 
  {
    {"xxhash64", pt::hash_type::xxhash64},
    {"sha1", pt::hash_type::sha1}
  };
}
namespace pt {

std::string hash(std::vector<uint8_t>& uint8_data, pt::hash_type htype) {
  std::string hash_str;

  switch (htype) {
    case hash_type::xxhash64:
      {
        uint64_t hresult;
        if (uint8_data.size() > 0) {
          hresult = XXH64(uint8_data.data(), uint8_data.size(), 0);
        } else {
          hresult = XXH64(NULL, 0, 0);
        }
        hash_str = hex_string(hresult);
      }
      break;

    default:
      //hash_str = "no hash";
      break;
  }
  return hash_str;
}

pt::hash_type string_to_hash(std::string hash_type_str) {
  pt::hash_type m_hash_type;
  auto htype_itr = string_to_hash_type_map.find(hash_type_str);
  if (htype_itr != string_to_hash_type_map.end()) {
    m_hash_type = htype_itr->second;
  } else {
    throw "invalid config provided to constructor ram_storage class.";
  }

  return m_hash_type;
}
}

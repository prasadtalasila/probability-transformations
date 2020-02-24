#include "hash.hpp"

#include <include/xxhash.hpp>

std::string pt::hash(std::vector<uint8_t>& uint8_data, pt::hash_type htype) {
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

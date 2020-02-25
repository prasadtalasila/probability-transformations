#ifndef PT_HASH_H
#define PT_HASH_H

#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace pt {

  //ref: https://github.com/AgileCloudLab/harpocrates/blob/master/src/harpocrates/hashing.hpp#L11
  enum hash_type { xxhash64, sha1 };

static std::map<std::string, pt::hash_type> string_to_hash_type_map = 
  {
    {"xxhash64", pt::hash_type::xxhash64},
    {"sha1", pt::hash_type::sha1}
  };

  std::string hash(std::vector<uint8_t>& uint8_data, pt::hash_type hash_type);

  template<typename T>
  std::string hex_string(std::vector<T>& vector) {
    std::ostringstream ss;
    ss << std::hex << std::setfill('0');
    for (auto t : vector) {
      ss << std::setw(2*sizeof(T)) << t;
    }
    return ss.str();
  }

  template<typename T>
  std::string hex_string(T& element) {
    std::ostringstream ss;
    ss << std::hex << std::setfill('0');
    ss << std::setw(2*sizeof(T)) << element;
    return ss.str();
  }
}

#endif

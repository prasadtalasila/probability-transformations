#ifndef TEST_PT_HELPER_H_
#define TEST_PT_HELPER_H_

#include "pt/config.hpp"
#include "pt/storage/ram_storage.hpp"

#include <cmath>
#include <string>
#include <vector>

namespace test {
pt::config create_config(std::string hash_type);
std::vector<uint8_t> create_data(const size_t data_size);
std::map<std::string, double> create_freq_map();
pt::ram_storage create_ram_storage(std::string hash_type);
}

#endif
#ifndef TEST_PT_HELPER_H_
#define TEST_PT_HELPER_H_

#include "pt/config.hpp"
#include "pt/storage/ram_storage.hpp"

#include <cmath>
#include <string>
#include <vector>

std::vector<uint8_t> create_data(const size_t data_size);
pt::config create_config(std::string hash_type);
pt::ram_storage create_ram_storage(std::string hash_type);

#endif
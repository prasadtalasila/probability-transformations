#ifndef TEST_PT_MOCK_STORAGE_H_
#define TEST_PT_MOCK_STORAGE_H_

#include "pt/storage/storage_if.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <tuple>

namespace test {
  class mock_storage : public pt::storage_if {
    public:
      mock_storage() { };
      ~mock_storage() { };
      MOCK_METHOD(bool, get, (std::string hash_string, double& frequency), (override));
      MOCK_METHOD(bool, get, (std::string hash_string, std::vector<uint8_t>& chunk), (override));
      MOCK_METHOD(std::vector<std::string>, keys, (), (override));
      MOCK_METHOD((std::pair<bool, std::string>), put, (std::vector<uint8_t>& chunk), (override));
      MOCK_METHOD(bool, remove, (std::string hash_string), (override));
      MOCK_METHOD(double, size, (), (override));

      MOCK_METHOD(void, begin, (), (override));
      MOCK_METHOD(bool, has_next, (), (override));
      MOCK_METHOD(std::string, next, (), (override));
  };
}


#endif
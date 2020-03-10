#ifndef TEST_PT_MOCK_STORAGE_H_
#define TEST_PT_MOCK_STORAGE_H_

#include "pt/storage/storage_if.hpp"

#include <gmock/gmock.h>

namespace test {
  class mock_storage : public pt::storage_if {
    public:
      mock_storage(std::map<std::string, double> freq_map);
      mock_storage() { };
      ~mock_storage() { };
      MOCK_METHOD((std::pair<bool, std::string>), put, 
        (std::vector<uint8_t>& data, double count), (override));
      MOCK_METHOD(double, size, (), (override));
      MOCK_METHOD(bool, blocks_stored, (), (override));
      MOCK_METHOD(void, begin, (), (override));
      MOCK_METHOD(bool, has_next, (), (override));
      MOCK_METHOD(std::string, next, (), (override));
      MOCK_METHOD(bool, remove, (std::string hash_string, double count), (override));
      bool put(std::string hash_string, double count) override;
      std::vector<std::string> keys() override;
      bool get(std::string hash_string, double& frequency) override;
      bool get(std::string hash_string, std::vector<uint8_t>& data) override;

    private:
      std::map<std::string, double> m_freq_map;
  };

}

#endif
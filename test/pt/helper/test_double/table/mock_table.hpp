#ifndef TEST_PT_MOCK_TABLE_H_
#define TEST_PT_MOCK_TABLE_H_

#include "pt/table/table_if.hpp"

#include<gmock/gmock.h>

namespace test {
  class mock_table : public pt::table_if {
    public:
      mock_table(std::map<std::string, double> freq_map);
      MOCK_METHOD(void, begin, (), (override));
      MOCK_METHOD(bool, has_next, (), (override));
      MOCK_METHOD(std::string, next, (), (override));
      MOCK_METHOD(bool, get, (std::string hash_string, 
        std::vector<uint8_t>& data), (override));
      MOCK_METHOD((std::pair<bool, std::string>), put, 
        (std::vector<uint8_t>& data, double count), (override));
      MOCK_METHOD(bool, remove, (std::string hash_string, double count), (override));
      MOCK_METHOD(double, size, (), (override));
      MOCK_METHOD(bool, blocks_stored, (), (override));
      MOCK_METHOD(std::vector<float>, pdf, (), (override));
      MOCK_METHOD(std::vector<float>, original_pdf, (), (override));
      bool put(std::string hash_string, double count) override;
      std::vector<double> frequencies() override;
      std::vector<std::string> keys() override;
      bool get(std::string hash_string, double& frequency) override;

    private:
      std::map<std::string, double> m_freq_map;
  };

}

#endif
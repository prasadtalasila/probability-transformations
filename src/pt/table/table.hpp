#ifndef PT_TABLE_H_
#define PT_TABLE_H_

#include "pt/config.hpp"
#include "table_if.hpp"

namespace pt {
  class table : public table_if {
    public:
      table(pt::storage_if& storage, 
        pt::config config_arg = pt::config {});

      //inherited directly from storage_if interface
      virtual void begin() override;
      virtual bool has_next() override;
      virtual std::string next() override;
      virtual bool get(std::string hash_string, double& frequency) override;
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& data) override;
      virtual std::vector<std::string> keys() override;
      virtual std::pair<bool, std::string> 
        put(std::vector<uint8_t>& data, double count = 1) override;
      virtual bool put(std::string hash_string, double count = 1) override;
      virtual bool remove(std::string hash_string, double count = 1) override;
      virtual double size() override;
      virtual bool blocks_stored() override;

      //inherited from pdf_if interface
      std::vector<float> pdf() override;
      std::vector<float> original_pdf() override;
      std::vector<double> frequencies() override;

    private:
      pt::storage_if& m_storage;
      double m_max_pdf_entries;
  };
}

#endif
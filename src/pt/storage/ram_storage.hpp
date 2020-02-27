#ifndef PT_RAM_STORAGE_H
#define PT_RAM_STORAGE_H

#include "hash.hpp"
#include "pt/config.hpp"
#include "storage_if.hpp"

#include <map>

namespace pt {
  class ram_storage : public storage_if {
    public:
      ram_storage(pt::config config_arg = pt::config {});
      virtual bool get(std::string hash_string, 
        double& frequency) override;
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& data) override;
      virtual bool put(std::vector<uint8_t>& data)  override;
      virtual bool remove(std::string hash_string) override;
      virtual double size() override;

    private:
      [[maybe_unused]] bool m_store_in_maps(std::vector<uint8_t>& data);

      //the m_hash_type stores the kind of hash algorithm to be
      //use for producing the hash string.
      [[maybe_unused]] pt::hash_type m_hash_type;

      //the m_store_data option decides whether we store the
      //actual data blocks and hash strings or only hash strings.
      [[maybe_unused]] bool m_store_data;
      //map to store the hash string and the actual data
      //the actual storage is controlled by "m_store_data"
      //boolean flag.
      [[maybe_unused]] std::map<std::string, std::vector<uint8_t>> m_data_map;
      //map to store hash string of the data and the frequency of the data
      [[maybe_unused]] std::map<std::string, double> m_hstring_map;
  };
}

#endif

#ifndef PT_RAM_STORAGE_H_
#define PT_RAM_STORAGE_H_

#include "hash.hpp"
#include "pt/config.hpp"
#include "storage_if.hpp"

#include <map>
#include <string>

namespace pt {
  class ram_storage : public storage_if {
    public:
      ram_storage(pt::config config_arg = pt::config {});

      //methods directly inherited from storage_if interface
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

      //methods indirectly inherited from iterator_if interface
      virtual void begin() override;
      virtual bool has_next() override;
      virtual std::string next() override;

    private:
      //internal function to store the incoming data
      std::pair<bool, std::string> m_store_in_maps(std::vector<uint8_t>& data, 
        double count);

      //map to store the hash string and the actual data
      //the actual storage is controlled by "m_store_data"
      //boolean flag.
      std::map<std::string, std::vector<uint8_t>> m_data_map;

      //map to store hash string of the data and the frequency of the data
      std::map<std::string, double> m_hstring_map;

      //the m_hash_type stores the kind of hash algorithm to be
      //use for producing the hash string.
      pt::hash_type m_hash_type;

      //internal iterator to step through the storage and provide keys
      std::map<std::string, double>::const_iterator m_itr;

      //the m_store_data option decides whether we store the
      //actual data blocks and hash strings or only hash strings.
      bool m_store_data;
  };
}

#endif

#ifndef PT_RAM_STORAGE_H
#define PT_RAM_STORAGE_H

#include "storage_if.hpp"

#include <map>

namespace pt {
  class ram_storage : public storage_if {
    public:
      ram_storage(pt::hash_type hash_type = pt::hash_type::xxhash64,
        bool store_chunks = false);
      virtual bool get(std::string hash_string, 
        double& frequency) override;
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& chunk) override;
      virtual bool put(std::vector<uint8_t>& chunk)  override;
      virtual bool remove(std::string hash_string) override;
      virtual double size() override;

    private:
      bool m_store_in_maps(std::vector<uint8_t>& chunk);

      //the m_hash_type stores the kind of hash algorithm to be
      //use for producing the hash string.
      pt::hash_type m_hash_type;

      //the m_store_chunks option decides whether we store the
      //actual chunks and hash strings or only hash strings.
      bool m_store_chunks;
      //map to store the hash string and the actual chunk
      //the actual storage is controlled by "store_chunks"
      //boolean flag.
      std::map<std::string, std::vector<uint8_t>> m_chunk_map;
      //map to store hash string of the chunk and the frequency of the chunk
      std::map<std::string, double> m_hstring_map;
  };
}

#endif

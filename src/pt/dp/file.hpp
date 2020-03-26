#ifndef PT_DP_FILE_H_
#define PT_DP_FILE_H_

#include "mapper_if.hpp"
#include "src_if.hpp"

#include <cstddef>
#include <functional>

namespace pt {
namespace dp {
  class file : public src_if {
    public:
      //the constructor is successful even if the file doesn't exist.
      //In case the file doesn't exist, the constructor sets the m_end flag
      file(pt::dp::mapper_if& mapper, std::string filename, size_t chunk_size = 1024);
      ~file();
      virtual bool end() override;
      virtual bool get(std::vector<uint8_t>& data) override;

    private:
      [[maybe_unused]] size_t m_chunk_size;
      bool m_end;
      std::ifstream* m_infile;
      [[maybe_unused]] pt::dp::mapper_if& m_mapper;
  };
}
}

#endif
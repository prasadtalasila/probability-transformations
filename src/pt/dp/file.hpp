#ifndef PT_DP_FILE_H_
#define PT_DP_FILE_H_

#include "src_if.hpp"

namespace pt {
namespace dp {
  class file : public src_if {
    public:
      virtual bool end() override;
      virtual std::pair<bool, std::vector<uint8_t>> get() override;
  };
}
}

#endif
#ifndef PT_DP_NULL_MAPPER_H_
#define PT_DP_NULL_MAPPER_H_

#include "mapper_if.hpp"

namespace pt {
namespace dp {
  class null_mapper : public mapper_if {
    public:
      virtual std::vector<uint8_t> operator()(std::vector<uint8_t>& data) override;
  };
}
}

#endif
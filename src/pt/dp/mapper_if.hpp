#ifndef PT_DP_MAPPER_IF_H_
#define PT_DP_MAPPER_IF_H_

#include <cstdint>
#include <vector>

namespace pt {
namespace dp {
  class mapper_if {
    public:
      //Transforms the data into new data
      //mapper can shuffle, select or do both on the input data
      //The input parameter remains unchanged-
      virtual std::vector<uint8_t> operator()(std::vector<uint8_t>& data) = 0;
  };
}
}

#endif
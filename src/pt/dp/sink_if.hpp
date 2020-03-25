#ifndef PT_DP_SINK_IF_H_
#define PT_DP_SINK_IF_H_

#include <cstdint>
#include <tuple>
#include <vector>

namespace pt {
namespace dp {
  class sink_if {
    public:
      //Store a chunk. The success of the operation is indicated by 
      //the boolean flag.
      virtual bool put(std::vector<uint8_t> data) = 0;
  };
}
}

#endif
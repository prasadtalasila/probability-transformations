#ifndef PT_DP_SRC_IF_H_
#define PT_DP_SRC_IF_H_

#include <cstdint>
#include <tuple>
#include <vector>

namespace pt {
namespace dp {
  class src_if {
    public:
      //Indicates the end of a data source. Upon reaching the end,
      //a data source will not provide any new data.
      //Returns:  true    when end point is reached
      //          false   otherwise
      virtual bool end() = 0;

      //Returns the next chunk from a data source. The validity of a data chunk
      //is indicated by the boolean flag. The data chunk is only valid if 
      //the flag is true. Otherwise, the data chunk is undefined.
      virtual std::pair<bool, std::vector<uint8_t>> get() = 0;
  };
}
}

#endif
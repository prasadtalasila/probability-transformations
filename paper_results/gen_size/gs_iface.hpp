#ifndef GEN_SIZE
 #define GEN_SIZE

#include <string>
#include <vector>

namespace paper_results {
  namespace gen_size {
    class gs_iface {
      public:
        virtual std::vector<std::string> estimate() = 0;
    };
  }
}
#endif

#ifndef CLASSIC_GEN_SIZE
 #define CLASSIC_GEN_SIZE

#include "gen_size/gs_iface.hpp"

namespace paper_results {
  namespace gen_size {
    namespace classic {
      class binomial : public gs_iface {
      public:
        virtual std::vector<std::string> estimate() override;
      };

      class geom : public gs_iface {
      public:
        virtual std::vector<std::string> estimate() override;
      };

      class poisson : public gs_iface {
      public:
        virtual std::vector<std::string> estimate() override;
      };

      class uniform : public gs_iface {
      public:
        virtual std::vector<std::string> estimate() override;
      };
    }
  }
}

#endif

#ifndef GR_WRAPPER
 #define GR_WRAPPER

#include "pt/generators/std/distribution.hpp"
#include "pt/transforms/std/transforms.hpp"

namespace paper_results {
  class gr_wrapper : public pt::generators::std::distribution {
  public:
    gr_wrapper(pt::generators::std::distribution& distribution,
      pt::transforms::std::golomb_rice gr);
    virtual void reset() override;
    virtual unsigned int operator()() override;
    virtual unsigned int operator()(unsigned int steps) override;

  private:
    pt::generators::std::distribution& distribution;
    pt::transforms::std::golomb_rice gr;
  };
}

#endif

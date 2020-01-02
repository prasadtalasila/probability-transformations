
#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace experiments {
    class Experiment {
    public:
      Experiment(pt::generators::std::Distribution& gen);
      void runOnce();
    private:
      pt::generators::std::Distribution& gen;
    };
  }
}

pt::experiments::Experiment::Experiment(
  pt::generators::std::Distribution& gen) : gen(gen) {
  gen.operator()(1000);
}

void pt::experiments::Experiment::runOnce()
{
  gen.operator()(1000);
}


#include "pt/dedup/dedup.hpp"
#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace experiments {
    class Experiment {
    public:
      Experiment(pt::generators::std::Distribution& gen);
      Experiment(pt::generators::std::Distribution& gen,
        pt::dedup::Table deduptable);
      pt::dedup::Table run(unsigned int Nblocks);
      pt::dedup::Table table();
    private:
      void coldrun();
      pt::generators::std::Distribution& gen;
      pt::dedup::Table deduptable;
    };
  }
}

pt::experiments::Experiment::Experiment(
  pt::generators::std::Distribution& gen) : gen(gen) {
  coldrun();
}

pt::experiments::Experiment::Experiment(
  pt::generators::std::Distribution& gen, pt::dedup::Table deduptable) :
  gen(gen), deduptable(deduptable) {
    coldrun();
}

pt::dedup::Table pt::experiments::Experiment::run(unsigned int Nblocks)
{
  auto i = Nblocks;
  while (i-- > 0) {
    deduptable.insert(gen());
  }
  return deduptable;
}

pt::dedup::Table pt::experiments::Experiment::table() {
  return deduptable;
}

void pt::experiments::Experiment::coldrun() {
  gen(1000);
}

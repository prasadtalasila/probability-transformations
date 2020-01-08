#include <iostream>
#include <vector>

#include "pt/dedup/dedup.hpp"
#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace experiments {
    class Experiment {
    public:
      Experiment(pt::generators::std::Distribution& gen);
      Experiment(pt::generators::std::Distribution& gen,
        pt::dedup::Table deduptable);
      pt::dedup::Table run(unsigned long long int Nblocks);
      std::vector<pt::dedup::Table> run(
        std::vector<unsigned long long int> vec_Nblocks);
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

std::vector<pt::dedup::Table> pt::experiments::Experiment::run(
  std::vector<unsigned long long int> vec_Nblocks) {
  std::vector<pt::dedup::Table> v;
  for(auto itr = vec_Nblocks.begin(); itr != vec_Nblocks.end(); ++itr) {
    v.push_back(run(*itr));
  }
  return v;
}

pt::dedup::Table pt::experiments::Experiment::run(
  unsigned long long int Nblocks)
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

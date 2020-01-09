#include "pt/experiments/experiments.hpp"

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  std::vector<unsigned long long int> Nblocks) : gen(gen), Nblocks(Nblocks) {
   }

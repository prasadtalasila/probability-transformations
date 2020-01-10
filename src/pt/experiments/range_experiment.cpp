#include "pt/experiments/experiments.hpp"

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen) :
    gen(gen) { }

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  std::vector<pt::dedup::Table> deduptables) : gen(gen),
  deduptables(deduptables) { }

#include <cassert>

#include "pt/experiments/experiments.hpp"
#include "pt/experiments/experiment.cpp"

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen) {
  create_experiments(gen);
}

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  std::vector<pt::dedup::Table> deduptables) : deduptables(deduptables) {
  assert(gen.size() == deduptables.size() &&
    "Unequal number of generators and deduptables \
     provided for RangeExperiment");
  create_experiments(gen);
}

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  pt::dedup::Table deduptable) {
  create_experiments(gen);
  //copy the same base deduptable to all experiments
  deduptables = std::vector<pt::dedup::Table> {gen.size(), deduptable};
}

std::vector<pt::dedup::Table> pt::experiments::range_experiment::run(
  const unsigned long long int Nblocks) {
  if (Nblocks == 0)
    return deduptables;
  else {
    //TODO: implement multi-threading here
    std::cout << "run(): "<< Nblocks << std::endl;
    return deduptables;
  }
}

void pt::experiments::range_experiment::create_experiments(std::vector<
  std::reference_wrapper<pt::generators::std::Distribution>> gen) {
    assert(gen.size() > 0 &&
      "Not even one generator provided for RangeExperiment");

  auto itr = gen.begin();
  while (itr != gen.end()) {
    experiments.push_back(pt::experiments::Experiment {itr->get()});
    itr++;
  }
}

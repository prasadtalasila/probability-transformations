#include "pt/experiments/experiments.hpp"

pt::experiments::single_experiment::single_experiment(
  pt::generators::std::Distribution& gen) : gen(gen) {
  coldrun();
}

pt::experiments::single_experiment::single_experiment(
  pt::generators::std::Distribution& gen, pt::dedup::Table deduptable) :
  gen(gen), deduptable(deduptable) {
    coldrun();
}

std::vector<pt::dedup::Table> pt::experiments::single_experiment::run(
  std::vector<unsigned long long int> vec_Nblocks) {
  std::vector<pt::dedup::Table> v;
  for(auto itr = vec_Nblocks.begin(); itr != vec_Nblocks.end(); ++itr) {
    v.push_back(run(*itr));
  }
  return v;
}

pt::dedup::Table pt::experiments::single_experiment::run(
  unsigned long long int Nblocks)
{
  auto i = Nblocks;
  while (i-- > 0) {
    deduptable.insert(gen());
  }
  return deduptable;
}

void pt::experiments::single_experiment::set_table(
  pt::dedup::Table table) {
  deduptable = table;
}

void pt::experiments::single_experiment::coldrun() {
  gen(1000);
}

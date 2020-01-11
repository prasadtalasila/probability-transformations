#include "pt/experiments/experiments.hpp"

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

void pt::experiments::Experiment::set_table(
  pt::dedup::Table table) {
  deduptable = table;
}

void pt::experiments::Experiment::coldrun() {
  gen(1000);
}

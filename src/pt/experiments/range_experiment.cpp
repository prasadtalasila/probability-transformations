#include <cassert>
#include <iostream>
#include <tuple>
#include <thread>
#include <utility>

#include "pt/experiments/experiments.hpp"
#include "pt/experiments/single_experiment.cpp"

//start all experiments with empty deduptable
pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen) {
  assert(gen.size() > 0 &&
    "Not even one generator provided for RangeExperiment");

  auto gen_itr = gen.begin();
  while (gen_itr != gen.end()) {
    experiments.push_back(pt::experiments::single_experiment {gen_itr->get()});
    gen_itr++;
  }
}

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  std::vector<pt::dedup::Table> deduptables) {
  assert(gen.size() == deduptables.size() &&
    "Unequal number of generators and deduptables \
     provided for RangeExperiment");

   auto gen_itr = gen.begin();
   auto table_itr = deduptables.begin();
   while (gen_itr != gen.end()) {
     experiments.push_back(
       pt::experiments::single_experiment {gen_itr->get(), *table_itr});
     gen_itr++;
     table_itr++;
   }
}

pt::experiments::range_experiment::range_experiment(const
  std::vector<std::reference_wrapper<pt::generators::std::Distribution>> gen,
  pt::dedup::Table deduptable) {
  //copy the same base deduptable to all experiments
  std::vector<pt::dedup::Table> deduptables;
  for (auto itr = gen.begin(); itr != gen.end(); itr++) {
    deduptables.push_back(deduptable);
  }

  auto gen_itr = gen.begin();
  auto table_itr = deduptables.begin();
  while (gen_itr != gen.end()) {
    experiments.push_back(
      pt::experiments::single_experiment {gen_itr->get(), *table_itr});
    gen_itr++;
    table_itr++;
  }
}

std::vector<pt::dedup::Table> pt::experiments::range_experiment::run(
  const unsigned long long int Nblocks) {
  return run(experiments.size(), Nblocks);
}


std::vector<pt::dedup::Table> pt::experiments::range_experiment::run(
  const unsigned int req_threads,
  const unsigned long long int Nblocks) {
  assert(req_threads > 0 &&
    "Not even one thread run was requested for range_experiment object");

  assert(req_threads <= experiments.size() &&
    "Not enough threads in the present range_experiment object");

  std::vector<pt::dedup::Table> deduptables;
  unsigned int thread_count = 0;
  if (Nblocks > 0) {
    std::vector<std::thread> thread_vec;

    auto exp_itr = experiments.begin();
    while (exp_itr != experiments.end() && thread_count++ < req_threads) {
      thread_vec.emplace_back(std::thread(
        &pt::experiments::range_experiment::concurrent_run, this,
        std::reference_wrapper(*exp_itr), Nblocks));
      exp_itr++;
    }
    for(auto& t : thread_vec)
      t.join();
  }

  //take deduptables from experiments and prepare deduptables vector
  auto exp_itr = experiments.begin();
  while (exp_itr != experiments.end()) {
    deduptables.emplace_back(exp_itr->run());
    exp_itr++;
  }

  return deduptables;
}

std::pair<pt::dedup::Table, std::vector<pt::dedup::Table>>
  pt::experiments::range_experiment::merge_tables(
  pt::dedup::Table base_table) {
  pt::dedup::Table merged_table;
  std::vector<pt::dedup::Table> delta_tables;
  //take deduptables from experiments and prepare delta_tables vector
  auto exp_itr = experiments.begin();
  while (exp_itr != experiments.end()) {
    auto exp_table = exp_itr->run();
    exp_table.demerge(base_table);
    delta_tables.emplace_back(exp_table);
    exp_itr++;
  }

  //add all the delta_tables to the base_table
  merged_table.merge(base_table);
  auto table_itr = delta_tables.begin();
  while (table_itr != delta_tables.end()) {
    merged_table.merge(*table_itr);
    table_itr++;
  }

  //set the deduptables of all the experiments to merged_table
  exp_itr = experiments.begin();
  while (exp_itr != experiments.end()) {
    exp_itr->set_table(merged_table);
    exp_itr++;
  }

  return std::pair<pt::dedup::Table, std::vector<pt::dedup::Table>>(
    merged_table, delta_tables);
}

void pt::experiments::range_experiment::set_tables(
  std::vector<pt::dedup::Table> deduptables) {
  assert(experiments.size() == deduptables.size() &&
    "Unequal number of generators and deduptables \
     provided for RangeExperiment");

  auto exp_itr = experiments.begin();
  auto table_itr = deduptables.begin();
  while (exp_itr != experiments.end()) {
    exp_itr->set_table(*table_itr);
    exp_itr++;
    table_itr++;
  }
}

void pt::experiments::range_experiment::set_tables(
  pt::dedup::Table common_table) {
  auto exp_itr = experiments.begin();
  common_table.entries();
  while (exp_itr != experiments.end()) {
    exp_itr->set_table(common_table);
    exp_itr++;
  }
}

void pt::experiments::range_experiment::concurrent_run(
  pt::experiments::single_experiment& experiment,
  const unsigned long long int Nblocks) {
  experiment.run(Nblocks);

  return;
}

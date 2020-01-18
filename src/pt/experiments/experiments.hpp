#pragma once
#include <cassert>
#include <cmath>
#include <vector>

#include "pt/dedup/dedup.hpp"
#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace experiments {
    class single_experiment {
    public:
      single_experiment(pt::generators::std::Distribution& gen);
      single_experiment(pt::generators::std::Distribution& gen,
        pt::dedup::Table deduptable);
      pt::dedup::Table run(unsigned long long int Nblocks = 0);
      std::vector<pt::dedup::Table> run(
        std::vector<unsigned long long int> vec_Nblocks);
      void set_table(pt::dedup::Table table);
    private:
      void coldrun();
      pt::generators::std::Distribution& gen;
      pt::dedup::Table deduptable;
    };
  }
}

namespace pt {
  namespace experiments {
    class range_experiment {
    public:
      //start all experiments with empty deduptables
      range_experiment(const
        std::vector<std::reference_wrapper<
          pt::generators::std::Distribution>> gen);
      //common base deduptable for all experiments
      range_experiment(const
        std::vector<std::reference_wrapper<
          pt::generators::std::Distribution>> gen,
		    pt::dedup::Table deduptable);
      //dedicated base deduptable for each experiment
      range_experiment(const
        std::vector<std::reference_wrapper<
          pt::generators::std::Distribution>> gen,
  		    std::vector<pt::dedup::Table> deduptables);
      //multi-threaded implementation of run() method
      //number of threads is equal to the number of generators
      std::vector<pt::dedup::Table> run(
        const unsigned long long int Nblocks = 0);
      /*
      first part of the pair consists of the merged table and
      the second part of the pair consists of the delta tables
      from all the experiments
      */
      std::pair<pt::dedup::Table, std::vector<pt::dedup::Table>>  merge_tables(
        pt::dedup::Table base_table);
      void set_tables(std::vector<pt::dedup::Table> deduptables);
      void set_tables(pt::dedup::Table common_table);
    private:
      //wrapper to run an experiment in a thread
      void concurrent_run(pt::experiments::single_experiment& experiment,
        const unsigned long long int Nblocks);
      std::vector<pt::experiments::single_experiment> experiments;
    };

    /*
    returns the generation size, i.e., the number of blocks required to
    produce the required compression gain.
    */
    unsigned long long int generation_size(
      pt::experiments::range_experiment range_experiment,
      unsigned int table_size_limit,
      unsigned long long int Nblocks_limit);
  }
}

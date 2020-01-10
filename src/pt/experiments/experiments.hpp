#pragma once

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

namespace pt {
  namespace experiments {
    class range_experiment {
    public:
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
    private:
      void create_experiments(std::vector<
        std::reference_wrapper<pt::generators::std::Distribution>> gen);
      std::vector<pt::experiments::Experiment> experiments;
      std::vector<pt::dedup::Table> deduptables;
    };
  }
}

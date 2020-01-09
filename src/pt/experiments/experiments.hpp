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
          pt::generators::std::Distribution>> gen,
		    std::vector<unsigned long long int> Nblocks);
      std::vector<pt::dedup::Table> run();	//multi-threaded implementation???
    private:
      std::vector<std::reference_wrapper<
        pt::generators::std::Distribution>> gen;
	    std::vector<unsigned long long int> Nblocks;
      std::vector<pt::dedup::Table> deduptable;
    };
  }
}

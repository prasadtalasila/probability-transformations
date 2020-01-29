#ifndef EXPERIMENTS
 #define EXPERIMENTS

#include <cassert>
#include <cmath>
#include <vector>

#include "pt/table/table.hpp"
#include "pt/generators/std/distribution.hpp"

namespace pt {
  namespace experiments {
    class single_experiment {
    public:
      single_experiment(pt::generators::std::distribution& gen);
      single_experiment(pt::generators::std::distribution& gen,
        pt::table deduptable);
      pt::table run(unsigned long long int Nblocks = 0);
      std::vector<pt::table> run(
        std::vector<unsigned long long int> vec_Nblocks);
      void set_table(pt::table table);
    private:
      void coldrun();
      pt::generators::std::distribution& gen;
      pt::table deduptable;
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
          pt::generators::std::distribution>> gen);
      //common base deduptable for all experiments
      range_experiment(const
        std::vector<std::reference_wrapper<
          pt::generators::std::distribution>> gen,
		    pt::table deduptable);
      //dedicated base deduptable for each experiment
      range_experiment(const
        std::vector<std::reference_wrapper<
          pt::generators::std::distribution>> gen,
  		    std::vector<pt::table> deduptables);
      //multi-threaded implementation of run() method
      //number of threads is equal to the number of generators
      std::vector<pt::table> run(
        const unsigned long long int Nblocks = 0);
        //multi-threaded implementation of run() method
        //number of threads (to use should satisfy the inequality:
        // 1 <= req_threads <= gen.size()
        std::vector<pt::table> run(
          unsigned int req_threads,
          const unsigned long long int Nblocks);
      /*
      first part of the pair consists of the merged table and
      the second part of the pair consists of the delta tables
      from all the experiments
      */
      std::pair<pt::table, std::vector<pt::table>>  merge_tables(
        pt::table base_table);
      void set_tables(std::vector<pt::table> deduptables);
      void set_tables(pt::table common_table);
    private:
      //wrapper to run an experiment in a thread
      void concurrent_run(pt::experiments::single_experiment& experiment,
        const unsigned long long int Nblocks);
      std::vector<pt::experiments::single_experiment> experiments;
    };
  }
}

#endif

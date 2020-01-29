#include <functional>
#include <iostream>
#include <list>

#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

int main() {

  auto binomial_params = paper_results::binomial_parameters();

  std::cout << "execution_mode,distribution,N,p,\
generation_size" << std::endl;
  for (auto bp_itr : binomial_params) {
    /*
    //run in sequential mode
    {
      pt::generators::std::binomial_dist binomial
        {0, bp_itr.first, bp_itr.second};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(binomial);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};
      std::cout << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_cd.blocks() << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::binomial_dist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::binomial_dist
          {i, bp_itr.first, bp_itr.second});
      }

      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

      std::cout << "concurrent,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_cd.blocks() << std::endl;
    }
  }
  return 0;
}

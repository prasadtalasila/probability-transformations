#include <functional>
#include <iostream>
#include <list>

#include "gr_wrapper.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

int main() {
  auto binomial_params = paper_results::binomial_parameters();

  std::cout << "execution_mode,distribution,N,p,\
generation_size" << std::endl;
  for (auto bp_itr : binomial_params) {

    //run in sequential mode
    {
      pt::generators::std::binomial_dist binomial
        {0, bp_itr.first, bp_itr.second};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {binomial, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_gd.blocks() << std::endl;
    }
  }

  return 0;
}

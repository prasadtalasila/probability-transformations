#include <functional>
#include <iostream>
#include <list>

#include "gr_wrapper.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

int main() {
  auto pv = paper_results::geom_parameters();

  std::cout << "execution_mode,distribution,p,generation_size" << std::endl;
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {

    //run in sequential mode
    {
      pt::generators::std::geometric_dist geom {0, *pv_itr};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {geom, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,geom," << *pv_itr << ","
        << calc_gd.blocks() << std::endl;
    }
    pv_itr++;
  }

  return 0;
}

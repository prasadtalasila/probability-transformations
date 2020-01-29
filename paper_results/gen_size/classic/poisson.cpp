#include <functional>
#include <iostream>
#include <list>

#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

int main() {
  auto pv = paper_results::poisson_parameters();

  std::cout << "execution_mode,distribution,lambda,\
generation_size" << std::endl;
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {
    /*
    //run in sequential mode
    {
      pt::generators::std::poisson_dist poisson {0, *pv_itr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(poisson);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};
      std::cout << "sequential,poisson," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::poisson_dist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::poisson_dist {i, *pv_itr});
      }

      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

      std::cout << "concurrent,poisson," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    pv_itr++;
  }
  return 0;
}

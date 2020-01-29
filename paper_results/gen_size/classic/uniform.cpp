#include <functional>
#include <iostream>
#include <list>

#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

int main() {
  auto Maxv = paper_results::uniform_parameters();

  std::cout << "execution_mode,distribution,min,max,\
generation_size" << std::endl;

  unsigned int min = 0;
  auto Maxv_itr = Maxv.begin();
  while (Maxv_itr != Maxv.end()) {
    /*
    //run in sequential mode
    {
      pt::generators::std::uniform_dist uniform {0, min, *Maxv_itr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(uniform);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

      std::cout << "sequential,uniform,0," << *Maxv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::uniform_dist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::uniform_dist
          {0, min, static_cast<unsigned int>(*Maxv_itr)});
      }

      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

      std::cout << "concurrent,uniform,0," << *Maxv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    Maxv_itr++;
  }
  return 0;
}

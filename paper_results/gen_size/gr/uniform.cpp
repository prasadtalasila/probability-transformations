#include <functional>
#include <iostream>
#include <list>

#include "gr_wrapper.hpp"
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

    //run in sequential mode
    {
      pt::generators::std::uniform_dist uniform {0, min,
        static_cast<unsigned int>(*Maxv_itr)};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {uniform, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,uniform,0," << *Maxv_itr << ","
        << calc_gd.blocks() << std::endl;
    }

    Maxv_itr++;
  }
  return 0;
}

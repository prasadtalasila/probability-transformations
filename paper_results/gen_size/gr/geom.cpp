#include <algorithm>
#include <iostream>
#include <list>
#include <tuple>
#include <vector>

#include "gr_wrapper.cpp"
#include "pt/experiments/gen_size/calculator_gd.cpp"
#include "pt/generators/std/geom.cpp"

int main() {

  std::vector<float> pv;
  for (auto scale = 5; scale > 0; scale--) {
    for (auto prob = std::pow(10, -scale); prob < std::pow(10, 1-scale);
      prob += std::pow(10, -scale)) {
      pv.push_back(prob);
    }
  }
  std::reverse(pv.begin(), pv.end());

  std::cout << "execution_mode,distribution,p,generation_size" << std::endl;
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {

    //run in sequential mode
    {
      pt::generators::std::GeometricDist geom {0, *pv_itr};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {geom, gr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,geom," << *pv_itr << ","
        << calc_gd.blocks() << std::endl;
    }
    pv_itr++;
  }

  return 0;
}

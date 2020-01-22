#include <algorithm>
#include <iostream>
#include <list>
#include <tuple>
#include <vector>

#include "gr_wrapper.cpp"
#include "pt/experiments/gen_size/calculator_gd.cpp"
#include "pt/generators/std/binomial.cpp"

int main() {
  std::vector<std::pair<unsigned int, float>> binomial_params;

  for (float prob = 0.1; prob < 1; prob += 0.1) {
    binomial_params.push_back(
      std::pair<unsigned int, float>(std::pow(10,6),prob));
  }

  for (auto scale = 5; scale >= 1; scale = scale - 1) {
    for (unsigned int N = std::pow(10, scale); N < std::pow(10, scale+1);
           N += std::pow(10, scale)) {
        for (float prob = 0.1; prob < 1; prob += 0.1) {
          binomial_params.push_back(std::pair<unsigned int, float>(N,prob));
        }
    }
  }

  std::reverse(binomial_params.begin(), binomial_params.end());

  std::cout << "execution_mode,distribution,N,p,\
generation_size" << std::endl;
  for (auto bp_itr : binomial_params) {

    //run in sequential mode
    {
      pt::generators::std::BinomialDist binomial
        {0, bp_itr.first, bp_itr.second};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {binomial, gr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_gd.blocks() << std::endl;
    }
  }

  return 0;
}

#include <algorithm>
#include <iostream>
#include <list>
#include <tuple>
#include <vector>

#include "pt/experiments/gen_size/calculator_cd.cpp"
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
    /*
    //run in sequential mode
    {
      pt::generators::std::BinomialDist binomial
        {0, bp_itr.first, bp_itr.second};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(binomial);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};
      std::cout << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_cd.blocks() << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::BinomialDist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::BinomialDist
          {i, bp_itr.first, bp_itr.second});
      }

      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};

      std::cout << "concurrent,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_cd.blocks() << std::endl;
    }
  }
  return 0;
}

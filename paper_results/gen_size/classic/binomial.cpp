#include <algorithm>
#include <iostream>
#include <list>
#include <tuple>
#include <vector>

#include "pt/experiments/generation_size.cpp"
#include "pt/experiments/util.hpp"
#include "pt/generators/std/binomial.cpp"

int main() {
  /*
  m = block size in bytes
  Smd = meta data of a file in bytes
  Si = size of index (a positive integer)
  Sdt = size of deduplication table (a positive integer)
  f = number of files
  CG = compression gain of the classic deduplication
  int m = 1024;
  int Smd = 40;
  int Si = 2;
  int Sdt;
  int f=1;
  float CG = 100;
  */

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
      std::cout << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << generation_size_cg_classic(range_experiment)
        << std::endl;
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
      std::cout << "concurrent,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << generation_size_cg_classic(range_experiment)
        << std::endl;
    }
  }

  return 0;
}

#include <list>
#include <vector>

#include "pt/experiments/generation_size.cpp"
#include "pt/experiments/util.hpp"
#include "pt/generators/std/poisson.cpp"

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

  std::vector<unsigned int> pv;
  for (unsigned int lambda = 1; lambda <= 10; lambda++) {
    pv.push_back(lambda);
  }

  std::cout << "execution_mode,distribution,distribution_parameters,\
generation_size" << std::endl;
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {
    /*
    //run in sequential mode
    {
      pt::generators::std::PoissonDist poisson {0, *pv_itr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(poisson);
      pt::experiments::range_experiment range_experiment {gen};
      std::cout << "sequential,poisson,lambda=" << *pv_itr << ","
        << generation_size_cg_classic(range_experiment) << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::PoissonDist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::PoissonDist {i, *pv_itr});
      }

      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      std::cout << "concurrent,poisson,lambda=" << *pv_itr << ","
        << generation_size_cg_classic(range_experiment) << std::endl;
    }
    pv_itr++;
  }
  return 0;
}

#include <algorithm>
#include <list>
#include <vector>

#include "pt/experiments/generation_size.cpp"
#include "pt/experiments/util.hpp"
#include "pt/generators/std/uniform.cpp"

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

  std::vector<unsigned int> Maxv;
  Maxv.push_back(std::pow(10,6));
  for (auto scale = 5; scale >= 1; scale = scale - 1) {
    for (unsigned int max = std::pow(10, scale); max < std::pow(10, scale+1);
      max += std::pow(10, scale)) {
      Maxv.push_back(max);
    }
  }
  std::reverse(Maxv.begin(), Maxv.end());
  std::cout << "execution_mode,distribution,distribution_parameters,\
generation_size" << std::endl;

  unsigned int min = 0;
  auto Maxv_itr = Maxv.begin();
  while (Maxv_itr != Maxv.end()) {
    /*
    //run in sequential mode
    {
      pt::generators::std::UniformDist uniform {0, min, *Maxv_itr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(uniform);
      pt::experiments::range_experiment range_experiment {gen};
      std::cout << "sequential,uniform,0," << *Maxv_itr << ","
        << generation_size_cg_classic(range_experiment) << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::UniformDist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::UniformDist
          {0, min, *Maxv_itr});
      }

      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      std::cout << "concurrent,uniform,0," << *Maxv_itr << ","
        << generation_size_cg_classic(range_experiment) << std::endl;
    }
    Maxv_itr++;
  }
  return 0;
}

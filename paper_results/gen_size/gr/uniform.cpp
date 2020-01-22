#include <algorithm>
#include <list>
#include <vector>

#include "gr_wrapper.cpp"
#include "pt/experiments/gen_size/calculator_gd.cpp"
#include "pt/generators/std/uniform.cpp"

int main() {

  std::vector<unsigned int> Maxv;
  Maxv.push_back(std::pow(10,6));
  for (auto scale = 5; scale >= 1; scale = scale - 1) {
    for (unsigned int max = std::pow(10, scale); max < std::pow(10, scale+1);
      max += std::pow(10, scale)) {
      Maxv.push_back(max);
    }
  }
  std::reverse(Maxv.begin(), Maxv.end());
  std::cout << "execution_mode,distribution,min,max,\
generation_size" << std::endl;

  unsigned int min = 0;
  auto Maxv_itr = Maxv.begin();
  while (Maxv_itr != Maxv.end()) {

    //run in sequential mode
    {
      pt::generators::std::UniformDist uniform {0, min, *Maxv_itr};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {uniform, gr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_gd calc_gd {range_experiment};

      std::cout << "sequential,uniform,0," << *Maxv_itr << ","
        << calc_gd.blocks() << std::endl;
    }

    Maxv_itr++;
  }
  return 0;
}

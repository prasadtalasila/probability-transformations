#include <algorithm>
#include <list>
#include <vector>

#include "pt/experiments/gen_size/calculator_cd.cpp"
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

  std::cout << "execution_mode,distribution,p,\
generation_size" << std::endl;
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {
    /*
    //run in sequential mode
    {
      pt::generators::std::GeometricDist geom {0, *pv_itr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(geom);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};
      std::cout << "sequential,geom," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    */

    //run in concurrent mode
    {
      unsigned int threads = 10;
      std::list<pt::generators::std::GeometricDist> dist_list;
      for (unsigned int i = 1; i <= threads; i++) {
        dist_list.push_back(pt::generators::std::GeometricDist {i, *pv_itr});
      }

      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
        gen(dist_list.begin(), dist_list.end());
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};
      std::cout << "concurrent,geom," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    pv_itr++;
  }
  return 0;
}

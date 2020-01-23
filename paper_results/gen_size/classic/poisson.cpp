#include <list>
#include <vector>

#include "pt/experiments/gen_size/calculator_cd.cpp"
#include "pt/generators/std/poisson.cpp"

int main() {

  std::vector<unsigned int> pv;
  for (unsigned int lambda = 1; lambda <= 10; lambda++) {
    pv.push_back(lambda);
  }

  std::cout << "execution_mode,distribution,lambda,\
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
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};
      std::cout << "sequential,poisson," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;;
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
      pt::experiments::gen_size::calculator_cd calc_cd {range_experiment};

      std::cout << "concurrent,poisson," << *pv_itr << ","
        << calc_cd.blocks() << std::endl;
    }
    pv_itr++;
  }
  return 0;
}

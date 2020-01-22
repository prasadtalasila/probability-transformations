#include <list>
#include <vector>

#include "gr_wrapper.cpp"
#include "pt/experiments/gen_size/calculator_gd.cpp"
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

    //run in sequential mode
    {
      pt::generators::std::PoissonDist poisson {0, *pv_itr};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {poisson, gr};
      std::vector<std::reference_wrapper<pt::generators::std::Distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::gen_size::calculator_gd calc_gd {range_experiment};


      std::cout << "sequential,poisson," << *pv_itr << ","
        << calc_gd.blocks() << std::endl;
    }
    pv_itr++;
  }
  return 0;
}

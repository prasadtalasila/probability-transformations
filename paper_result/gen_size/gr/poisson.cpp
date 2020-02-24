#include <functional>
#include <list>
#include <sstream>
#include <tuple>

#include "gr_wrapper.hpp"
#include "gs_gr.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

std::vector<std::string> paper_results::gen_size::gr::
  poisson::estimate() {
  auto pv = paper_results::poisson_parameters();
  std::vector<std::string> str_vec;

  //header line
  str_vec.emplace_back("execution_mode,distribution,lambda,generation_size");
  auto pv_itr = pv.begin();
  while (pv_itr != pv.end()) {
    std::stringstream out;
    //run in sequential mode
    {
      pt::generators::std::poisson_dist poisson {0, *pv_itr};
      pt::transforms::std::golomb_rice gr {gr_k};
      paper_results::gr_wrapper gr_wrapper {poisson, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      out << "sequential,poisson," << *pv_itr << "," << calc_gd.blocks();
    }
    str_vec.push_back(out.str());
    pv_itr++;
  }

  return str_vec;
}

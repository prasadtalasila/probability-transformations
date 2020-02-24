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
  binomial::estimate() {
  auto binomial_params = paper_results::binomial_parameters();
  std::vector<std::string> str_vec;

  //header line
  str_vec.emplace_back("execution_mode,distribution,N,p,generation_size");
  for (auto bp_itr : binomial_params) {
    std::stringstream out;
    //run in sequential mode
    {
      pt::generators::std::binomial_dist binomial
        {0, bp_itr.first, bp_itr.second};
      pt::transforms::std::golomb_rice gr {gr_k};
      paper_results::gr_wrapper gr_wrapper {binomial, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      out << "sequential,binomial," << bp_itr.first << ","
        << bp_itr.second << "," << calc_gd.blocks();
    }
    str_vec.push_back(out.str());
  }

  return str_vec;
}

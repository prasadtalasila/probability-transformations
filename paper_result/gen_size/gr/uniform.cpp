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
  uniform::estimate() {
  auto Maxv = paper_results::uniform_parameters();
  std::vector<std::string> str_vec;

  //header line
  str_vec.emplace_back("execution_mode,distribution,min,max,generation_size");
  unsigned int min = 0;
  auto Maxv_itr = Maxv.begin();
  while (Maxv_itr != Maxv.end()) {
    std::stringstream out;

    //run in sequential mode
    {
      pt::generators::std::uniform_dist uniform {0, min,
        static_cast<unsigned int>(*Maxv_itr)};
      pt::transforms::std::golomb_rice gr {gr_k};
      paper_results::gr_wrapper gr_wrapper {uniform, gr};
      std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen;
      gen.push_back(gr_wrapper);
      pt::experiments::range_experiment range_experiment {gen};
      pt::experiments::calculators::calculator_gd calc_gd {range_experiment};

      out << "sequential,uniform,0," << *Maxv_itr << "," << calc_gd.blocks();
    }
    str_vec.push_back(out.str());
    Maxv_itr++;
  }

  return str_vec;
}

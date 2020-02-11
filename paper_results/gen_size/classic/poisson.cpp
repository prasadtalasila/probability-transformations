#include <functional>
#include <list>
#include <sstream>
#include <tuple>

#include "gs_classic.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

std::vector<std::string> paper_results::gen_size::classic::
  poisson::estimate() {
    auto pv = paper_results::poisson_parameters();
    std::vector<std::string> str_vec;

    //header line
    str_vec.emplace_back("execution_mode,distribution,lambda,\
generation_size");
    auto pv_itr = pv.begin();
    while (pv_itr != pv.end()) {
      std::stringstream out;
      //run in concurrent mode
      {
        unsigned int threads = paper_results::threads;
        std::list<pt::generators::std::poisson_dist> dist_list;
        for (unsigned int i = 1; i <= threads; i++) {
          dist_list.push_back(pt::generators::std::poisson_dist {i, *pv_itr});
        }

        std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen(dist_list.begin(), dist_list.end());
        pt::experiments::range_experiment range_experiment {gen};
        pt::experiments::calculators::calculator_cd calc_cd {range_experiment};
        out << "concurrent,poisson," << *pv_itr << ","
          << calc_cd.blocks();
      }
      str_vec.push_back(out.str());
      pv_itr++;
    }

    return str_vec;
  }

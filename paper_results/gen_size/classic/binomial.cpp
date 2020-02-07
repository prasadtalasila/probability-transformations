#include <functional>
#include <list>
#include <sstream>
#include <tuple>

#include "gs_classic.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

std::vector<std::string> paper_results::gen_size::classic::
  binomial::estimate() {
    auto binomial_params = paper_results::binomial_parameters();
    std::vector<std::string> str_vec;

    //header line
    str_vec.emplace_back("execution_mode,distribution,N,p,generation_size");
    for (auto bp_itr : binomial_params) {
      std::stringstream out;
      //run in concurrent mode
      {
        unsigned int threads = paper_results::threads;
        std::list<pt::generators::std::binomial_dist> dist_list;
        for (unsigned int i = 1; i <= threads; i++) {
          dist_list.push_back(pt::generators::std::binomial_dist
            {i, bp_itr.first, bp_itr.second});
        }

        std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen(dist_list.begin(), dist_list.end());
        pt::experiments::range_experiment range_experiment {gen};
        pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

        out << "concurrent,binomial," << bp_itr.first << ","
          << bp_itr.second << "," << calc_cd.blocks();
      }
      str_vec.push_back(out.str());
    }

    return str_vec;
  }

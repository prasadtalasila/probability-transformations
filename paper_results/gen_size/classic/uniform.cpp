#include <functional>
#include <list>
#include <sstream>
#include <tuple>

#include "gs_classic.hpp"
#include "parameters.hpp"
#include "pt/experiments/calculators/calculator.hpp"
#include "pt/generators/std/distribution.hpp"

std::vector<std::string> paper_results::gen_size::classic::
  uniform::estimate() {
    auto Maxv = paper_results::uniform_parameters();
    std::vector<std::string> str_vec;

    //header line
    str_vec.emplace_back("execution_mode,distribution,min,max,\
generation_size");

    unsigned int min = 0;
    auto Maxv_itr = Maxv.begin();
    while (Maxv_itr != Maxv.end()) {
      std::stringstream out;
      //run in concurrent mode
      {
        unsigned int threads = paper_results::threads;
        std::list<pt::generators::std::uniform_dist> dist_list;
        for (unsigned int i = 1; i <= threads; i++) {
          dist_list.push_back(pt::generators::std::uniform_dist
            {0, min, static_cast<unsigned int>(*Maxv_itr)});
        }

        std::vector<std::reference_wrapper<pt::generators::std::distribution>>
          gen(dist_list.begin(), dist_list.end());
        pt::experiments::range_experiment range_experiment {gen};
        pt::experiments::calculators::calculator_cd calc_cd {range_experiment};

        out << "concurrent,uniform,0," << *Maxv_itr << ","
          << calc_cd.blocks();
      }
      Maxv_itr++;
      str_vec.push_back(out.str());
    }
    
    return str_vec;
  }

#include <functional>
#include <string>
#include <vector>

#include "cd_deduplication.hpp"
#include "parameters.hpp"

paper_results::dedup::cd::poisson_dedup::poisson_dedup() {
  gain_logger = new paper_results::logger {"poisson_classic_dedup.log",
     "seed,lambda,Nblocks,Sdt,CGd"};

  pdf_logger = new paper_results::logger  {"poisson_classic_pdf.log",
    "seed,lambda,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"poisson_pdf.log",
    "seed,lambda,Nblocks,pdf"};

}

paper_results::dedup::cd::poisson_dedup::~poisson_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::cd::poisson_dedup::run_once() {
  auto pv = paper_results::poisson_parameters();
  for (auto lambda : pv) {
    std::list<pt::generators::std::poisson_dist> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      dist_list.push_back(pt::generators::std::poisson_dist {i, lambda});
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(lambda);

    run_for_all_blocks(range_experiment);
  }
}

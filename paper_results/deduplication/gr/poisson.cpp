#ifndef DEDUPLICATION
#define DEDUPLICATION
#include "deduplication/deduplication.cpp"
#endif

#ifndef GD_DEDUPLICATION
#define GD_DEDUPLICATION
#include "deduplication/gr/gd_deduplication.cpp"
#endif

#ifndef GR_WRAPPER
#define GR_WRAPPER
#include "gr_wrapper.cpp"
#endif

#include "pt/generators/std/poisson.cpp"

namespace paper_results {
  namespace dedup {
    namespace gd {
      class poisson_dedup : public gd_deduplication {
        public:
          poisson_dedup();
          ~poisson_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

paper_results::dedup::gd::poisson_dedup::poisson_dedup() {
  gain_logger = new paper_results::logger {"poisson_GR_Dedup.log",
     "seed,lambda,Nblocks,Sgdt,CGgd"};

  pdf_logger = new paper_results::logger  {"poisson_GR_pdf.log",
    "seed,lambda,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"poisson_pdf_from_GR.log",
    "seed,lambda,Nblocks,pdf"};

}

paper_results::dedup::gd::poisson_dedup::~poisson_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::gd::poisson_dedup::run_once() {
  auto pv = paper_results::poisson_parameters();
  for (auto lambda : pv) {
    std::list<paper_results::gr_wrapper> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      pt::generators::std::poisson_dist poisson {i, lambda};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {poisson, gr};
      dist_list.push_back(gr_wrapper);
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(lambda);

    run_for_all_blocks(range_experiment);
  }
}

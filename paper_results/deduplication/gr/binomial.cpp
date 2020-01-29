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

#include "pt/generators/std/binomial.cpp"

namespace paper_results {
  namespace dedup {
    namespace gd {
      class binomial_dedup : public gd_deduplication {
        public:
          binomial_dedup();
          ~binomial_dedup();

        protected:
          virtual void run_once() override;
      };
    }
  }
}

paper_results::dedup::gd::binomial_dedup::binomial_dedup() {
  gain_logger = new paper_results::logger {"binomial_GR_Dedup.log",
     "seed,N,prob,Nblocks,Sgdt,CGgd"};

  pdf_logger = new paper_results::logger  {"binomial_GR_pdf.log",
    "seed,N,prob,Nblocks,pdf"};

  native_pdf_logger = new paper_results::logger {"binomial_pdf_from_GR.log",
    "seed,N,prob,Nblocks,pdf"};

}

paper_results::dedup::gd::binomial_dedup::~binomial_dedup() {
  delete gain_logger;
  delete pdf_logger;
  delete native_pdf_logger;
}

void paper_results::dedup::gd::binomial_dedup::run_once() {
  auto binomial_params = paper_results::binomial_parameters();
  for (auto bp_itr : binomial_params) {
    //setup the experiment
    std::list<paper_results::gr_wrapper> dist_list;
    for (unsigned int i = 1; i <= paper_results::threads; i++) {
      pt::generators::std::binomial_dist binomial
        {0, bp_itr.first, bp_itr.second};
      pt::transforms::std::golomb_rice gr {1};
      paper_results::gr_wrapper gr_wrapper {binomial, gr};
      dist_list.push_back(gr_wrapper);
    }

    std::vector<std::reference_wrapper<pt::generators::std::distribution>>
      gen(dist_list.begin(), dist_list.end());
    pt::experiments::range_experiment range_experiment {gen};
    params_string = std::to_string(bp_itr.first) + ","
      + std::to_string(bp_itr.second);

    run_for_all_blocks(range_experiment);
  }
}
